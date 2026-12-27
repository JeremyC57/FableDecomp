# queue5.sh PID: waits for the running build (pid $1), then the kits of r/queue.txt (tag kit) one after the other; the list is read anew before each kit
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; while kill -0 $1 2>/dev/null; do sleep 5; done
while l=$(grep -v '^#' $L/r/queue.txt | head -1); [ -n "$l" ]; do set -- $l; sed -i "s/^$1 $2\$/#$1 $2/" $L/r/queue.txt
n=$(grep -c . $L/in/$2/rows.txt); g=$(python3 -c "d={};exec(open('$L/in/$2/readme_items.py').read(),d);print(d.get('SUBJECT','PDB and STLport names of NROWS landed rows').replace('NROWS','$n'))" 2>/dev/null); [ -n "$g" ] || g="PDB and STLport names of $n landed rows"
bash $L/r/full.sh $2 $1 "$g" > $L/r/${1}full.out 2>&1; done
echo QUEUE5DONE
