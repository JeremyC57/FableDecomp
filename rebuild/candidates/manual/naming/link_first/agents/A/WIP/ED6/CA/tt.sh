# tt.sh : writes the tests and runs them on the kit's objects and on HEAD's (w/CARRAY1, w/CAHEAD)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
python3 $K/CA/tCARRAY.py w/CARRAY1 && rm -rf w/CAHEAD/rebuild/tests && cp -r w/CARRAY1/rebuild/tests w/CAHEAD/rebuild/; for d in CARRAY1 CAHEAD; do python3 -B testchk.py w/$d/rows w/$d/on/obj w/$d/t.tsv w/$d > w/$d/t.log 2>&1; echo "== $d"; tail -3 w/$d/t.log | cut -c1-400; cut -c1-500 w/$d/t.tsv; done
