# compose4.py : P4B_STL4 = respell_batch's kit ($D/out) + T3_ADD + README + logs; writes $S/p4b/kits/P4B_STL4
import os, shutil
S=os.environ['S']; D=S+'/p4b/stl4'; K=S+'/p4b/kits/P4B_STL4'
if os.path.exists(K): shutil.rmtree(K)
shutil.copytree(D+'/out', K, ignore=shutil.ignore_patterns('_work'))
if os.path.exists(D+'/EXPECTED_MOVES.tsv'): shutil.copy(D+'/EXPECTED_MOVES.tsv', K+'/EXPECTED_MOVES.tsv')
shutil.copy(D+'/T3_ADD.tsv', K+'/T3_ADD.tsv')
os.makedirs(K+'/logs',exist_ok=True)
for f in ('rows4.tsv','STL4.tsv','MAP.tsv','build.log'): shutil.copy(f'{D}/{f}', f'{K}/logs/{f}')
if os.path.exists(D+'/README.md'): shutil.copy(D+'/README.md', K+'/README.md')
print(open(K+'/OWNERS.tsv').read().count('\n')-1,'owners;', open(K+'/FILES.tsv').read().count('\n')-1,'files')
