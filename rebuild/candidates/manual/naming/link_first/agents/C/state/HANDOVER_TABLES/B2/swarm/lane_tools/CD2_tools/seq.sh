# 1B with 44 rows, then C_SALOUTKS_1
L=SCRATCH/lanes/CD2; cd $L
nice -n 5 bash sb/go44.sh > sb/go44.log 2>&1; grep -v "^cp:\|respell_batch\|^GAINED" sb/go44.log | tail -110 | cut -c1-260
