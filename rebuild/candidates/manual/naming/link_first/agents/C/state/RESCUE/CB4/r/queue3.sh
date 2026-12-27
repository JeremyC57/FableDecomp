# queue3.sh: waits for the build of C_R3PLAIN_2 (pid $1), then fe, k4, m1, m2 one after the other
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; while kill -0 $1 2>/dev/null; do sleep 5; done
bash $L/r/full.sh C_FOREACH_1 fe "real list iterator in the for_each names of 12 landed rows" > $L/r/fefull.out 2>&1
bash $L/r/full.sh C_R3PLAIN_4 k4 "PDB and STLport names of 55 landed rows" > $L/r/k4full.out 2>&1
bash $L/r/full.sh C_MAPCTOR_1 m1 "STLport names of 11 map constructor chains and their callers" > $L/r/m1full.out 2>&1
bash $L/r/full.sh C_MAPCTOR_2 m2 "STLport names of 20 map constructor chains and their callers" > $L/r/m2full.out 2>&1
echo QUEUE3DONE
