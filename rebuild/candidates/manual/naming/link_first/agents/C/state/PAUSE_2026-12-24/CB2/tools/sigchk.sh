#!/bin/bash
# sigchk.sh NAME... : A's pdb_sig_check.py on the new names of a kit: KITS/K (HAND + SELF_SYMBOLS) when built, else $L/<prefix>_pairs.tsv + <prefix>_ren.txt; runs in /home/user/FableDecomp (needs ghidra_out/, read only)
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2; KITS=/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits; cd /home/user/FableDecomp
for K in "$@"; do T=$(mktemp -p $L)
python3 - $K $T <<'P'
import sys,os,glob
K,T=sys.argv[1:]; L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2'; X='/tmp/claude-0/s/912842151751/scratchpad/codex_review/kits/'+K; out=[]
if os.path.isdir(X):
    h=[l.rstrip('\n').split('\t') for l in open(X+'/logs/HAND.tsv')]; i,j=h[0].index('new'),h[0].index('target'); out+=[(r[i],r[j]) for r in h[1:] if len(r)>j]
    for l in open(X+'/SELF_SYMBOLS.tsv'):
        r=l.rstrip('\n').split('\t')
        if len(r)>1 and r[1].startswith('?'): out.append((r[1],r[0]))
else:
    for l in open(L+'/%s_ren.txt'%K):
        if '=' in l: a,n=l.strip().split('=',1); out.append((n,a))
    for l in open(L+'/%s_pairs.tsv'%K).read().split('\n')[1:]:
        r=l.split('\t')
        if len(r)>3: out.append((r[2],r[3]))
open(T,'w').write('new\ttarget\n'+''.join('%s\t%s\n'%x for x in sorted(set(out)))); print('==',K,len(set(out)),'names')
P
env -u GIT_DIR -u GIT_WORK_TREE -u GIT_INDEX_FILE python3 $L/tools/pdb_sig_check.py $T; rm -f $T; done
