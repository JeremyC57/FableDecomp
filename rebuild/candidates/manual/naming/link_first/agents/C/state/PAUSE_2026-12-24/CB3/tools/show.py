import sys,os
sys.path.insert(0,os.environ['N']); os.chdir(os.environ['W'])
import census_pairs as CP
e=CP.catalog('.')
for a in sys.argv[1:]:
    t=open('rebuild/src/compiled/'+e[a]['Source'],errors='replace').read(); print('=====',a,e[a]['Source'],'|',e[a].get('CompilerFlags'),'|',len(t)); print('\n'.join(x[:170] for x in t.splitlines()[:int(os.environ.get('H','45'))]))
