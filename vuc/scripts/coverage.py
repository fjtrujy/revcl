#!/usr/bin/env python3
"""Inventory every original VUC function as EXACT, RUNTIME_EXACT, EXPERIMENTAL or UNRESOLVED.

This is a symbol-level work queue, not a byte score or evidence of TU
ownership for global symbols. Size-independent region checkpoints are experimental only.
The compiler-specific exact manifests grant
EXACT status; historical partials for promoted identities are not counted twice.
"""
import argparse
import importlib.util
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location("vuc_decomp", ROOT / "vuc/scripts/decomp.py")
decomp = importlib.util.module_from_spec(spec)
spec.loader.exec_module(decomp)
CONFIG = ROOT / "vuc/config"
OUTPUT = CONFIG / "function_status.tsv"


def manifest_identity(path):
    config = json.loads((ROOT / path).read_text())
    return config["function"], int(config["address"], 0), config["size"]


def region_checkpoint(path):
    """Validate a size-independent experimental record, never exact credit."""
    config = json.loads((ROOT / path).read_text())
    record = config["verification"]
    source = config["source"]
    if not source.startswith("vuc/probes/"):
        raise ValueError("region experiment must live in vuc/probes/")
    if (record["scope"] != "experimental_instruction_regions" or
            record["original_sha256"] != decomp.CANONICAL_SHA256 or
            record["function"] != config["function"] or
            record["original_extent"] != config["size"] or
            record["flags"] != config["flags"] or
            record["source_sha256"] != hashlib.sha256((ROOT / source).read_bytes()).hexdigest()):
        raise ValueError("stale region checkpoint: " + path)
    dependencies = {p: hashlib.sha256((ROOT / p).read_bytes()).hexdigest()
                    for p in config.get("dependencies", [])}
    if dependencies != record["dependency_sha256"]:
        raise ValueError("stale region dependencies: " + path)
    size = min(record["candidate_extent"], record["original_extent"])
    previous, count = -1, 0
    excluded = record["excluded_dispatch_relocations"]
    if size <= 0 or any(not 0 <= off < record["candidate_extent"] for off in excluded):
        raise ValueError("invalid experimental extent or relocation")
    for start, end in record["regions"]:
        if not previous < start < end <= size or any(start <= off < end for off in excluded):
            raise ValueError("invalid or excluded instruction region")
        count += end - start
        previous = end
    if not 0 < count == record["matched_instruction_bytes"]:
        raise ValueError("invalid region score")
    return record


def region_manifests():
    paths = json.loads((CONFIG / "region_experimental_candidates.json").read_text())
    identities = set()
    for path in paths:
        region_checkpoint(path)
        key = manifest_identity(path)
        if key in identities:
            raise ValueError("duplicate region checkpoint identity: " + path)
        identities.add(key)
    return paths


def combined_manifests():
    """Combine accepted identities and select the strongest verified partial.

    The legacy selected list deliberately retains old compiler recipes. The
    configured list is independent; neither compiler suite is rewritten.
    This projection is for project-wide tracking only.
    """
    exact = (json.loads((CONFIG / "exact_candidates.json").read_text()) +
             json.loads((CONFIG / "gas_configured_exact_candidates.json").read_text()) +
             json.loads((CONFIG / "archived_exact_candidates.json").read_text()))
    accepted = {manifest_identity(path) for path in exact}
    if len(accepted) != len(exact):
        raise ValueError("duplicate exact identity across compiler suites")
    selected = (json.loads((CONFIG / "selected_candidates.json").read_text()) +
                json.loads((CONFIG / "gas_configured_partial_candidates.json").read_text()))
    floors = {}
    for filename in ("partial_byte_checkpoints.json",
                     "gas_configured_partial_checkpoints.json"):
        for path, row in json.loads((CONFIG / filename).read_text()).items():
            identity = (row["function"], int(row["address"], 0), row["original_size"])
            if manifest_identity(path) != identity:
                raise ValueError("stale checkpoint identity: " + path)
            floors[path] = row["exact_bytes_floor"]
    best = {}
    for path in selected:
        identity = manifest_identity(path)
        if identity in accepted:
            continue
        if identity not in best or floors.get(path, -1) > floors.get(best[identity], -1):
            best[identity] = path
    # Strict partials take precedence, even if a different region candidate
    # has a higher diagnostic score. Exact identities are always excluded.
    for path in region_manifests():
        identity = manifest_identity(path)
        if identity not in accepted:
            best.setdefault(identity, path)
    return exact, list(best.values())


