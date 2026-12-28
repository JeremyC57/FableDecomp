S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_ALIVESLOT_1
for f in $(for t in $(seq 40 130); do echo /d2inlT$t; done; for t in $(seq 20 4 200); do echo /d2inlS$t; done); do bash $R/cc2.sh $R/v/00da7830.gp.cpp $R/v/sw2.obj $f; echo "$f $(python3 $L/tools/csz.py $R/v/sw2.obj 'Main@|1CIsThingAlive|GCScriptThing|GCIsThing' | awk '{printf "%s ",$1}')"; done > $R/v/sw2.out
