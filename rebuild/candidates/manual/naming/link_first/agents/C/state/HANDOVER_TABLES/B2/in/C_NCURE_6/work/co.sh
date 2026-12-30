S=SCRATCH; L=SCRATCH/lanes/CB3; I=SCRATCH/lanes/CB3/in/C_NCURE_6; O=${1:-SCRATCH/lanes/CB3/nv/vtp/C_NCURE_6}
python3 $S/swarm/copiesonly.py $I/rows.txt $S/wt_cb3_t $I/src $O/h $O/n - - --retail > SCRATCH/lanes/CB3/nc6/retail.tsv 2> SCRATCH/lanes/CB3/nc6/retail.err
python3 $S/swarm/copiesonly.py $I/rows.txt $S/wt_cb3_t $I/src $O/h $O/n $I/CATALOG_EDITS.tsv $( [ -f SCRATCH/lanes/CB3/nc6/tests.txt ] && echo SCRATCH/lanes/CB3/nc6/tests.txt || echo - ) --all > SCRATCH/lanes/CB3/nc6/co.tsv 2> SCRATCH/lanes/CB3/nc6/co.err
