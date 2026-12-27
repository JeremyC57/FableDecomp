# desc.py (run by mkkit.sh in place of desc3.py): every name of this kit stands in the PDBs, so nothing is descriptive; eight lines of the list fall away, five rows get their namespace in the catalog
import os,glob
L=os.environ['L']; K='C_SHOTTAB_1'; H=glob.glob(L+'/v12/kt/head_*')[0]; G=os.environ['S']+'/wt_coord/ghidra_out/'; D=L+'/v12/sh/'
P={k:{l.rstrip('\n').split('\t')[1] for l in open(G+f,encoding='latin-1') if '\t' in l} for k,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv'))}
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
rows=set(open(D+'all.lst').read().split()); o=['action\taddress\tsymbol\tbasis\tnote']
for l in open(H+'/rebuild/oracles/descriptive_names.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); a=q[0].replace('0x','').lower()
    if a not in rows: continue
    old,n=own[a]; w=[k for k in P if n in P[k]]; assert w and old==q[1],(a,old,n,q[1])
    o.append('\t'.join(('delete',a,old,'the row has its PDB name now: %s (%s)'%(n,', '.join(w)),'was:'+old)))
open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w').write('\n'.join(o)+'\n')
B='Ego_r.pdb and FableWin.pdb: the class stands in the namespace NThingShot; the compiled name of the row is '
S=[('007bbc47','Projectile','UpdateMovement'),('007bed10','Base','IsToDie'),('007bf3d0','Base','HasPassedTarget'),('007c2480','Base','UpdateEffects'),('007c25a0','Base','InitAttachedEffects')]
open(L+'/k/%s.spec.tsv'%K,'w').write(''.join('%s\tNThingShot::CTCShotDefinition%s\t%s\t%s\n'%(a,c,f,B+own[a][1]) for a,c,f in S)); print(K,'delete lines',len(o)-1,'class lines',len(S))
