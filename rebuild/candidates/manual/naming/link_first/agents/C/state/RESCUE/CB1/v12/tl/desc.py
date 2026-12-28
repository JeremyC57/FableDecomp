# desc.py (run by mkkit.sh): desc3.py writes the class lines; the only descriptive name is 004dbaaf's
import os,subprocess
L=os.environ['L']; K='C_TALKLEAF_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/tl'],check=True)
own=[q for q in (l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%K)) if q[0]=='004dbaaf' and q[3]==q[0]][0]
open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w').write('action\taddress\tsymbol\tbasis\tnote\nadd\t004dbaaf\t'+own[2]+'\tone-source:caller-binding\tno PDB lists this STLport 4.6 instance (the PDB builds use another STL); _tree.h; Fable.exe: one call, at 0x004DD3CB in the constructor of the tree 0x004DD3C4; was:'+own[1]+'\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_tl.out'],check=True)
