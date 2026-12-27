"""inflight.py : bring the local copies of A's in-flight lists (p7_inflight/ED1.txt, ED2.txt) up to date.
A row goes off a list only if its NEWEST line in COORDINATION_CLAIMS.tsv is C 'claimed' and the note says that A gave it, or that it was taken by A's rule (no edit found). Every removal is logged."""
import re,time,shutil,os
S=os.environ['S']; C=S+'/wt_coord/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'
last={}
for l in open(C):
    p=l.rstrip('\n').split('\t')
    if len(p)<6: continue
    for r in re.findall(r'\b(?:0x)?(00[0-9a-fA-F]{6}|01[0-9a-fA-F]{6})\b',p[2]): last[r.lower()]=p
for n in ('ED1','ED2','ED4','GEN5'):   # GEN5 2026-12-27: one row, 00c08d40, given with the sound lane
    f=f'{S}/p7_inflight/{n}.txt'; bak=f'{S}/research/{n}_inflight_0314.bak'
    if not os.path.exists(bak): shutil.copy(f,bak)
    keep=[];out=[]
    for l in open(f):
        r=l.strip().lower(); p=last.get(r)
        ok=p and p[1]=='C' and p[4]=='claimed' and re.search(r'given by A|taken from ED[124]',p[5])
        (out if ok else keep).append(l)
    open(f,'w').writelines(keep)
    if out: open(S+'/research/INFLIGHT_NOTES.txt','a').write(time.strftime('%FT%TZ ',time.gmtime())+f'{n}: released to C by claim line: '+' '.join(x.strip() for x in out)+'\n')
    print(n,'left',len(keep),'released',len(out),' '.join(x.strip() for x in out)[:300])
