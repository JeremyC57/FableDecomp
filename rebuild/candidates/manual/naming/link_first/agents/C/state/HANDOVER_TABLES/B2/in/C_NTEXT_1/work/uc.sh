# uc.sh: used and unused copies of HEAD's objects and the kit's against their homes
S=SCRATCH; X=$S/lanes/CB3; source $S/wine/env.sh >/dev/null 2>&1
cd $S/wt_cb3_t; export S K=x W=$S/wt_cb3_t FABLE_ROOT=$S/wt_cb3_t CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t LEAFHOMES=$S/research/gs/leafhomes.tsv PYTHONDONTWRITEBYTECODE=1 L=$S/research/gs
for k in h n; do nice -n 19 python3 $S/research/gs/uc_count.py --all $X/nv/vtp/C_NTEXT_1/$k $X/in/C_NTEXT_1/rows.txt > $X/nx1/uc_$k.out 2> $X/nx1/uc_$k.err; done; echo UCDONE
