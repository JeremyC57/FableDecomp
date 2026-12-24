# earlycb.sh KIT...: copies_before.py on an unbuilt kit; HAND lines from in/KIT/names.txt (new own names) and the self_symbols of HEAD; output KIT.early.txt
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; source $L/cb.sh; export S W LT FABLE_EXE; export W=$S/wt_cb4_t
for K in "$@"; do python3 - $K <<'P'
import sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/'; K=sys.argv[1]
S=dict(l.rstrip('\n').split('\t')[:2] for l in open(W+'rebuild/oracles/self_symbols.tsv'))
N=dict(l.rstrip('\n').split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l)
open(L+f'r/{K}.ehand.tsv','w').write('owner\told\tnew\ttarget\n'+''.join(f'{a}\t{S.get(a,"")}\t{n}\t{a}\n' for a,n in N.items() if S.get(a)!=n and '@@' in n))
P
nice -n 10 python3 $S/research/copies_before.py $L/r/$K.ehand.tsv $L/in/$K/rows.txt $L/cbf_e$K names > $L/$K.early.txt 2>&1; rm -rf $L/cbf_e$K; echo "$K NEW $(grep -c '^NEW' $L/$K.early.txt) DIFF-USED:"; grep 'DIFF.*USED' $L/$K.early.txt | cut -c1-200; done; echo EARLYDONE
