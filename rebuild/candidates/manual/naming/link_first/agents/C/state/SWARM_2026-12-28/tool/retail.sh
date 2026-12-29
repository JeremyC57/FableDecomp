#!/bin/bash
# retail.sh KIT SRC OBJ ROWS [NAMES.tsv ..] : every row's own function against Fable.exe alone: all bytes, every target, exception tables, strings, unwind blocks (B2's copiesonly.py --retail). NAMES: as for exe.py. Exit 1 unless every row is EQUAL.
S=/tmp/claude-0/s/912842151751/scratchpad; N=$1; T=$(mktemp -d $S/tmp1/retail_XXXX); mkdir $T/src
python3 - "$2" "$4" $T "${@:5}" <<'P'
import sys,re,glob,shutil,subprocess
src,rows,T=sys.argv[1:4]; W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/'; R=open(rows).read().split(); N=set()
G=subprocess.run(['git','-C',W,'ls-files','rebuild/src/*.cpp'],capture_output=True,text=True).stdout.split('\n'); H={g[-12:-4]:g for g in G}
for a in R:
    g=glob.glob(src+'/%s.cpp'%a) or glob.glob(src+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); shutil.copy(g[0] if g else W+H[a],T+'/src/%s.cpp'%a)
for f in sys.argv[4:]:
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): N.add((q[1],q[0]))
        elif len(q)>2 and q[0] in('add','replace') and re.fullmatch('(0x)?[0-9a-fA-F]{8}',q[2]): N.add((q[1],q[2].lower().replace('0x','')))
        elif len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[1]): N.add((q[0],q[1]))
open(T+'/SELF.tsv','w').write(''.join(l.rstrip('\n')+'\n' for f in sys.argv[4:] for l in open(f,errors='replace') if (lambda q:len(q)>3 and q[3]=='Unwind@'+q[0])(l.rstrip('\n').split('\t'))))
open(T+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('%s\t-\t%s\t%s\n'%(a,n,x) for a in R for n,x in sorted(N)))
P
python3 ${CO:-$S/swarm/tool/copiesonly.py} "$4" $S/wt_coord $T/src "$3" "$3" - - --tables $S/wt_coord --hand $T/HAND.tsv --self $T/SELF.tsv --retail; rc=$?; rm -rf "${T:?}"; exit $rc
