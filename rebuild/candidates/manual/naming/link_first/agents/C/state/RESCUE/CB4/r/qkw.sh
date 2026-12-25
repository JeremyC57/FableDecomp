# qkw.sh KIT ROW...: qk.sh in lots of 12 rows, each lot under one hold of the shared trial lock (r/tl.sh); waits before each lot while the pre-check (preb.sh) or the test/pt step of this lane runs; ends DONE
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; K=$1; shift; [ $# -gt 0 ] || set -- $(cat $L/in/$K/rows.txt)
while [ $# -gt 0 ]; do n=$(( $# < 12 ? $# : 12 )); while pgrep -f "^(nice .*)?bash $L/(tools/preb|r/pt|r/pretest).sh" > /dev/null; do sleep 5; done; bash $L/r/tl.sh bash $L/r/qk.sh $K ${@:1:$n}; shift $n; done; echo DONE
