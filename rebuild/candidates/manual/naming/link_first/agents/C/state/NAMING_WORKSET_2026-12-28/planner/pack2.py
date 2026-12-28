"""pack2.py: what machine 2 needs for its lanes -> m2/ : LANE3.tsv LANE4.tsv, ord_m2.tar.xz.partNN (each below 400 KB), sha256.txt, unpack.sh. After every run_all.sh."""
from conf import *
import tarfile,shutil,hashlib,lzma
P=ORD+'m2/';shutil.rmtree(P,ignore_errors=True);os.makedirs(P);T=open(ORD+'ORDER.tsv').read().split('\n');H=T[0];O={l.split('\t')[2]:l.split('\t') for l in T[1:] if l}
for n in'1234':
    if n in'34':wr(P+'LANE%s.tsv'%n,'\n'.join([H]+['\t'.join(q) for q in O.values() if q[1]==n])+'\n')
K=[k for k,q in O.items() if q[1] in'34'];S_=set(K);st=list(K)
while st:
    for n in O[st.pop()][13].split(', '):
        if n in O and n not in S_:S_.add(n);st.append(n)                     # kits of the other machine that a check looks through until they have landed
F=set()
for l in open(ORD+'KIT_FILES.tsv').read().split('\n')[1:]:
    if l and l.split('\t')[0] in S_:
        k,f=l.split('\t')[:2]
        for p in('ready_kit/%s/%s'%(k,f),'ready_fixed/%s/%s'%(k,f),'ready/'+f,'ready_merge/'+f,'hdr/'+f[len('rebuild/include/'):]):
            if os.path.isfile(ORD+p):F.add('tmp1/ord/'+p)
for g in('*.py','*.sh','*.md','README','*.tsv'):
    for p in glob.glob(ORD+g):
        b=os.path.basename(p)
        if not re.match(r't_|all\d|(AUTO|APPLY|HOW)\w*\.tsv$|gen|tmpl|hang|balchk',b) or b=='HOW_KIT.tsv':F.add('tmp1/ord/'+b)
for g in N_GLOB:F|={os.path.relpath(p,S) for p in glob.glob(g)}
F|={os.path.relpath(p,S) for p in(CP+'mech.py',W_ALL,THIN) if os.path.isfile(p)}
raw=0
with tarfile.open(P+'x','w:xz',preset=6) as z:
    for f in sorted(F):
        raw+=os.path.getsize(S+f);z.add(S+f,f,filter=lambda i:(setattr(i,'mtime',0),setattr(i,'uname',''),setattr(i,'gname',''),i)[-1])
b=open(P+'x','rb').read();os.remove(P+'x');N=390000;o=[]
for i in range(0,len(b),N):
    n='ord_m2.tar.xz.part%02d'%(i//N);open(P+n,'wb').write(b[i:i+N]);o.append('%s  %s'%(hashlib.sha256(b[i:i+N]).hexdigest(),n))
for n in'34':o.append('%s  LANE%s.tsv'%(hashlib.sha256(open(P+'LANE%s.tsv'%n,'rb').read()).hexdigest(),n))
wr(P+'sha256.txt','\n'.join(o)+'\n')
wr(P+'unpack.sh','''#!/bin/bash
# unpack.sh SCRATCH: puts the order of 28 December into SCRATCH/tmp1/ (SCRATCH = the scratch folder that holds wt_coord) and sets the paths of its scripts. cps/env.sh stays the one of this machine.
set -e; cd "$(dirname "$(readlink -f "$0")")"; sha256sum -c --quiet sha256.txt; D=$(readlink -f "$1"); [ -d "$D/wt_coord" ] || { echo "no wt_coord in $D"; exit 1; }
[ -e "$D/tmp1/ord" ] && { echo "$D/tmp1/ord exists: move it away first"; exit 1; }
mkdir -p "$D/tmp1/ord"; for f in tmp1/cp/mech.py tmp1/cp/ALL_WRONG.tsv tmp1/cp/THIN_HOSTS.tsv; do [ -e "$D/$f" ] && X="$X --exclude=$f"; done
cat ord_m2.tar.xz.part* | tar xJ -C "$D" --no-same-owner $X
grep -rlF "%s" "$D/tmp1/ord" --include=*.py --include=*.sh | xargs -r sed -i "s|%s|$D|g"; echo "done: $D/tmp1/ord"
'''%(S.rstrip('/'),S.rstrip('/')));os.chmod(P+'unpack.sh',0o755)
print('m2/: %d files, %.1f MB, packed %.1f MB in %d parts; kits %d of lanes 3 and 4, %d more looked through'%(len(F),raw/1e6,len(b)/1e6,(len(b)-1)//N+1,len(K),len(S_)-len(K)))
