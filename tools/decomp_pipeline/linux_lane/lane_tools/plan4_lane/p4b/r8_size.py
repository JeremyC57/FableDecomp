import json,os,sys,collections
S=os.environ['S']; sys.path.insert(0,S+'/plan3'); import nwlib
d=nwlib.load()
g=json.load(open(S+'/p4b/r7/pilot_groups.json'))
stl1=set(open(S+'/p4b/r7/stl1_29.txt').read().split())
stl3=set(l.split('\t')[0] for l in open(S+'/p4b/stl3/STL3.tsv') if not l.startswith('address'))
stl3|=set('0082f150 0082f7b0 004c4890 00a2c4e0 004c6960 00616f90 00ad54b0 006c8350 005289c0 00579d18 00579d55 00781670 0042c058 00813580 00a61360 0047c500 00593d76 00813530 006f2760 006f27b0 008843f0 004754c6 007ae1d0 009ab2f0 009d40b0 008ae380 00b2f130'.split())
rv={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p4b/r7/R7_VARIANTS.tsv') if not l.startswith('address')}
out=collections.defaultdict(list)
for k,v in g.items():
  for a in v:
    if a in stl1 or a in stl3: continue
    e=d.get(a,{}); st=e.get('status','?')
    out[k].append((a,st,rv.get(a,['','?'])[1]))
for k in sorted(out):
  c=collections.Counter(x[1] for x in out[k]); vc=collections.Counter(x[2] for x in out[k])
  print(k,len(out[k]),dict(c),dict(vc),' '.join(x[0] for x in out[k]))
