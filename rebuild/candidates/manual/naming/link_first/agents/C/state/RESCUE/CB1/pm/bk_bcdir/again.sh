# again.sh: C_BANK_CLASS_1.patch from the folder again, with all the steps for the base kits
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=C_BANK_CLASS_1; cd $W
rm -f $L/k/$K/newhdr.txt; bash $L/t/repatch.sh $K bc > $L/pm/repatch_bc.out 2>&1 </dev/null; tail -1 $L/pm/repatch_bc.out
python3 $L/t/srcrebase.py $K bc 2>&1 | grep -v "SAME TEXT" | cut -c1-120; python3 $L/t/hdrrebase.py $K bc rv pk5 pkl3 pk4 pk7 ev am dt | wc -l; python3 $L/t/basehdr.py $K bc pk7 libpk/PKCBinaryDataWriterStream.h | cut -c1-200
python3 $L/t/testrebase.py $K bc rv pk5 pkl3 pk4 pk7 ev am; python3 $L/v12/bc/testonly.py; echo AGAINEND
