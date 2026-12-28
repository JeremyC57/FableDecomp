S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_ALIVESLOT_1
for t in $(seq 30 3 160); do bash $R/cc2.sh $R/v/00da6d50.gp.cpp $R/v/sw$1.obj /d2inlT$t; echo "$t $(python3 $L/tools/csz.py $R/v/sw$1.obj 'Main@|1CIsThingAlive|GCScriptThing' | awk '{printf "%s ",$1}')"; done
