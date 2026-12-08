# newpay.py <run>: new_payload.json from head/payload.json with rows/<a>.cpp as source and its // Leaf: as leaf (tests/<a>_test.cpp if present)
import sys,json,re,os
R=sys.argv[1]; p=json.load(open(f'{R}/head/payload.json'))
ONLY=os.environ.get('ONLY','').split()
if ONLY: p['result']['authored']=[e for e in p['result']['authored'] if e['address'].lower().replace('0x','') in ONLY]
for e in p['result']['authored']:
    a=e['address'].lower().replace('0x','')
    src=open(f'{R}/rows/{a}.cpp').read(); e['source_cpp']=src
    m=re.search(r'^// Leaf: (\S+)',src,re.M)
    if m: e['leaf']=m.group(1)   # BEH55: a re-landed row without a Leaf line keeps its HEAD leaf
    if os.path.exists(f'{R}/tests/{a}_test.cpp'): e['test_cpp']=open(f'{R}/tests/{a}_test.cpp').read()
json.dump(p,open(f'{R}/new_payload.json','w'),indent=1)
print(len(p['result']['authored']),'entries')
# BEH20: a run's own test that prints <addr>_TEST PASS sets the pass pattern; relabel.tsv (address class name) sets the name
rl={}
if os.path.exists(f'{R}/relabel.tsv'):
    for l in open(f'{R}/relabel.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>2: rl[q[0]]=(q[1],q[2])
for e in p['result']['authored']:
    a=e['address'].lower().replace('0x','')
    # BEH21: a re-landed row keeps its registered PassPattern (rsPA's 0x005297A0 hold); the run test must print it
    if not e.get('pass_pattern'): e['pass_pattern']=f'{a}_TEST PASS'
    assert e['pass_pattern'] in e['test_cpp'] or '"_TEST PASS' in e['test_cpp'] or '%s_TEST PASS' in e['test_cpp'] or (e['pass_pattern'].rsplit(' ',1)[0]+' %s') in e['test_cpp'], (a, e['pass_pattern'])   # BEH48: printf("<a>_TEST %s") form
    if a in rl: e['module'],e['name']=rl[a]
json.dump(p,open(f'{R}/new_payload.json','w'),indent=1)
# BEH27: <run>/noflags.txt lists rows whose HEAD extra flags (e.g. /Gr) the run's source drops
if os.path.exists(f'{R}/noflags.txt'):
    nf=set(open(f'{R}/noflags.txt').read().split())
    for e in p['result']['authored']:
        if e['address'].lower().replace('0x','') in nf: e.pop('flags',None)
    json.dump(p,open(f'{R}/new_payload.json','w'),indent=1)
