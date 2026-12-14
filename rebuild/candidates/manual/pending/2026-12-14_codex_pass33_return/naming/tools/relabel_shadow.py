# relabel_shadow.py <shadow root> <RELABEL.tsv> : apply addr/module/name to the shadow's catalog names (auto-re-candidates.tsv col 2) and ps1 Module (real copies replace the symlinks)
import sys,os,re
sh,rl=sys.argv[1:]; L=[l.split('\t') for l in open(rl).read().splitlines() if l.strip()]
if not L: sys.exit(0)
d={a:(m,n) for a,m,n in L}
p=sh+'/rebuild/oracles/auto-re-candidates.tsv'; t=open(p,encoding='utf-8',newline='').read().split('\n')
for i,l in enumerate(t):
    a=l[:8]
    if a in d: q=l.split('\t'); q[1]=d[a][0]+'::'+d[a][1]; t[i]='\t'.join(q)
os.unlink(p); open(p,'w',encoding='utf-8',newline='').write('\n'.join(t))
p=sh+'/rebuild/build_candidates.ps1'; bc=open(p,encoding='utf-8',newline='').read()
for a,(m,n) in d.items(): bc=re.sub(r"(Address = '%s'\r?\n\s*Module = ')[^']*(')"%a,lambda x:x.group(1)+m+x.group(2),bc)
os.unlink(p); open(p,'w',encoding='utf-8',newline='').write(bc)
