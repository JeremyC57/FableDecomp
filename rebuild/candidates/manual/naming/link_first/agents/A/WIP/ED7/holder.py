"""holder.py [--table] ROW... : who holds each row: C (also every former B row, main 2026-12-23), A:<editor> from the in-flight lists, or free. The newest claim line that names the row on origin/FullDecomp, -B, -C decides ('released' = nobody).
as a module: H=holders() -> function row -> text. Address ranges in the item column (0x00980000-0x00BFFFFF style) are read too."""
import subprocess,sys,os,glob,re
def holders():
    os.chdir(os.environ['W']); L=[]; seen=set(); st={}; rng=[]
    for b in ('FullDecomp','FullDecomp-B','FullDecomp-C'):
        t=subprocess.run(['git','show','origin/%s:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'%b],capture_output=True,text=True,errors='replace').stdout
        for n,l in enumerate(t.splitlines()):
            q=l.split('\t')
            if len(q)>4 and l not in seen and re.match(r'\d{4}-',q[0]): seen.add(l); L.append((q[0],n,q[1],q[2],q[4]))
    L.sort(key=lambda x:(x[0],x[1]))
    for d,n,ac,item,s in L:
        for a in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b',item): st[a.lower()]=(ac,s)
    infl={}
    for p in glob.glob(os.environ['S']+'/p7_inflight/*.txt'):
        for a in open(p).read().split(): infl.setdefault(a.lower(),set()).add(os.path.basename(p)[:-4])
    def h(a):
        ac,s=st.get(a,('',''))
        if ac in ('B','C') and not s.startswith('released') and not s.startswith('done') and not s.startswith('landed'): return 'C'
        w=infl.get(a,set()); return 'A:'+'+'.join(sorted(w)) if w else 'free'
    h.states=sorted({x[4].split()[0] for x in L if x[4]}); return h
if __name__=='__main__':
    H=holders(); print(H.states)
    for a in sys.argv[1:]: print(a,H(a))
