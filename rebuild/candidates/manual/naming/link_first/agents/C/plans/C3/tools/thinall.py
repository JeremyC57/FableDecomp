"""thinall.py: tries every deleting-destructor row of tmp/gdel.tsv (not held) as `??_G` made by its landed constructor row (gdel_text.thin), against tmp/hov. -> tmp/thin.tsv"""
import csv,sys,os,time
sys.dont_write_bytecode=True; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
import final as FI, gdel_text as G
from work import *
rows=[r for r in csv.DictReader(open(T+'/tmp/gdel.tsv'),delimiter='\t',quoting=3)]
P=edits(); fn=T+'/tmp/thin.tsv'; fin={l.split('\t')[0] for l in open(fn)} if os.path.exists(fn) else set(); t0=time.time()
TX={}
def txt(r,c): return G.thin(r['row'],r['class'].split()[0][1:],r['gname'],r['table'].split()[0],len(ov.rb[r['row']]),'PDB '+r['pdb'],r['self'],ent[c]['Source'],c)
def trial(r,c):
    a=r['row']; t=txt(r,c); p=T+'/tmp/fin/thin_'+a+'.cpp'; o1=T+'/tmp/fin/thin_%s.obj'%a; open(p,'w',newline='').write(t)
    if os.path.exists(o1): os.unlink(o1)
    old=FIN.get(a); FIN[a]=r['gname']
    try:
        ok,m=cc(p,o1,flags_of(ent[a]),root=HOV,toolset=ent[a].get('Compiler',''))
        return FI.own(a,o1,[]) if ok else ('compile error',' '.join(l for l in m.splitlines() if 'error' in l)[:200])
    finally: FIN[a]=old
if __name__=='__main__':
    os.makedirs(T+'/tmp/fin',exist_ok=True); left=0
    for r in rows:
        a=r['row']
        if a in fin or a not in P: continue
        if time.time()-t0>34: left+=1; continue
        best=('no constructor row','','')
        for c in ([] if r['ctor_rows']=='-' else r['ctor_rows'].split()[:4]):
            v,n=trial(r,c)
            if best[0]!='PROVEN' and (v=='PROVEN' or best[0]=='no constructor row' or v=='worse'): best=(v,n,c)
            if v=='PROVEN': break
        open(fn,'a').write('\t'.join((a,best[0],best[2],r['entries'],best[1].replace('\t',' ').replace('\n',' ')))+'\n')
    print('left',left)
