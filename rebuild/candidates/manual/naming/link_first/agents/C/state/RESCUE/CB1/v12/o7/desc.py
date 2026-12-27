# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are only the STLport instances whose spelling changes
import os,subprocess
L=os.environ['L']; K='C_OPENTAB_7'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/o7'],check=True)
own={q[0]:(q[1],q[2]) for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); "
D={'006b6f50':B+"_construct.h, __destroy_aux over CEnvironmentThemePriorityStack, the element of CEnvironment::PriorityStackChannels; its calls are in the vector's functions 0x006B6FF0 and 0x006B7130 and in CEnvironment::~CEnvironment 0x006B7380"}
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a][1],'one-source:caller-binding',D[a]+'; was:'+own[a][0]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_o7.out'],check=True)
