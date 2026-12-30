# steps.sh : after a text change (n6.py): leaf, own headers, grades, trial objects, tests, tables, copies. Each step under the shared census lock (lk1.sh). End word STEPSDONE in w/steps.log
source ./e4.sh; export PYTHONPATH=$PWD; L="bash lk1.sh"; T=w/$K
{ python3 -B n6.py && python3 -B leaf.py $T @$T/rows; bash go.sh 00be9140 | tail -2
$L python3 -B chk.py $T @$T/rows > w/all2.chk 2>&1; grep CHK w/all2.chk; awk '$1~/^[0-9a-f]+$/&&length($1)==8&&$2!=1&&$2!=2' w/all2.chk | cut -c1-300
awk '$2==2&&$1~/^[0-9a-f]{8}$/{print $1}' w/all2.chk | cat - w/leafonly.keep | sort -u > $T/g2; wc -l < $T/g2
rm -f $T/one/obj/*.obj; rm -rf w/$K/ovinc; cp -r $T/rebuild/include w/$K/ovinc; cp $W/rebuild/include/engine/CodaEnvironment.h w/$K/ovinc/engine/; export OVINC=$PWD/w/$K/ovinc
$L python3 -B sample.py $T/rows $T $T/one | tail -3
python3 -B fixtests.py; $L python3 -B testchk.py $T/rows $T/one/obj $T/tests.tsv $T; cp $T/tests.tsv $T/one/obj/
$L python3 -B tables.py $K $T/rows $T $T/tab | tail -12 | cut -c1-400
cp w/TABLE_ADD.keep $T/tab/TABLE_ADD.tsv
$L python3 -B copyhome.py $T $T/g2 $T/tab $T/tests.tsv | tail -12 | cut -c1-600
$L python3 -B mkinput.py $K $T $T/one/obj in/$K; $L python3 -B spec.py $K; printf "00c19610\tCompilerFlags\t-\t/O2 /Oy /W3 /EHsc\n" >> in/$K/CATALOG_EDITS.tsv; python3 -B anon.py $K; python3 -B align.py $K; $L bash ahead/fable.sh
echo STEPSDONE; } > w/steps.log 2>&1
