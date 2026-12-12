#!/usr/bin/env python3
"""Render all original VUC symbol-function byte scores from verified manifests.

Exact scores come from the compiler-specific manifests after candidate tests.
Strict partial scores come from passed compiler-specific checkpoint reports.
Experimental region scores come from independent source-bound region records.
This is not a whole-linked-ELF byte-score or proof of exact final binary.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[2]
VUC = ROOT / "vuc"
CONFIG = VUC / "config"


def load_module(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def demangle(names):
    if shutil.which("c++filt"):
        result = subprocess.run(["c++filt", "-n"], input="\n".join(names) + "\n",
                                capture_output=True, text=True, check=True)
        lines = result.stdout.splitlines()
        if len(lines) != len(names):
            raise ValueError("Demangler result count differs from symbols")
        return lines
    return names


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--partial-report", type=Path, required=True,
                    help="legacy compiler checkpoint report")
    ap.add_argument("--gas-partial-report", type=Path, required=True,
                    help="configured GAS compiler checkpoint report")
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args()
    coverage = load_module(VUC / "scripts/coverage.py", "vuc_cov_report")
    exact, selected = coverage.combined_manifests()
    parts = {}
    legacy = set(json.loads((CONFIG / "selected_candidates.json").read_text())) - set(
        json.loads((CONFIG / "exact_candidates.json").read_text()))
    configured = set(json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text()))
    partial_matcher = load_module(VUC / "scripts/match_partial_checkpoints.py", "vuc_partial_report")
    for filename, expected, baseline_name in (
            (args.partial_report, legacy, "partial_byte_checkpoints.json"),
            (args.gas_partial_report, configured, "gas_configured_partial_checkpoints.json")):
        report = json.loads(filename.read_text())
        if (report["regressions"] or report["whole_binary_score"] is not None or
                report["exact_acceptance"] or
                report["scope"] != "selected_nonexact_original_function_experiments"):
            raise ValueError("Not a valid passed partial checkpoint report: " + str(filename))
        entries = {r["manifest"]: r for r in report["results"]}
        if len(entries) != len(report["results"]) or set(entries) != expected:
            raise ValueError("Partial report does not match compiler-specific manifest: " + str(filename))
        verified = [r for r in entries.values() if r["status"] in ("PARTIAL", "EXACT_READY")]
        if (sum(r["exact_bytes"] for r in verified) != report["verified_partial_bytes"] or
                sum(r["original_size"] for r in verified) != report["verified_original_function_bytes"]):
            raise ValueError("Partial report totals differ: " + str(filename))
        baseline = json.loads((CONFIG / baseline_name).read_text())
        if partial_matcher.check_baseline(list(entries.values()), baseline):
            raise ValueError("Partial report falls below current protected checkpoints: " + str(filename))
        for path, entry in entries.items():
            identity = (entry["function"], int(entry["address"], 0), entry["original_size"])
            if identity != coverage.manifest_identity(path):
                raise ValueError("Stale partial identity: " + path)
            config = json.loads((ROOT / path).read_text())
            source_hash = hashlib.sha256((ROOT / config["source"]).read_bytes()).hexdigest()
            if (entry["source"] != config["source"] or
                    entry["source_sha256"] != source_hash or
                    entry["flags"] != config.get("flags", ["-O2"])):
                raise ValueError("Stale partial source or compiler flags: " + path)
        parts.update(entries)
    _, elf = load_module(VUC / "scripts/decomp.py", "vuc_d_report").load()
    rows = coverage.classify(elf, exact, selected)
    names = demangle([row[5] for row in rows])
    exact_rows, runtime_rows, partial_rows, region_rows, unresolved_rows = [], [], [], [], []
    region_paths = set(coverage.region_manifests())
    for row, name in zip(rows, names):
        addr, size, state, manifest, src, symbol = row
        display = chr(96) + name.replace(chr(96), "'") + chr(96)
        if state == "EXACT":
            if size <= 0:
                raise ValueError("Zero-sized symbol cannot be exact")
            exact_rows.append((addr, size, size, 0, display))
        elif state == "RUNTIME_EXACT":
            runtime_rows.append((addr, size, size, 0, display))
        elif state == "EXPERIMENTAL" and manifest in region_paths:
            record = coverage.region_checkpoint(manifest)
            region_rows.append((addr, size, record["matched_instruction_bytes"],
                                record["candidate_extent"], display))
        elif state == "EXPERIMENTAL":
            entry = parts[manifest]
            if (entry["function"] != symbol or
                    int(entry["address"], 16) != addr or
                    entry["original_size"] != size):
                raise ValueError("Stale partial identity: " + manifest)
            score = entry.get("exact_bytes") if entry["status"] in (
                "PARTIAL", "EXACT_READY") else None
            partial_rows.append((addr, size, score,
                                 size - score if score is not None else None,
                                 display))
        else:
            unresolved_rows.append((addr, size, None, None, display))
    scored = [r for r in partial_rows if r[2] is not None]
    all_original_named_bytes = sum(r[1] for r in exact_rows + runtime_rows + partial_rows + region_rows + unresolved_rows)
    exact_original_named_bytes = sum(r[1] for r in exact_rows)
    if len(exact_rows) != len(exact):
        raise ValueError("Exact manifest totals differ")

    lines = [
        "# VUC 2004.1 — original-function byte-match inventory",
        "",
        "Generated from the canonical VUC ELF symbol inventory, accepted exact",
        "function manifests, and successful historical GCC 3.3.3",
        "relocation/literal-verified partial-checkpoint runs for both compiler",
        "configurations, plus independently verified experimental instruction regions.",
        "Promoted identities are counted once; selected partials",
        "use the strongest protected checkpoint.",
        "",
        "**Current whole-ELF status: 100% (314,338/314,338 bytes).** Commit `6f841c01`",
        "(December 12, 2026) closes all remaining functions and the entire executable.",
        "The original SHA-256 is `14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf`.",
        "See the [current reproduction procedure](../../docs/VUC_REPRODUCIBLE_BUILD.md).",
        "",
        "The following totals preserve the older independently authenticated *isolated",
        "function-manifest* checkpoint, not the current executable completion status.",
        "",
        "## Historical checkpoint totals",
        "",
        f"- Named text symbols: **{len(rows)}**.",
        f"- **{len(exact_rows)}** exact functions ({len(exact_rows) / len(rows):.2%} of named symbols), **{sum(r[1] for r in exact_rows):,}**"
        " verified exact instruction bytes.",
        f"- **{len(runtime_rows)}** independently verified runtime functions with zero ELF st_size, "
        f"**{sum(r[1] for r in runtime_rows):,}** recovered instruction bytes.",
        f"- **{len(exact_rows) + len(runtime_rows)}** total byte-exact bodies "
        f"({(len(exact_rows) + len(runtime_rows)) / len(rows):.2%} of named symbols), "
        f"**{sum(r[1] for r in exact_rows + runtime_rows):,}** instruction bytes including runtime.",
        f"- Source-reconstructed exact functions occupy **{exact_original_named_bytes:,}/{all_original_named_bytes:,}** "
        f"original bytes across all known named function extents (**{exact_original_named_bytes / all_original_named_bytes:.1%}**). "
        "This is a *strict accepted-function extent ratio*, NOT whole-ELF byte matching.",
        f"- **{len(partial_rows) + len(region_rows)}** selected experimental functions, "
        f"**{len(scored)}** eligible original-length partials matching "
        f"**{sum(r[2] for r in scored):,}/{sum(r[1] for r in scored):,}** bytes",
        "  within those partial functions only.",
        f"- **{len(region_rows)}** size-independent region experiments matching "
        f"**{sum(r[2] for r in region_rows):,}/{sum(r[1] for r in region_rows):,}** original instruction bytes.",
        "  Region scores exclude unverified dispatch instructions and do not count as strict partials.",
        f"- **{len(unresolved_rows)}** unresolved symbols; all six zero-sized ELF symbols have recovered extents.",
        "- Historical isolated-function checkpoint only; superseded by the full ELF gate.",
        "",
        "## Strict partial checkpoints (sorted by missing instruction bytes)",
        "",
        "| Original address | Function | Original size | Verified bytes | Missing bytes |",
        "| --- | --- | ---: | ---: | ---: |",
    ]
    for addr, size, score, missing, name in sorted(
        partial_rows, key=lambda r: (r[3] is None,
                                    r[3] if r[3] is not None else 0, r[0])):
        lines.append(f"| {addr:#010x} | {name} | {size} | "
                     f"{str(score) + '/' + str(size) if score is not None else 'UNVERIFIED'}"
                     f" | {missing if missing is not None else '—'} |")
    lines += [
        "",
        "## Size-independent experimental instruction regions",
        "",
        "Only complete instructions at identical original offsets are counted, after relocation",
        "authentication. Candidate extent may differ. These scores are not exact acceptance,",
        "strict partial credit, semantic equivalence, or a whole-ELF score.",
        "",
        "| Original address | Function | Original size | Candidate size | Verified region bytes |",
        "| --- | --- | ---: | ---: | ---: |",
    ]
    for addr, size, score, extent, name in sorted(region_rows, key=lambda r: (r[1], r[0])):
        lines.append(f"| {addr:#010x} | {name} | {size} | {extent} | {score}/{size} |")
    lines += [
        "",
        "## Unresolved function symbols",
        "",
        "| Original address | Function | Original size | Verified bytes |",
        "| --- | --- | ---: | ---: |",
    ]
    for addr, size, _, _, name in sorted(unresolved_rows,
                                         key=lambda r: (r[1] == 0, r[1], r[0])):
        lines.append(f"| {addr:#010x} | {name} | {size} | — |")
    lines += [
        "",
        "## Independently recovered runtime functions",
        "",
        "Raw ELF st_size remains zero. Recovered extents end at actual terminal instructions;",
        "inter-function alignment is excluded. Verification uses pinned Debian CRT objects",
        "and the compiler-generated PIC thunk. See [runtime recovery](2026-11-26-runtime-recovery.md).",
        "",
        "| Original address | Function | Recovered extent | Verified bytes |",
        "| --- | --- | ---: | ---: |",
    ]
    for addr, size, _, _, name in sorted(runtime_rows):
        lines.append(f"| {addr:#010x} | {name} | {size} | {size}/{size} |")
    lines += [
        "",
        "## Accepted byte-exact function symbols",
        "",
        "| Original address | Function | Original size | Verified bytes |",
        "| --- | --- | ---: | ---: |",
    ]
    for addr, size, _, _, name in sorted(exact_rows):
        lines.append(f"| {addr:#010x} | {name} | {size} | {size}/{size} |")
    lines += [
        "",
        "This inventory is a dated verification snapshot. The historical source",
        "compiler and original vendor reference are obtained separately and",
        "are not committed. To regenerate: run both compiler-specific exact and",
        "partial checkpoint suites, then this report renderer with both reports.",
        "",
    ]
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text("\n".join(lines))
    print(f"{len(exact_rows)} exact, {len(partial_rows) + len(region_rows)} experimental, "
          f"{len(unresolved_rows)} unresolved; {sum(r[2] for r in scored)}/"
          f"{sum(r[1] for r in scored)} authenticated partial bytes")


if __name__ == "__main__":
    main()
