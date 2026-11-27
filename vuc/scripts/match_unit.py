#!/usr/bin/env python3
"""Check multiple named original functions in ONE reconstructed C++ object.

This is a coexistence checkpoint, not a whole-translation-unit or ELF gate.
The original per-function matcher and relocation verification are unchanged.
"""
import argparse
import json
from pathlib import Path
import subprocess
import sys

from match_candidates import ROOT, matcher, within_repo


def load_config(path):
    return json.loads(within_repo(path).read_text())


def member_configs(unit):
    shared_literals = unit.get("relocation_literals", {})
    if "literal_manifest" in unit:
        shared_literals = load_config(unit["literal_manifest"])["relocation_literals"]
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
        config.update(source=unit["source"], flags=unit["flags"],
                      relocation_literals=shared_literals)
        if tables and (config.get("relocation_jump_tables") or
                       config.get("relocation_shared_jump_tables")):
            for section in tables:
                config["relocations"].pop(section, None)
            config["relocation_jump_tables"] = {}
            config["relocation_shared_jump_tables"] = tables
        yield config, floor
    if not seen:
        raise ValueError("empty unit checkpoint")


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
