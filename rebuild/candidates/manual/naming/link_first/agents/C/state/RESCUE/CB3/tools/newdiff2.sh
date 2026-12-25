# newdiff2.sh KIT: second half of newdiff.sh: uc_count.py --all on nd/KIT/n; rows with a differing copy also as HEAD has them; NEWDIFF = in the kit's object and not in HEAD's
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; . $L/nv/env.sh; export LEAFHOMES=/tmp/claude-0/s/912842151751/scratchpad/research/gs/leafhomes.tsv CENSUS_CACHE=/tmp/claude-0/s/912842151751/scratchpad/census/cache S=/tmp/claude-0/s/912842151751/scratchpad; K=$1; O=$L/nd/$K; export W=$S/wt_cb3 PYTHONPATH=$S/research/nn:$S/research/gs; cd $S/research/gs
L=$O python3 uc_count.py --all $O/n $O/rows > $L/$K.nd.txt 2>&1; grep DIFF $L/$K.nd.txt | cut -f1 | cut -d' ' -f1 | sort -u > $O/dr; grep -q Traceback $L/$K.nd.txt && { echo FAILED; exit 1; }; [ -s $O/dr ] || { echo "$K 0 differing copies"; exit; }
( source $L/ht.sh; export S L FABLE_EXE W FABLE_ROOT FABLE_REPO GEN4_WT LT; cd $L/ht; rm -f $O/h/*; for r in $(cat $O/dr); do f=$(ls rebuild/src/compiled/${r:0:2}/${r:2:2}/*_$r.cpp 2>/dev/null); [ -n "$f" ] && echo "$r $f h $O/h/$r.obj"; done > $O/listh; nice -n 8 xargs -a $O/listh -P 3 -L 1 bash $O/one.sh )
L=$O python3 uc_count.py --all $O/h $O/dr > $L/$K.ndh.txt 2>&1
python3 - $L/$K <<'P'
import sys,collections
k=lambda l:(l.split('\t')[0],l.split('\t')[-1]); R=lambda f:[l for l in open(sys.argv[1]+f).read().split('\n') if 'DIFF' in l]
o={k(l) for l in R('.ndh.txt')}; n=R('.nd.txt'); print('differing copies',len(n),'NEW',sum(k(l) not in o for l in n)); [print('NEWDIFF',l[:220]) for l in n if k(l) not in o]
P
