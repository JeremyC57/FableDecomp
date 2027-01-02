"""names.py : ADDR(name) -> address in Fable.exe from self_symbols, reloc_bindings, the Leaf lines of landed rows; OWN(row) -> names the row's object defines"""
import os,re,sys,struct; sys.path.insert(0,os.environ['KEEP']+'/used2'); from show import *
H=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); AD={}
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and re.fullmatch('[0-9a-fA-F]{8}',q[1]): AD.setdefault(H(q[0]),q[1].lower())
for l in open(W+'rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1]: AD[H(q[1])]=q[0]
LEAF={}
for a in CAT:   # rows whose name is in no table: the Leaf line
    try: x=open(src(a),errors='replace').read(6000)
    except (OSError,TypeError): continue
    for q in re.findall(r'^// Leaf: ([?@_]\S+)',x,re.M): LEAF.setdefault(H(q),a)
for n,a in LEAF.items(): AD.setdefault(n,a)
ADDR=lambda n:AD.get(H(n)) or (AD.get(H('??_G'+n[4:])) if n.startswith('??_E') else None)
def OWN(a): return {x['name'] for x in coff(obj(a))[1].values() if x['sec']>0}
