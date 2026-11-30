#!/usr/bin/env bash
# deflink527.sh (NF527: deflink504 with the planted copy placed FIRST in the planted NEW set). deflink504.sh <tag> <watch regex> <planted obj> <HEAD objs...> -- <NEW objs...>: RHP8-6 definer link. link377 (VC7.1 /FORCE /DLL) of
#   HEAD v NEW (each = the unit's objects, one object per TU, + the same definer / binder objects)   -> evidence/link_<tag>_def.txt
#   NEW v NEW + a planted copy of <planted obj> (a strong definer)                                   -> evidence/link_<tag>_plant.txt
# The planted set must show exactly one more duplicate. Absolute paths (link377 names objects by their path parts). Launch with nohup.
: ${S:?}; W=$S/w22/agentNF527; t=$1; watch=$2; plant=$3; shift 3; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
H=(); N=(); s=H; for x in "$@"; do if [ "$x" = "--" ]; then s=N; continue; fi; x=$(readlink -f $x); if [ $s = H ]; then H+=($x); else N+=($x); fi; done
P=$W/work/plant_$t/a/b/c/d; mkdir -p $P; cp $plant $P/planted_copy.obj
timeout 900 python3 tools/link377.py ${t}_def "$watch" "${H[@]}" -- "${N[@]}" > /dev/null 2>&1
timeout 900 python3 tools/link377.py ${t}_plant "$watch" "${N[@]}" -- $P/planted_copy.obj "${N[@]}" > /dev/null 2>&1
echo done > work/deflink_$t.done
