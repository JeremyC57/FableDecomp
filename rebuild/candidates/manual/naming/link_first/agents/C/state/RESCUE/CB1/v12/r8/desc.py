# desc.py (run by mkkit.sh): desc3.py writes the class lines; descriptive are the five STLport instances of the pair, which no PDB lists; GetAllThings is in all three PDBs
import os,subprocess
L=os.environ['L']; K='C_MINIEXIT_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/r8'],check=True)
own={q[0]:q[2] for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if len(q)>3 and q[0]==q[3]}
B="no PDB lists this STLport 4.6 instance (the PDB builds use another STL); "
D={'0065470c':'_pair.h; Fable.exe: two calls, at 0x0064DE90 and 0x0064DFA1 in CDrawMiniMap::UpdateRegionExitNames 0x0064DD9A',
'00654dd4':'_pair.h; the implicit copy constructor; Fable.exe: five calls, at 0x006555C8, 0x006555E2, 0x0065560D, 0x00656DBC and 0x00656F07','00654eb6':'_pair.h; the implicit assignment; Fable.exe: one call, at 0x0065583C in __copy 0x00655828','00655828':'_algobase.h; Fable.exe: two calls, at 0x00655E17 in 0x00655E0B and at 0x0065684D in erase 0x00656837',
'00656837':'_vector.h; Fable.exe: two calls, at 0x0064DDB2 in 0x0064DD9A and at 0x00656D05 in 0x00656CAA'}
with open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w') as f:
    f.write('action\taddress\tsymbol\tbasis\tnote\n')
    for a in sorted(D): f.write('\t'.join(('add',a,own[a],'one-source:caller-binding',B+D[a]))+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_r8.out'],check=True)
# desc3.py cuts class and function at the last "::" of the comment line, here inside std::list
p=L+'/k/%s.spec.tsv'%K; o=[]
for l in open(p):
    q=l.rstrip('\n').split('\t')
    if q[0] in('00617ca0','00618e60'): q[1:3]=['CThingSearchTools','GetAllThings<CThing, std::'+q[2]] if q[1].startswith('CThingSearchTools::') else q[1:3]
    o.append('\t'.join(q))
open(p,'w').write('\n'.join(o)+'\n')
