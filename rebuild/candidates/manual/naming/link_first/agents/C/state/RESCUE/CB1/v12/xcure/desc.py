# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are only the STLport instances whose spelling changes
import os,subprocess
L=os.environ['L']; K='C_OPENTAB_2'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/xcure'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); "
D={'004dd2d7':B+'_tree.h; its one call, at 0x004EBABF, is in map<EObjectAugmentationType,CObjectAugmentationParticleSet>::map() 0x004EBAB0 (FableWin.pdb and Ego_d.pdb)',
'004dd301':B+'_tree.h; its one call, at 0x004DF8BC, is in map<EObjectAugmentationType,CDefString>::map() 0x004DF8AD (FableWin.pdb and Ego_d.pdb)',
'004dd3c4':B+'_tree.h; its one call, at 0x004DF939, is in map<EOpinionAttitudeType,float>::map() 0x004DF92A (FableWin.pdb and Ego_d.pdb)',
'004eb98f':B+'_tree.h; the call at 0x004ECB3A in ~CObjectAugmentationsDef 0x004ECAFD destroys the member AugmentationParticles (Ego_r.pdb)'}
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_o2.out'],check=True)
