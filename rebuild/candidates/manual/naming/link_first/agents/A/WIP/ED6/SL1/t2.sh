# t.sh ROW.. : compiles the rows as they stand in the worktree into w/SL1/o and reads them (functions, tables)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; W=$N/w/tw2 FABLE_ROOT=$N/w/tw2 FABLE_REPO=$N/w/tw2; export N W KEEP FABLE_ROOT FABLE_REPO; printf '%s\n' "$@" > w/SL1/rows
for a in "$@"; do [ -f w/SL1/o/$a.obj ] && mv -f w/SL1/o/$a.obj w/SL1/o/$a.old; done; $PY -B w/J/hdcc.py w/SL1/rows w/SL1/o one | grep -v "bad 0"
$PY -c "
import sys; R=sys.argv[1:]; L=[l for l in open('w/M/units.tsv') if l[:8] not in R]; open('w/SL1/units','w').write(''.join(L)+''.join('%s\thave\tw/SL1/o/%s.obj\n'%(r,r) for r in R))" "$@"
UNITS=w/SL1/units $PY -B w/M/m1.py w/SL1/r w/SL1/rows; tail -n +2 w/SL1/r.copies.tsv | cut -c1-360; grep "own\|used" w/SL1/r.num.txt; UNITS=w/SL1/units $PY -B w/M/m3.py w/SL1/r3 w/SL1/rows; tail -n +2 w/SL1/r3.slots.tsv | cut -c1-240 | head -12; grep "table\|slot" w/SL1/r3.tnum.txt
