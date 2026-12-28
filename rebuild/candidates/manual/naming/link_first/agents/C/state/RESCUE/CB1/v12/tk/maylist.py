"""maylist.py: own functions whose selection changes NODUPLICATES -> ANY (HEAD object v. draft), with the marks of both PDB class records and the callers in Fable.exe"""
import os,re,sys,subprocess
L=os.environ['L']; S=os.environ['S']; src=open(L+'/t/homechg.py').read(); exec('import os,sys,struct\n'+src[src.index('def sel('):src.index('old=')])
sys.path.insert(0,S+'/lanes/CB3/nv/pt'); os.environ.setdefault('LT',S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools'); import pdbtypes
P=[pdbtypes.T(S+'/pdb/debug tlc/%s.pdb'%p) for p in('Ego_r','FableWin')]
old={}
for l in open(S+'/wt_coord/rebuild/oracles/self_symbols.tsv'): q=l.split('\t'); old.setdefault(q[0],q[1])
R=[]
for a in open('all.lst').read().split():
    t=open('src/%s.cpp'%a).read(); m=re.search(r'^// Leaf: *(\S+)',t,re.M); s=m[1]
    o=sel('obj_old/%s.obj'%a,old.get(a) or s); n=sel('obj/%s.obj'%a,s)
    if o!=n and '?$' not in s.split('@@')[0] and s[:4]!='??_G': R.append((a,o,n,s))
C={l.split()[0][2:].lower():l.split(' ',2)[2] for l in subprocess.run(['python3',L+'/t/callers.py']+[r[0] for r in R],capture_output=True,text=True).stdout.splitlines()}
for a,o,n,s in R:
    m=re.match(r'\?\?([01])(\w+)@@.AE@(XZ|ABV0@@Z)',s); mk='-'
    if m:
        c=m[2]; w={('0','XZ'):c+'()',('1','XZ'):'~'+c+'()'}.get((m[1],m[3])); mk=[]
        for p in P:
            r=p.cls(c); f=[x for x in r[1] if x['text'].replace(' ','')==w] if r else []
            mk.append('no record' if not r else 'not listed' if not f else 'made' if f[0]['artificial'] else 'WRITTEN')
        mk='Ego_r %s, FableWin %s'%tuple(mk)
    print('\t'.join((a,str(o),str(n),s[:110],mk,C[a])))
