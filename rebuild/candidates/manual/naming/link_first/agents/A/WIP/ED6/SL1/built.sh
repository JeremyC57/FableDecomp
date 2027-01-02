# built.sh KIT ROW.. : functions, copies and class tables of the built objects, compared with Fable.exe -> w/UN/KIT/copies.txt
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP; k=$1; shift; O=$S/codex_review/kits/$k/_work/obj; [ -d $O ] || O=$S/lanes/ED2/work_$k/obj
printf '%s\n' "$@" > w/SL1/brows; $PY -c "
import sys; O=sys.argv[1]; R=sys.argv[2:]; L=[l for l in open('w/M/units.tsv') if l[:8] not in R]; open('w/SL1/bunits','w').write(''.join(L)+''.join('%s\thave\t%s/%s.new.obj\n'%(r,O,r) for r in R))" $O "$@"
{ echo "The built objects of the rows: every function with an address, compared with Fable.exe (bytes and call targets)."; echo "rows: $(echo "$@" | wc -w)"
KITNAMES=$S/codex_review/kits/$k UNITS=w/SL1/bunits $PY -B w/M/m1.py w/SL1/br w/SL1/brows; cat w/SL1/br.num.txt; echo; echo "Copies that are not equal (home, row, kind, state, used, by, size, hash, home, name):"; tail -n +2 w/SL1/br.copies.tsv | cut -c1-400; echo; echo "Class tables:"
KITNAMES=$S/codex_review/kits/$k UNITS=w/SL1/bunits $PY -B w/M/m3.py w/SL1/br3 w/SL1/brows; cat w/SL1/br3.tnum.txt; echo; echo "Slots that differ:"; tail -n +2 w/SL1/br3.slots.tsv | cut -c1-300; } > w/UN/$k/copies.txt 2>&1
