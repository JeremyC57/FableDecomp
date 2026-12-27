#!/bin/bash
# calltgt.sh KIT NEWDIR HEADDIR ROWS.txt [KITNAMES.tsv]: C's calltgt.py with name lists made from the tree wt_gen (made again when its head moves). NEWDIR / HEADDIR: ROW.obj or ROW.new.obj / ROW.head.obj
S=$S; W=$S/wt_gen; G=$S/research/gs_calltgt; mkdir -p $G; h=$(git -C $W rev-parse HEAD)
exec 9>$G/lock; flock 9
if [ "$(cat $G/HEAD 2>/dev/null)" != "$h" ]; then python3 - $W $G <<'P'
import sys,re,os,glob
W,G=sys.argv[1:]; L=open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace').read().split('\n'); n=0
with open(G+'/selfnames.tsv','w') as o:
    for l in L:
        q=l.split('\t'); a=next((x.lower().replace('0x','') for x in q if re.fullmatch('(0x)?[0-9a-fA-F]{8}',x)),None); s=next((x for x in q if x.startswith('?')),None)
        if a and s: o.write(a+'\t'+s+'\n'); n+=1
m=0
with open(G+'/leafhomes.tsv','w') as o:
    for f in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp'):
        a=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if not a: continue
        for i,l in enumerate(open(f,errors='replace')):
            x=re.match(r'// Leaf: *(\?\S+)',l)
            if x: o.write(a[1]+'\t'+x[1]+'\n'); m+=1; break
            if i>60: break
print('self names',n,'leaf lines',m,file=sys.stderr)
P
echo $h > $G/HEAD; fi; flock -u 9
source $S/wine/env.sh >/dev/null 2>&1; K=$5; [ -n "$K" ] || { K=$G/none.tsv; : > $K; }; cd $W; exec python3 $S/lanes/CB2/tools/calltgt.py $1 $2 $3 $K,$G/selfnames.tsv,$G/leafhomes.tsv $4
