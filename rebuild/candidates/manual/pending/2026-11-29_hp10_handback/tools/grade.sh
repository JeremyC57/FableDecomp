#!/usr/bin/env bash
# grade.sh <paydir> <gdir> <addr...>: one vland_ns launch per row (own work dir, timeout 900), FABLE_ROOT = HP1 sandbox root,
# strict headers (STRICT=0 to turn off), no sweep. Writes <gdir>/<a>/vland.log and appends a summary line to <gdir>/done.txt.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP10
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
export FABLE_ROOT=${ROOTDIR:-$W/work/root} LANDVERIFY_STRICT_HEADERS=${STRICT:-1} NOSWEEP=1 VTOOL_T=${VTOOL_T:-600}
mkdir -p $2; PAY=$(readlink -f $1); G=$(readlink -f $2); shift 2; cd /home/user/FableDecomp
for a in "$@"; do
  mkdir -p $G/$a
  LANDVERIFY_WORK=$G/$a/wd timeout 900 python3 -u $W/tools/vland_ns.py $PAY/$a/payload.json $PAY/$a/oracle.tsv --recheck-landed > $G/$a/vland.log 2>&1
  echo "$a rc=$? $(grep -E "^ *$a +(MATCH|RELOCATION|DIFFER|SRC_FAIL|NOT_|HEADER_POLICY|RELOC_IDENTITY|OBJDUMP|LEAF|NO_ORACLE|OUTSIDE)" $G/$a/vland.log | head -1)" >> $G/done.txt
done
echo ALLDONE >> $G/done.txt
