# desc.py (run by mkkit.sh): desc3.py writes the class lines; no descriptive name
import os,subprocess
L=os.environ['L']; K='C_LEAFTYPE_1'; subprocess.run(['python3',L+'/v12/pk/desc3.py',K,L+'/v12/lt'],check=True)
subprocess.run(['python3',L+'/t/labelev.py',K,L+'/pm/rawname_lt.out'],check=True)
