"""candcount.py SYMFILE: number of candidate rows orphan_check.py's text rules give (same namers, tokens), and how many have an entry in the cache"""
import sys,re,os
K='tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'; sys.path.insert(0,os.path.abspath(K)); import namers as NM
src=open(K+'/orphan_check.py').read(); OPC=re.search(r"^OPC = .*$",src,re.M).group(0); f=src[src.index('def tokens(sym)'):src.index('bysrc = {}')]; g={'re':re}; exec(OPC+'\n'+f,g); tokens=g['tokens']
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); by={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in kv: by.setdefault('rebuild/src/compiled/'+kv.get('Source','-'),set()).add(kv['Address'].lower())
nm=NM.Namers(by); S=[l.split('\t')[0].strip() for l in open(sys.argv[1]) if l.strip()]; nm.prime([x for s in S for x in tokens(s)]); allc=set()
C={f[:8] for f in os.listdir(os.environ['S']+'/orphan_cache')}
for s in S:
    t=tokens(s); c=set.intersection(*[set(nm(x)) for x in t]) if t else set(); allc|=c; print(len(c),t,s[:80])
print('catalog',sum(map(len,by.values())),'candidates',len(allc),'cached',len(allc&C),'max cached',max(allc&C))
