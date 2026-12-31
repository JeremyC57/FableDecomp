"""strongnew.py KIT [ROW..] : NEW strong copies (no pick-any COMDAT) of names that have a home elsewhere, in the kit's trial objects against HEAD's objects of the same rows (main, 2026-12-30).
Reads r/KIT/e/ROW.cpp, r/KIT/cc/new and cc/head (written by copychk.sh) with the functions of foreignsel.py. A copy counts as standing at HEAD when HEAD's object has a strong function of the same home address, whatever its spelling there,
AND that home had this name at HEAD already: a home that takes the name in this kit (its HEAD self line has another one) clashes with the old copy only now (004a3740 / 0049c9b0, 2026-12-30).
Lines: STRONGNEW (stop), ATHEAD (stands at HEAD too), NOHOME (helper without a home; only counted). rc 1: a STRONGNEW line or a missing object."""
import sys,os,io,contextlib,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; os.environ.setdefault('S',S); L=S+'/lanes/CB2/'
K=sys.argv[1]; R=L+'r/%s/'%K; rows=sys.argv[2:] or open(R+'in.txt').read().split()
t=open(L+'tools/foreignsel.py').read(); t=t[:t.index('\nbad=unit=n=0')]          # definitions only: sel, src, leaf, par, home
sys.argv=['x',R+'e',R+"cc/new"]+rows; g={}; exec(compile(t,'foreignsel','exec'),g)
sel,leaf,par,home=g['sel'],g['leaf'],g['par'],g['home']; new=head=nohome=miss=0
SELF={q[0].lower():q[1].strip() for q in (l.split('\t') for l in open(S+'/wt_coord/rebuild/oracles/self_symbols.tsv',encoding='latin-1')) if len(q)>1}
for a in rows:
    o=[R+'cc/%s/%s.obj'%(x,a) for x in('new','head')]
    for x in o:
        if not os.path.exists(x): miss+=1; print('NO OBJECT',a,x)
    if not all(map(os.path.exists,o)): continue
    st=lambda x:{s:k for s,(k,code) in sel(x).items() if code and k!='ANY'}
    n,h=st(o[0]),st(o[1]); hh={y for s in h for y in home.get(s,[])}
    for s,k in sorted(n.items()):
        if s==leaf[a]: continue
        H=sorted(set(home.get(s,[]))-{a})
        if not H: nohome+=1; continue
        if any(par.get(y,y)==par[a] for y in H): continue
        took=[y for y in H if y in rows and SELF.get(y)!=s]
        if took: new+=1; print('STRONGNEW',a,s[:160],k,'home takes the name in this kit:',*took); continue
        if s in h or set(H)&hh: head+=1; print('ATHEAD',a,s[:160],k,'home',*H)
        else: new+=1; print('STRONGNEW',a,s[:160],k,'home',*H)
print('STRONGNEW %s rows %d new %d as at HEAD %d without a home %d missing objects %d: %s'%(K,len(rows),new,head,nohome,miss,'STOP' if new or miss else 'OK')); sys.exit(bool(new or miss))
