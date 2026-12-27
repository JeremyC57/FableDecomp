# nn.sh KIT.. : NONAME lines (a used copy that calls a name without a home) of the trial objects r/KIT/cc/new, ahead of the build; names the kit gives and lines of HEAD's object left out
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export FABLE_EXE W=$S/wt_cb2_g; cd $S/wt_cb2_g
for K in "$@"; do R=$L/r/$K
 for d in new head; do PYTHONPATH=$S/research/nn nice -n 19 python3 $S/research/nn/usedcopies.py $R/cc/$d $R/in.txt 2>/dev/null | awk -F"\t" '$2=="NONAME"' > $R/cc/nn_$d.txt; done
 python3 - $K <<'P'
import sys,os
K=sys.argv[1]; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%K
rd=lambda f:[l.rstrip('\n') for l in open(R+'cc/'+f)]
kn={q[2] for q in (l.rstrip('\n').split('\t') for l in open(R+'HAND0.tsv')) if len(q)>2} if os.path.exists(R+'HAND0.tsv') else set()
old=set(rd('nn_head.txt')); n=[l for l in rd('nn_new.txt') if l not in old and not any(x in l for x in kn)]
for l in n: print('NN',l[:300])
print('NNLINES',K,'new',len(n),'at HEAD',len(old))
P
done
