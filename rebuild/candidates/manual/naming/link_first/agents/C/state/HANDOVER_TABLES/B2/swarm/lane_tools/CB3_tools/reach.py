# reach.py HEADER...: rows of the catalog whose source, test or included row source reaches a header (by text, 4 levels)
import sys,os,re,subprocess
sys.path.insert(0,os.environ['N']); import census_pairs as CP
sys.path.insert(0,'tools/decomp_pipeline'); import naming_status as NS
g=lambda pat,*d: subprocess.run(['grep','-rlE',pat,*d],capture_output=True,text=True).stdout.split()
names={os.path.basename(h) for h in sys.argv[1:]}
for _ in range(4): names|={os.path.basename(x) for x in g('#include "[^"]*(%s)"'%'|'.join(map(re.escape,names)),'rebuild/include')}
f=set(g('#include "[^"]*\\b(%s)"'%'|'.join(map(re.escape,names)),'rebuild/src/compiled','rebuild/tests'))
ent=CP.catalog('.'); lr=NS.landed_rows()
r={a for a,k in ent.items() if 'rebuild/src/compiled/'+k['Source'] in f or 'rebuild/tests/'+k.get('TestSource','-') in f}
for x in f:
    if x.startswith('rebuild/src/compiled/'): r|={str(y).lower() for y in NS.includers_of(x[len('rebuild/src/compiled/'):],lr)}
print('\n'.join(sorted(r&set(ent))))
