#!/usr/bin/env python3
"""Check multiple named original functions in ONE reconstructed C++ object.

This is a coexistence checkpoint, not a whole-translation-unit or ELF gate.
The original per-function matcher and relocation verification are unchanged.
"""
import argparse
import json
from pathlib import Path
import subprocess
import struct
import sys

from match_candidates import ROOT, matcher, within_repo


def load_config(path):
    return json.loads(within_repo(path).read_text())


def member_configs(unit):
    shared_literals = unit.get("relocation_literals", {})
    if "literal_manifest" in unit:
        shared_literals = load_config(unit["literal_manifest"])["relocation_literals"]
    shared_objects = unit.get("relocation_objects", {})
    tables = {}
    if "jump_table_manifest" in unit:
        tables = load_config(unit["jump_table_manifest"])["relocation_shared_jump_tables"]
    seen = set()
    for member in unit["members"]:
        config = load_config(member["manifest"])
        identity = (config["function"], int(config["address"], 0))
        if identity in seen:
            raise ValueError("duplicate unit member: " + config["function"])
        seen.add(identity)
        floor = member["minimum_exact_bytes"]
        if type(floor) is not int or not 0 < floor <= config["size"]:
            raise ValueError("invalid unit member byte floor")
        config.update(source=unit["source"], flags=unit["flags"])
        if shared_literals or member.get("relocation_literals"):
            merged_literals = dict(shared_literals)
            merged_literals.update(member.get("relocation_literals", {}))
            config["relocation_literals"] = merged_literals
        if shared_objects:
            merged_objects = {sec: dict(objs) for sec, objs in config.get("relocation_objects", {}).items()}
            for sec, objs in shared_objects.items():
                merged_objects.setdefault(sec, {}).update(objs)
            config["relocation_objects"] = merged_objects
        text_base = unit.get("plain_text_base", unit.get("text_relocation_base"))
        if text_base is not None:
            # All functions must share the original .text-relative base.
            # Replace only literal mappings covered by verified shared ranges.
            config["relocations"] = {key: value for key, value in config["relocations"].items()
                                     if not key.startswith(".rodata")}
            config["relocations"][".text"] = text_base
        if tables and (config.get("relocation_jump_tables") or
                       config.get("relocation_shared_jump_tables")):
            for section in tables:
                config["relocations"].pop(section, None)
            config["relocation_jump_tables"] = {}
            config["relocation_shared_jump_tables"] = tables
        yield config, floor
    if not seen:
        raise ValueError("empty unit checkpoint")


def verify_plain_text_layout(obj, configs, base, section_name=".text"):
    """Check every original body position and every intervening .text byte.

    Call only after all member instruction/relocation comparisons are exact.
    This is still not an object or linked-ELF equality claim.
    """
    from recover_runtime_functions import symbols
    raw = obj.read_bytes()
    sections, headers = matcher.elf_sections(raw)
    text_index, section = sections[section_name]
    body = matcher.section_bytes(raw, section)
    actual = sorted((entry[1], entry[2], name) for name, entry in symbols(raw, sections, headers)
                    if entry[5] == text_index and entry[3] & 15 == 2)
    expected = sorted((int(c["address"], 0) - base, c["size"], c["function"])
                      for c, _ in configs)
    if actual != expected or not expected or expected[0][0] != 0:
        raise ValueError("unit .text function order/offset inventory differs")
    if len(body) != expected[-1][0] + expected[-1][1]:
        raise ValueError("unit .text extent differs")
    original, info = matcher.decomp.load()
    text = next(s for s in info["sections"] if s["name"] == ".text")
    start = text["offset"] + base - text["address"]
    if start < text["offset"] or start + len(body) > text["offset"] + text["size"]:
        raise ValueError("unit .text extent outside original")
    for header in headers:
        if header[1] not in (4, 9) or header[7] != text_index:
            continue
        if header[1] != 9 or header[9] != 8 or header[5] % 8:
            raise ValueError("unexpected unit text relocation format")
        for pos in range(header[4], header[4] + header[5], 8):
            offset, _ = struct.unpack_from("<II", raw, pos)
            if not any(start <= offset and offset + 4 <= start + size
                       for start, size, _ in expected):
                raise ValueError("unit text relocation outside function bodies")
    gap_bytes = 0
    for left, right in zip(expected, expected[1:]):
        lo, hi = left[0] + left[1], right[0]
        if lo > hi or body[lo:hi] != original[start+lo:start+hi]:
            raise ValueError("unit inter-function bytes differ")
        gap_bytes += hi - lo
    return dict(text_bytes=len(body), inter_function_bytes=gap_bytes,
                all_function_offsets_exact=True)


