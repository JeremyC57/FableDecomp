# queue7.sh: kits of r/queue.txt (tag kit) one after the other, the list read anew before each; a line "pre tag kit" repeats only the pre-check and what follows it; a line "redo tag kit" repeats only the build with the inputs that are there
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4
[ -n "$1" ] && while kill -0 $1 2>/dev/null; do sleep 5; done
while l=$(grep -v '^#' $L/r/queue.txt | head -1); [ -n "$l" ]; do sed -i "0,/^$l\$/s//#$l/" $L/r/queue.txt; set -- $l; R=; [ $1 = redo ] && { R=1; shift; }; if [ $1 = run ]; then bash $2; continue; fi; if [ $1 = pt ]; then bash $L/r/pt.sh $3; if grep -q 'ST6 STOP' $L/r/$3.pt.out; then sed -i "s/^[a-z0-9]* $3\$/#STOP6 &/" $L/r/queue.txt; echo "$3 STOP6" >> $L/r/stop6.txt; fi; continue; fi; if [ $1 = pre ]; then bash $L/tools/preb.sh $3 > $L/$3.pb.log 2>&1; bash $L/r/after.sh $3 > $L/r/$3.after.out 2>&1; continue; fi
n=$(grep -c . $L/in/$2/rows.txt); g=$(python3 -c "d={};exec(open('$L/in/$2/readme_items.py').read(),d);print(d.get('SUBJECT','PDB and STLport names of NROWS landed rows').replace('NROWS','$n'))" 2>/dev/null); [ -n "$g" ] || g="PDB and STLport names of $n landed rows"
if [ -n "$R" ]; then rm -f $L/$2.chain.log $L/$2.pb.log; nice -n 10 bash $L/r/residpre.sh $2; nohup bash $L/r/after.sh $2 > $L/r/$2.after.out 2>&1 & bash $L/tools/bp.sh $2 $1.pt.log "$g" > $L/r/${1}redo.out 2>&1
else rm -f $L/$2.chain.log $L/$2.pb.log; nohup bash $L/r/after.sh $2 > $L/r/$2.after.out 2>&1 & bash $L/r/full.sh $2 $1 "$g" > $L/r/${1}full.out 2>&1; fi; done
echo QUEUE7DONE
