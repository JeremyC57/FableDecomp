# selreadme.py KIT_DIR: every home whose selection the gate (step 7d) says changed must be named in the README's paragraph(s) on "strong to pick-any" / HOME_CHANGE
import re,sys,glob,os
K=sys.argv[1]; L=K+'/logs/land_check.log'
if not os.path.exists(L): sys.exit(0)
c=re.findall(r'^SELECTION_CHANGE ([0-9a-f]{8}) (\S+) -> (\S+)',open(L,errors='replace').read(),re.M)
r='\n'.join(p for p in open(K+'/README.md',errors='replace').read().split('\n') if 'pick-any' in p).lower()
m=[a for a,_,_ in c if a not in r]
print('selection: %d changed, %d not named in README%s'%(len(c),len(m),'' if not m else ' STOP '+' '.join(m)))
