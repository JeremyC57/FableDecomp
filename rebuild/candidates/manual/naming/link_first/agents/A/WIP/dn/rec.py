# descriptive method names against the method lists in the PDB type records
import csv,re,os,collections,subprocess
S=os.environ['S']
R=collections.defaultdict(dict); 
for t in 'rf':
    c=None
    for l in open(f'{S}/tpi_{t}.txt',errors='replace'):
        if l.startswith('== '):
            m=re.match(r'== (.*) size \d*\w* \(',l); c=m.group(1) if m else None; continue
        m=re.match(r'\s+(?:vt\+(\w+) )?(\S+) (.*\(.*\).*) \[user\]',l)
        if c and m: R[c].setdefault(m.group(2),(m.group(1),set()))[1].add(m.group(3))
def split(sym):
    m=re.match(r'\?(\w+)@((?:\w+@)+)@',sym)
    return (m.group(1),'::'.join(reversed(m.group(2).strip('@').split('@')))) if m else None
rows=list(csv.DictReader(open(S+'/prog_now/NAMES.tsv'),delimiter='\t'))
have=collections.defaultdict(set)
for r in rows:
    q=split(r['symbol'])
    if q: have[q[1]].add(q[0])
out=[];n=0;hit=0
for r in rows:
    if r['status']!='agree_descriptive' or not '00401000'<=r['address']<'01220000': continue
    q=split(r['symbol'])
    if not q: continue
    n+=1; c=q[1]
    if c not in R or len(R[c])<2: continue
    if q[0] in R[c]: hit+=1; continue
    out.append((r['address'],r['symbol'],c,q[0],sorted(m for m in R[c] if m not in have[c] and not m.startswith(('~','__','operator')) and m!=c.split('::')[-1])))
print('descriptive methods',n,'name stands in the record',hit,'class has a record, name not in it',len(out))
for o in out: print(o[0],o[1][:120],'| free:',len(o[4]),' '.join(o[4])[:260])
