# fin11.sh: tables, copy report, input folder of C_ONE_16 (after kw16.sh). Ends FINEND
. /tmp/claude-0/s/912842151751/scratchpad/swarm/names1/p11/sh1.sh; K=C_ONE_16; renice -n 19 $$ >/dev/null
mkdir -p w/$K/tab t/so16/ch in/$K/logs; cp t/o16.rows w/$K/rows; awk '$2==2{print $1}' t/o16.chk > t/o16.g2; cp t/o16.g2 w/$K/g2; cp t/o16.test t/so16/tests.tsv
echo "-- left"; python3 -B left.py $K t/so16/obj obj | cut -c1-260
echo "-- copyhome"; python3 -B copyhome.py w/$K t/o16.g2 t/so16/ch t/o16.test 2>&1 | tail -12 | cut -c1-300; cp t/so16/ch/* w/$K/tab/
[ -s k16/MODEL_TESTS_HAND.tsv ] && cat k16/MODEL_TESTS_HAND.tsv >> w/$K/tab/MODEL_TESTS_2.tsv
echo "-- tables"; python3 -B tables.py $K t/o16.rows w/$K w/$K/tab 2>&1 | tail -40 | cut -c1-300
[ -f w/$K/tab/TABLE_ADD.tsv ] || : > w/$K/tab/TABLE_ADD.tsv
echo "-- input"; python3 -B mkinput.py $K w/$K t/so16 in/$K; cp w/$K/tab/{COPY_ROWS,COPY_NOHOME,LINES_GONE,MODEL_ROWS}.tsv in/$K/logs/
cat k16/HAND_EXTRA.tsv >> in/$K/HAND.tsv; cat k16/DESCRIPTIVE_EXTRA.tsv >> in/$K/DESCRIPTIVE.tsv; cp k16/EXPECTED_ADD.tsv k16/HOME_CHANGE.tsv in/$K/; echo "-- spec"; python3 -B spec.py $K | tail -20 | cut -c1-250
cat k16/CATALOG_EXTRA.tsv >> in/$K/CATALOG_EDITS.tsv   # flags: spec.py writes only Module lines
printf "00a92740\t=flags\t/O2 /Oy /W3 /d2inlS100 /d2inlT200\t/O2 /Oy /W3\n" >> in/$K/spec.tsv
echo "-- may"; python3 -B may.py $K $N/t/o16.rows $N/t/so16/src $N/t/ho16/obj $N/t/so16/obj $N/in/$K $N/t/o16.may; cut -c1-260 t/o16.may | grep -v "(template)"
echo FINEND $(date +%T)
