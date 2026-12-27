# desc.py (run by mkkit.sh): desc3.py writes the class lines; the one new descriptive name is the STLport _M_erase 0x00450828
import os,subprocess
L=os.environ['L']; K='C_OPINIONMASK_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/om'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
D={'00450828':'no PDB lists this STLport 4.6 instance (the PDB builds use another STL); _tree.c; its one outside call, at 0x00451167, is in _Rb_tree<EOpinionDeedType>::clear 0x00451159'}
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_om.out'],check=True)
