# desc.py (run by mkkit.sh): desc3.py writes the class lines; no name of the kit is descriptive
import os,subprocess
L=os.environ['L']; K='C_TALKLEAF_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/tl'],check=True)
open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w').write('action\taddress\tsymbol\tbasis\tnote\n')
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_tl.out'],check=True)
