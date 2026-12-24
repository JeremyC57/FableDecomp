# offcheck.sh HEADERDIFF HEADER: with every new switch off, does each row that sees HEADER (hdrcmp.py --list, include rows counted) preprocess to the same text? Clean tree wt_cb3; the edited include tree is a copy.
source cb.sh; cd $W; H=$2; T=$L/nv/off; rm -rf $T; mkdir -p $T/new; cp -r rebuild/include $T/new/include; mkdir -p $T/new/rebuild; mv $T/new/include $T/new/rebuild/include; (cd $T/new && git apply --unsafe-paths --directory= $1 2>/dev/null || patch -p1 -s < $1)
cmp -s $T/new/rebuild/include/$H rebuild/include/$H && { echo "header not changed"; exit 1; }
WORK=$T/w python3 $L/tools/hdrcmp.py $T/new/rebuild/include/$H X 0 $T/x.tsv --list > $T/list.txt; head -1 $T/list.txt; tail -n +2 $T/list.txt > $T/rows.txt; wc -l < $T/rows.txt
S=$S nice -n 12 python3 $LT/lane_merge/equiv_check.py rebuild/include $T/new/rebuild/include $T/EQUIV.tsv $T/rows.txt > $T/equiv.log 2>&1; echo "equiv rc $?"; tail -2 $T/equiv.log; echo "rows that differ: $(cut -f1 $T/EQUIV.tsv | sort -u | grep -c .)"
