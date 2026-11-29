#!/usr/bin/env bash
# census483.sh <label> <addr-file>: compile the HEAD source of every census address (defobj.py, VC7.1, the row's flags) into
# work/g/<a>_D/<a>.obj (skips ones already there); census compiles take no locks (coordinator 2026-11-28). Writes work/census_<label>.done.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF490; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
todo=""; for t in $(cat $2); do [ -f work/g/${t}_D/$t.obj ] || todo="$todo $t"; done
[ -n "$todo" ] && timeout 3600 python3 tools/defobj.py $todo > work/census_$1.out 2>&1
echo done > work/census_$1.done