def classify(info, exact_paths, exploratory_paths):
    original = {(f["name"], f["address"], f["size"]): f for f in info["functions"]}
    accepted = {}
    exploratory = {}
    for paths, dest, status in (
        (exact_paths, accepted, "EXACT"),
        (exploratory_paths, exploratory, "EXPERIMENTAL"),
    ):
        for name in paths:
            manifest = ROOT / name
            config = json.loads(manifest.read_text())
            key = (config["function"], int(config["address"], 0), config["size"])
            if key not in original:
                raise ValueError("manifest does not identify an original function: " + name)
            if key in dest:
                raise ValueError("duplicate " + status + " manifest: " + name)
            if status == "EXACT" and not config["source"].startswith("vuc/src/"):
                raise ValueError("EXACT manifest must have accepted reconstruction source: " + name)
            if status == "EXPERIMENTAL" and key not in accepted and not config["source"].startswith("vuc/probes/"):
                raise ValueError("unaccepted experiment must live in vuc/probes/: " + name)
            dest[key] = (name, config["source"])
    runtime = {}
    runtime_rows = json.loads((CONFIG / "runtime_functions.json").read_text())
    verification = json.loads((CONFIG / "runtime_function_verification.json").read_text())
    if (verification["scope"] != "original_zero_st_size_runtime_functions" or
            verification["original_sha256"] != decomp.CANONICAL_SHA256):
        raise ValueError("runtime verification reference differs from canonical ELF")
    verified = {r["symbol"]: r for r in verification["results"]}
    if (len(verified) != len(verification["results"]) or
            set(verified) != {r["symbol"] for r in runtime_rows} or
            sum(r["exact_bytes"] for r in verified.values()) != verification["exact_bytes"]):
        raise ValueError("runtime verification inventory mismatch")
    for row in runtime_rows:
        proof = verified[row["symbol"]]
        if (proof["size"] != row["size"] or proof["exact_bytes"] != row["size"] or
                proof["relocations"] != row["relocations"]):
            raise ValueError("runtime verification mismatch: " + row["symbol"])
        key = (row["symbol"], int(row["address"], 0), row["elf_size"])
        if key not in original or key[2] != 0 or key in runtime or row["size"] <= 0:
            raise ValueError("invalid recovered runtime identity: " + row["symbol"])
        f = original[key]
        next_address = min([info["text"]["address"] + info["text"]["size"]] +
                           [n["address"] for n in info["functions"] if n["address"] > f["address"]])
        if f["address"] + row["size"] > next_address:
            raise ValueError("runtime extent crosses original symbol boundary")
        runtime[key] = row
    if set(runtime) != {key for key in original if key[2] == 0}:
        raise ValueError("runtime manifest must account for every zero-size text symbol")
    result = []
    for f in info["functions"]:
        key = f["name"], f["address"], f["size"]
        if key in accepted:
            state, manifest, source = "EXACT", *accepted[key]
        elif key in exploratory:
            state, manifest, source = "EXPERIMENTAL", *exploratory[key]
        elif key in runtime:
            row = runtime[key]
            state, manifest = "RUNTIME_EXACT", "vuc/config/runtime_functions.json"
            source = "vuc/src/LibcCsu.c" if row["object"] == "compiler-generated" else row["object"]
        else:
            state, manifest, source = "UNRESOLVED", "-", "-"
        size = runtime[key]["size"] if key in runtime else f["size"]
        result.append((f["address"], size, state, manifest, source, f["name"]))
    return result


def table(rows):
    lines = ["address\tsize\tstatus\tmanifest\tcandidate_source\tsymbol\telf_size"]
    for address, size, state, manifest, source, symbol in rows:
        lines.append("0x%08x\t%d\t%s\t%s\t%s\t%s\t%d" %
                     (address, size, state, manifest, source, symbol,
                      0 if state == "RUNTIME_EXACT" else size))
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true")
    args = parser.parse_args()
    _, info = decomp.load()
    exact, exploratory = combined_manifests()
    result = classify(info, exact, exploratory)
    for state in ("EXACT", "RUNTIME_EXACT", "EXPERIMENTAL", "UNRESOLVED"):
        print("%s: %d function symbols" % (state, sum(x[2] == state for x in result)))
    print("Whole-binary matching status: UNAVAILABLE")
    if args.write:
        OUTPUT.write_text(table(result))
        print("wrote " + str(OUTPUT.relative_to(ROOT)))
    else:
        print(table(result), end="")


if __name__ == "__main__":
    main()
