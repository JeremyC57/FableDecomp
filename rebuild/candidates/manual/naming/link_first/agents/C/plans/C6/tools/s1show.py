import json,sys
f=float(sys.argv[1]) if len(sys.argv)>1 else 0
T=C=0
for i,l in enumerate(open(sys.argv[2] if len(sys.argv)>2 else 'tmp/stage1.jsonl')):
    r=json.loads(l); ok=sum(bool(x.get('cure')) for x in r['res']); T+=r['size'];C+=r['size']*ok/max(1,len(r['res']))
    if i<f: continue
    print(r['size'],r['free'],ok,'/',len(r['res']),r['key'][:105].replace('stlport/',''))
    for x in r['res']:
        if x.get('cure'): print('    +',x['a'],[(c[0],c[1][:70],c[2]) for c in x['cure']])
        else: print('    -',x['a'],x.get('err') or '; '.join(w[0][:9]+' '+w[1][-28:]+': '+w[2][:48] for w in x.get('why',[])[:6]))
print(T,round(C))
