# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are only the 14 STLport tree constructors
import os,subprocess,sys
L=os.environ['L']; K='C_TREEBASE_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/tr'],check=True); sys.path.insert(0,L+'/v12/tr'); import gen
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); _tree.h; its one call, at 0x%s, is in "
D={}
for t,(b,m,k,v) in gen.P.items():
    if b in own: D[b]=B%gen.callat(t,b)+'the tree constructor 0x%s of map<%s,%s>'%(t.upper(),k,v)
    if m and t in own: D[t]=B%gen.callat(m,t)+'map<%s,%s>::map() 0x%s (FableWin.pdb and Ego_d.pdb)'%(k,v,m.upper())
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(x for x in D if x in own): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_tr.out'],check=True)
