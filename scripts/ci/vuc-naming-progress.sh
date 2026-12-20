#!/bin/sh
# VUC declaration review is optional developer tooling, not a native build dependency.
set -eu
cd "$(dirname "$0")/../.."
mode=${1:---check}
case "$mode" in
  --scan)
    llvm=${LLVM_CONFIG:-llvm-config-14}
    scratch=$(mktemp -d "${TMPDIR:-/tmp}/revcl-vuc-naming.XXXXXXXX")
    trap 'rm -rf "$scratch"' EXIT HUP INT TERM
    cc -std=c99 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror \
       -I"$("$llvm" --includedir)" tools/vuc-ast-audit.c \
       -L"$("$llvm" --libdir)" -lclang -o "$scratch/audit"
    "$scratch/audit" "$PWD" "$PWD"/vuc/src/*.cpp > "$scratch/raw.tsv"
    LC_ALL=C sort -u "$scratch/raw.tsv" > docs/vuc-naming-declarations.tsv
    mode=--update ;;
  --update|--check) ;;
  *) echo "usage: $0 [--scan|--update|--check]" >&2; exit 2 ;;
esac
# Reject duplicate canonical record definitions in the committed inventory.
# --scan refreshes this inventory from source; --check is intentionally offline.
awk -F '\t' '
  $1 == "record" && ($3 ~ /^IR(::|$)/ ||
    ($3 == "" && ($4 ~ /^AST/ || $4 == "InstructionList" ||
     $4 == "SymbolTable" || $4 == "FlexLexer" || $4 == "yyFlexLexer"))) {
    key = $3 "::" $4
    if (++seen[key] > 1) {
      print "Duplicate canonical declaration: " key > "/dev/stderr"
      failed = 1
    }
  }
  END { exit failed }
' docs/vuc-naming-declarations.tsv
scratch=$(mktemp "${TMPDIR:-/tmp}/revcl-vuc-progress.XXXXXXXX")
trap 'rm -f "$scratch"' EXIT HUP INT TERM
{
cat <<'TEXT'
# VUC naming progress

The fixed baseline is the canonical production tree at `3afe8ae3`.
The optional C/libclang 14 audit records source-located declarations, including
separate per-unit type views, declarations without parameter names and short
conventional names. Counts are review queues, not correctness bugs. Real
original ELF symbol names are protected; no goal of renaming every short name.

| Review category | Baseline | Current | Change |
| --- | ---: | ---: | ---: |
TEXT
awk -F '\t' 'FNR==NR { baseline[$1]++; next } { current[$1]++ } END {
  split("record field field-review parameter-review variable-review enum-review", categories," ");
  split("Record definitions|Other fields|Generic fields|Parameters requiring review|Variables requiring review|Generic enumerators", labels,"|");
  for (i=1;i<=6;i++) {k=categories[i]; printf "| %s | %d | %d | %+d |\n",labels[i],baseline[k],current[k],current[k]-baseline[k]}
}' docs/vuc-naming-baseline.tsv docs/vuc-naming-declarations.tsv
cat <<'TEXT'

The baseline and current declaration inventories are `vuc-naming-baseline.tsv`
and `vuc-naming-declarations.tsv` (category, location, owner, identifier, type).
Evidence-backed resolutions are in `vuc-naming-resolutions.tsv`. Re-run
`sh scripts/ci/vuc-naming-progress.sh --scan` on a Linux development host with
libclang 14 development headers and `llvm-config-14` installed. This regenerates
the inventory and report. Use `--check` to verify report consistency and
check for duplicate canonical AST/IR and selected supporting records in the
inventory without requiring Clang libraries; it does not reparse source. The generated parser and
scanner remain in the census, but generator-internal variables are not targeted
blindly. See `VUC_CLEANUP_PLAN.md` for the acceptance rules.
TEXT
} > "$scratch"
if [ "$mode" = --update ]; then cp "$scratch" docs/VUC_NAMING_PROGRESS.md; else cmp "$scratch" docs/VUC_NAMING_PROGRESS.md; fi