def verify_code_sections(obj, configs, groups, deduplicated=()):
    """Verify all emitted executable sections, before final linker placement.

    Cross-section alignment and COMDAT selection remain final-link checks.
    """
    sections, headers = matcher.elf_sections(obj.read_bytes())
    dedup = set(deduplicated)
    emitted = [name for name, (_, header) in sorted(sections.items(), key=lambda item: item[1][0])
               if header[2] & 4 and header[5] and name not in dedup]
    if emitted != [group["name"] for group in groups]:
        raise ValueError("unit executable section inventory/order differs")
    by_address = {int(c["address"], 0): (c, floor) for c, floor in configs}
    seen = set()
    result = []
    for group in groups:
        addresses = [int(a, 0) for a in group["members"]]
        if not addresses or len(set(addresses)) != len(addresses) or seen.intersection(addresses):
            raise ValueError("duplicate or empty code section membership")
        if not set(addresses) <= set(by_address):
            raise ValueError("unknown code section member")
        seen.update(addresses)
        stats = verify_plain_text_layout(obj, [by_address[a] for a in addresses],
                                         int(group["base"], 0), group["name"])
        result.append(dict(section=group["name"], **stats))
    if seen != set(by_address):
        raise ValueError("code sections do not cover every checked function")
    return result


def run(compiler, unit_path, out):
    unit = json.loads(Path(unit_path).read_text())
    source = within_repo(unit["source"])
    configs = list(member_configs(unit))
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    obj = out / (source.stem + ".o")
    subprocess.run([compiler, *unit["flags"], "-c", str(source), "-o", str(obj)],
                   cwd=ROOT, check=True)
    results = []
    for config, floor in configs:
        path = out / (config["address"] + ".json")
        path.write_text(json.dumps(config, indent=2) + "\n")
        try:
            result = matcher.run(obj, path)
            row = dict(address=config["address"], function=config["function"],
                       original_size=config["size"], minimum_exact_bytes=floor,
                       exact_bytes=result["exact_bytes"], relocations=result["relocations"],
                       verified_literal_bytes=result["verified_literal_bytes"],
                       verified_jump_table_bytes=result["verified_jump_table_bytes"],
                       passed=result["exact_bytes"] >= floor)
        except (OSError, ValueError, KeyError) as exc:
            row = dict(address=config["address"], function=config["function"],
                       original_size=config["size"], minimum_exact_bytes=floor,
                       passed=False, error=str(exc))
        results.append(row)
        print(row["address"], row.get("exact_bytes", "UNVERIFIED"),
              "/", row["original_size"], row["function"],
              "PASS" if row["passed"] else "FAIL")
    report = dict(scope="single_object_function_coexistence_only", source=unit["source"],
                  flags=unit["flags"], compiler=compiler, whole_binary_score=None,
                  all_checkpoints_pass=all(r["passed"] for r in results), results=results)
    if "text_relocation_base" in unit:
        from recover_runtime_functions import symbols
        raw = obj.read_bytes()
        sections, headers = matcher.elf_sections(raw)
        index, _ = sections[".text"]
        actual = {(entry[1], entry[2], name) for name, entry in symbols(raw, sections, headers)
                  if entry[5] == index and entry[3] & 15 == 2}
        base = int(unit["text_relocation_base"], 0)
        expected = {(int(c["address"], 0)-base, c["size"], c["function"])
                    for c, _ in configs}
        report["member_text_offsets_exact"] = expected <= actual
        report["all_checkpoints_pass"] &= report["member_text_offsets_exact"]
        print("Member text offsets:", "PASS" if report["member_text_offsets_exact"] else "FAIL")
    if "plain_text_base" in unit:
        if not all(r.get("exact_bytes") == r["original_size"] for r in results):
            report["all_checkpoints_pass"] = False
            report["text_layout_error"] = "all function bodies must be exact for layout acceptance"
        else:
            try:
                if "code_sections" in unit:
                    report["code_layout"] = verify_code_sections(
                        obj, configs, unit["code_sections"],
                        unit.get("deduplicated_linkonce_sections", ()))
                    report["text_layout"] = dict(
                        text_bytes=sum(row["text_bytes"] for row in report["code_layout"]),
                        inter_function_bytes=sum(row["inter_function_bytes"] for row in report["code_layout"]),
                        all_function_offsets_exact=True)
                else:
                    report["text_layout"] = verify_plain_text_layout(obj, configs, int(unit["plain_text_base"], 0))
            except ValueError as exc:
                report["all_checkpoints_pass"] = False
                report["text_layout_error"] = str(exc)
        print("Text layout:", report.get("text_layout", report.get("text_layout_error")))
    (out / "unit_checkpoint_report.json").write_text(json.dumps(report, indent=2) + "\n")
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True)
    parser.add_argument("--unit", required=True)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()
    report = run(args.compiler, args.unit, args.out)
    print("Coexistence checkpoint:", "PASS" if report["all_checkpoints_pass"] else "FAIL")
    print("Whole-binary score: UNAVAILABLE")
    return 0 if report["all_checkpoints_pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
