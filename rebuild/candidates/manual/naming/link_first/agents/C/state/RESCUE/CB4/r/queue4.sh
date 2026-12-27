# queue4.sh: waits for queue3 (pid $1), then h1 and the five R2 kits one after the other
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; while kill -0 $1 2>/dev/null; do sleep 5; done
bash $L/r/full.sh C_R3HDR_1 h1 "PDB names of 23 landed rows through header switches" > $L/r/h1full.out 2>&1
for k in 1 2 3 4 5; do n=$(grep -c . $L/in/C_R2PLAIN_$k/rows.txt)
bash $L/r/full.sh C_R2PLAIN_$k r2p$k "STLport and PDB names of $n landed rows, part $k" > $L/r/r2p${k}full.out 2>&1; done
echo QUEUE4DONE
