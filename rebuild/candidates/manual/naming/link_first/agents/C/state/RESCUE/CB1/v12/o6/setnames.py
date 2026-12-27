"""setnames.py: writes the `// Name:` line of every draft from rawname.py's result (which PDB files hold the symbol)"""
import re,os
L=os.environ['L']; J={'Ego_r':'Ego_r.pdb','FableWin':'FableWin.pdb','Ego_d':'Ego_d.pdb'}
for l in open(L+'/pm/rawname_o6.out'):
    m=re.match(r'(?:ok |DIFF) ([0-9a-f]{8}) raw: ([^|]*)\|',l)
    if not m: continue
    a=m[1]; h=[J[x.replace('(cut)','')] for x in m[2].split() if x!='-']; p='src/%s.cpp'%a; t=open(p).read()
    n='// Name: '+((', '.join(h[:-1])+' and '+h[-1] if len(h)>1 else h[0]) if h else 'no PDB lists it, because the PDB builds use another STL; STLport 4.6 source')
    t=re.sub(r'(?m)^// Names?: Ego_r\.pdb and FableWin\.pdb; both list',n+'; Ego_r.pdb and FableWin.pdb list',t)
    t=re.sub(r'(?m)^// Names?: Ego_r\.pdb and FableWin\.pdb\.',n+'.',t)
    if h: t=re.sub(r'(?m)^// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb\.$',n+'.',t)
    if not re.search(r'(?m)^// Name: ',t):
        q=t.split('\n'); i=max(i for i,x in enumerate(q[:12]) if x.startswith('// Retail:'))
        q.insert(i+1,n+'.'); t='\n'.join(q)
    open(p,'w').write(t)
