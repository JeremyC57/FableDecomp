#!/bin/bash
# tables.sh: the tables of a probe folder that already has its objects: coff.tsv, self.tsv, coffanon/unresolved.tsv (what gen/chain.sh reads).
#   LP, FABLE_ROOT as for build_objs.py      CENSUS   the census cache of the same commit, only read
set -e -o pipefail
P=$(cd "$(dirname "$0")" && pwd); export PYTHONDONTWRITEBYTECODE=1 LP FABLE_ROOT CENSUS=${CENSUS:?}; cd "${LP:?}"
nice -n 15 python3 "$P/coffscan.py" "$LP/obj" "$LP/coff.tsv.new"; mv -f "$LP/coff.tsv.new" "$LP/coff.tsv"
nice -n 15 python3 "$P/mk_coffonly.py"
mkdir -p "$LP/coffanon"; cp --remove-destination "$LP/coffonly/link.log" "$LP/coffanon/link.log"
nice -n 15 python3 "$P/analyze.py" coffanon --alias-out "$LP/coffanon/alias.rsp" > "$LP/coffanon/analyze.out"
head -4 "$LP/coffanon/analyze.out"
