# redo.sh: mkkit and the steps after it (base kits not landed yet), then the pretrial
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=C_BANK_CLASS_1; cd $W
bash $L/t/mkkit.sh $K $L/v12/bc > $L/pm/mkkit_bc.out 2>&1 </dev/null; grep "rows.*self lines\|parent has\|give a DES\|missing\|keep an\|FLAGS" $L/pm/mkkit_bc.out | cut -c1-200
rm -f $L/k/$K/newhdr.txt; python3 $L/t/srcrebase.py $K bc 2>&1 | grep -v "SAME TEXT" | cut -c1-120; python3 $L/t/hdrrebase.py $K bc rv pk5 pkl3 pk4 pk7 ev am dt | cut -c1-70; python3 $L/t/basehdr.py $K bc pk7 libpk/PKCBinaryDataWriterStream.h | cut -c1-200
python3 $L/t/testrebase.py $K bc rv pk5 pkl3 pk4 pk7 ev am
python3 $L/v12/bc/testonly.py
(cat $L/v12/bc/all.lst; grep -v row $L/k/$K/model.tsv) | sort -u > $L/pm/pt_$K.lst; wc -l < $L/pm/pt_$K.lst; W=$S/wt_cb4 python3 $L/t/leafunw.py $K write | cut -c1-120; echo REDOEND
