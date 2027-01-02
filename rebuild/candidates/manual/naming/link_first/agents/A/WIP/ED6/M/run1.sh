. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP
nice -n 10 $PY -B w/M/need2.py > w/M/need2.log 2>&1
for a in $(awk -F'\t' '$2=="compile"{print $1}' w/M/units.tsv); do grep -q "Toolchain-library" $W/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp && echo $a >> w/M/tool.rows || echo $a; done > w/M/todo.rows
wc -l w/M/todo.rows w/M/tool.rows; nice -n 10 $PY -B w/J/hdcc.py w/M/todo.rows w/M/new one; echo RUN1 END
