# redo.sh : after a text change: grades, trial objects, tests, tables, copies, input folder (source ./e8.sh first)
source ./e8.sh; export PYTHONPATH=$PWD
python3 -B chk.py w/$K @w/$K/rows > w/all2.chk 2>&1; grep CHK w/all2.chk; awk '$1~/^[0-9a-f]+$/&&length($1)==8&&$2!=1&&$2!=2' w/all2.chk | cut -c1-300
awk '$2==2&&$1~/^[0-9a-f]{8}$/{print $1}' w/all2.chk | cat - w/$K/leafonly | sort -u > w/$K/g2   # leafonly: eqdry.py, names equal but .drectve / __fltused / an unused copy differ: LEAFEQ.tsv, not RENAME.tsv
python3 -B sample.py w/$K/rows w/$K w/$K/one | tail -1
python3 -B testchk.py w/$K/rows w/$K/one/obj w/$K/tests.tsv w/$K; cp w/$K/tests.tsv w/$K/one/obj/
cp w/$K/tab/TABLE_ADD.tsv ahead/TABLE_ADD.keep
python3 -B tables.py $K w/$K/rows w/$K w/$K/tab | tail -5 | cut -c1-400; [ -s w/$K/tab/TABLE_ADD.tsv ] || cp ahead/TABLE_ADD.keep w/$K/tab/TABLE_ADD.tsv
python3 -B copyhome.py w/$K w/$K/g2 w/$K/tab w/$K/tests.tsv | tail -4| cut -c1-600
[ "$(git -C $W status --short | grep -vc ' D rebuild/candidates/manual/pending')" -le 1 ] && python3 -B mkinput.py $K w/$K w/$K/one/obj in/$K; cp w/$K/tab/HDR_BLOCKS.tsv /dev/null; python3 -B spec.py $K
