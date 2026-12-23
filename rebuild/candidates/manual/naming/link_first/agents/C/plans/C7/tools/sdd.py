"""sdd.py: homes whose standing name is ??_GX (scalar deleting destructor), landed as a hand-written function: thin row = #include of the landed (or edited) row whose object
 emits ??_GX with retail's bytes and callees (ruling of main 2026-12-23 in EXTRA_RULES). Checks: bytes, callee names, the address stands once in Fable.exe's data (vtable slot).
 -> data/sdd.tsv (home, P, verdict, row it includes, note); proven/<home>.cpp"""
import sys,pickle,struct; sys.path[:0]=['.','pylib']
from base import *; import coffu, facts, run
D=run.D; FX=run.FX; R={r['row']:r for r in tsv(ME+'/data/results.tsv')}; B=facts.X_.b
SY=[(r['address'],r['symbol']) for r in selfs.values() if r['symbol']]
def cands(a,P):
    c=re.match(r'\?\?_G(.*)@@[UE]AEPAXI@Z',P)[1]; L=[x for x,s in SY if s.startswith(('??1%s@@'%c,'??0%s@@'%c))]+[h for h,r in D.items() if r['P'].startswith(('??1%s@@'%c,'??0%s@@'%c))]
    L+=[x for x,s in SY if s.startswith('??_7%s@@'%c)]
    return sorted(set(L),key=lambda x:(D.get(x,{}).get('P','') or selfs.get(x,{}).get('symbol','')).startswith('??0'))
def objof(x):
    r=R.get(x)
    if r and r['verdict'].startswith('PROVEN') and os.path.exists(ME+'/proven/%s.cpp'%x):
        o=ME+'/new/%s.obj'%x; p=ME+'/new/'+os.path.basename(ent[x]['Source']); t=open(ME+'/proven/%s.cpp'%x,encoding='latin1').read(); open(p,'w',encoding='latin1').write(t)
        ok,m=coffu.cc(p,o,coffu.flags_of(ent[x]),root=run.bb.OV,toolset=ent[x].get('Compiler','')); return (o if ok else None),'edited'
    o=ME+'/obj/%s.obj'%x
    if not os.path.exists(o):
        ok,m=coffu.cc(path(ent[x]['Source']),o,coffu.flags_of(ent[x]),toolset=ent[x].get('Compiler',''))
        if not ok: return None,'no compile'
    return o,'landed'
if __name__=='__main__':
    out=open(ME+'/data/sdd.tsv','w'); out.write('home\tP\tverdict\tincludes\tnote\n')
    for a,r in sorted(D.items()):
        P=r['P']
        if not P.startswith('??_G') or r['side']!='SELF' or claim(a): continue
        n=B.count(struct.pack('<I',int(a,16))); best=('none','','no row of the class emits it'); 
        for x in cands(a,P):
            if x not in ent: continue
            o,how=objof(x); f=coffu.funcs(o).get(P) if o else None
            if not f: best=best if best[0]!='none' else ('none','',best[2]+'; %s %s: no copy'%(x,how)); continue
            e,tg=coffu.vs_retail(f,int(a,16),facts.X_)
            if e: best=('differs',x,'%s copy differs %s'%(how,e)); continue
            bad=['%s is %s'%('%08x'%t,s[:70]) for s,ts in tg.items() for t in ts if run.FIN.get('%08x'%t,s)!=s]
            if bad: best=('names',x,'; '.join(bad)); continue
            best=('PROVEN',x,'%s row emits it; address stands %d time(s) in the data of Fable.exe%s'%(how,n,'' if how=='landed' else '; the edited row must land first or in the same kit')); break
        out.write('\t'.join((a,P)+best)+'\n'); out.flush(); print(a,P[:50],best)
        if best[0]=='PROVEN':
            H=[l for l in text(a).replace('\r\n','\n').split('\n') if l.startswith('//') and not l.startswith('// Leaf:')]
            open(ME+'/proven/%s.cpp'%a,'w',encoding='latin1').write('\n'.join(H[:1]+['// Leaf: '+P]+H[1:])+'\n#include "../src/compiled/%s"\n'%ent[best[1]]['Source'].replace('\\','/'))
