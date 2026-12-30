# two.sh ROW OBJ [names]: copies and tables of one object (HEAD's names plus ff/names.tsv)
source SCRATCH/lanes/CD2/ht.sh; X=$S/lanes/CD2; bash $X/x5/uc.sh $1 $2 | grep -v ^EQUAL | cut -c1-330; cp $2 $X/x5/two/_$1.obj; VTG_EXTRA=$X/x24/names.tsv python3 -B $LT/coordinator/vtgate2.py $X/x5/two/_$1.obj | grep "slots\|BAD" | cut -c1-220; rm $X/x5/two/_$1.obj
