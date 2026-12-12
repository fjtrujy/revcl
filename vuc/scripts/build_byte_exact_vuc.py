#!/usr/bin/env python3
"""Build all 22 VUC translation units with the period toolchain and verify SHA-256."""

from __future__ import annotations

import argparse
import json
import os
import pathlib
import shutil
import stat
import subprocess
import sys
import tempfile


def load_units(repo_root: pathlib.Path) -> list[str]:
    tsv = (repo_root / "vuc/config/source_units.tsv").read_text().splitlines()
    units = []
    for line in tsv:
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        for col in line.split("\t"):
            if col.endswith(".cpp"):
                units.append(col)
                break
    return units


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default="/toolchain/g++-0pre3")
    parser.add_argument("--period-root", default="/toolchain/period-link")
    parser.add_argument("--output", default="/tmp/vuc_byte_exact")
    parser.add_argument("--work-dir", default=None)
    parser.add_argument("--skip-gate", action="store_true")
    args = parser.parse_args()

    repo_root = pathlib.Path(__file__).resolve().parents[2]
    period_root = pathlib.Path(args.period_root).resolve()
    units = load_units(repo_root)
    build = json.loads((repo_root / "vuc/config/build.json").read_text())
    if len(units) != 22 or len(set(units)) != len(units):
        raise ValueError("Invalid historical VUC unit order")
    if set(build["units"]) - set(units):
        raise ValueError("Unknown historical VUC compiler override")

    work_dir_ctx = None
    if args.work_dir:
        work_dir = pathlib.Path(args.work_dir).resolve()
        if work_dir.exists():
            shutil.rmtree(work_dir)
        work_dir.mkdir(parents=True)
    else:
        work_dir_ctx = tempfile.TemporaryDirectory(prefix="vuc_exact_")
        work_dir = pathlib.Path(work_dir_ctx.name)

    try:
        period_as = work_dir / "as"
        shutil.copy2(period_root / "usr/bin/as", period_as)
        period_as.chmod(period_as.stat().st_mode | stat.S_IXUSR)
        as_env = os.environ.copy()
        as_env["LD_LIBRARY_PATH"] = str(period_root / "usr/lib")

        objs: list[str] = []
        for unit in units:
            stem = unit[:-4]
            cfg = json.loads((repo_root / f"vuc/config/units/{stem}.json").read_text())
            src = repo_root / cfg["source"]
            # Keep the original unit filenames, source ownership and link order.
            # Unit manifests retain the older matching flags as research evidence.
            flags = [*build["cxxflags"], *build["units"].get(unit, []),
                     f"-I{repo_root / 'vuc/src'}"]

            dst_cpp = work_dir / unit
            dst_s = work_dir / f"{stem}.s"
            dst_o = work_dir / f"{stem}.o"
            shutil.copy2(src, dst_cpp)

            subprocess.run(
                [args.compiler, "-S", *flags, unit, "-o", str(dst_s)],
                cwd=str(work_dir),
                check=True,
            )
            subprocess.run(
                [str(period_as), str(dst_s), "-o", str(dst_o)],
                env=as_env,
                check=True,
            )
            objs.append(str(dst_o))

        out_path = pathlib.Path(args.output).resolve()
        out_path.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(
            [
                "sh",
                str(repo_root / "vuc/scripts/link_period_objects.sh"),
                str(period_root),
                str(out_path),
                *objs,
            ],
            check=True,
        )

        if not args.skip_gate:
            subprocess.run(
                [
                    sys.executable,
                    str(repo_root / "vuc/scripts/whole_elf_gate.py"),
                    "--candidate",
                    str(out_path),
                ],
                check=True,
            )
        return 0
    finally:
        if work_dir_ctx is not None:
            work_dir_ctx.cleanup()


if __name__ == "__main__":
    raise SystemExit(main())
