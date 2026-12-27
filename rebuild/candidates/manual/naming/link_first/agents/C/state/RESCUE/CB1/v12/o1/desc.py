# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are only the STLport instances whose spelling changes
import os,subprocess
L=os.environ['L']; K='C_OPENTAB_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/o1'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="the PDB builds use another STL, so no PDB lists STLport's templates; "
D={'00440180':B+'STLport 4.6 _uninitialized.h; one call, at 0x004423F3 in vector<CEnginePrimitiveHandle>::_M_fill_insert 0x00442350'}
D['004413c0']=B+'STLport 4.6 _vector.c; calls at 0x004424A4 in vector<CEnginePrimitiveHandle>::_M_fill_insert 0x00442350, 0x005ED929 and 0x005ED99E'
D['00442350']=B+'STLport 4.6 _vector.c; calls at 0x004434E8 and 0x00443FE7, jump at 0x00442950; the landed caller 0x00443F90 has this spelling'
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_op.out'],check=True)
