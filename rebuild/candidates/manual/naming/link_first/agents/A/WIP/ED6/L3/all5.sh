. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
bash $S/keep/ED2/restore.sh >/dev/null 2>&1; git -C $S/wt_ed2 checkout -q --detach $(sed 's/.*DROP=//' $K/L3/base.txt)
[ "$1" = 2 ] || bash $K/L3/redo1.sh > $K/L3/redo1.log 2>&1; grep -v "HEAD text" $K/L3/redo1.log | tail -8 | cut -c1-200
nice -n 10 bash $K/L3/redo2.sh > $K/L3/redo2.log 2>&1; tail -6 $K/L3/redo2.log | cut -c1-200; cut -f2 w/LEFT3/tests.tsv | sort | uniq -c; grep -v PASS w/LEFT3/tests.tsv | cut -c1-300; python3 $K/L3/mkdc.py
bash $K/L3/chain.sh build | grep -v "^ \|^C" | tail -22; echo ALL5 END
