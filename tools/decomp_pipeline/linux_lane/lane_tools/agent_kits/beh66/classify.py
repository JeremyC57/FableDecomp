# classify.py: the PRIORITY beh8 NAME_FIXES_QUEUE lines -> landed form, leaf, bindings at the address. Writes $A/CLASSIFY.tsv
import os,glob,re
W=os.environ['W'];A=os.environ['A']
Q=W+'/rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv'
B={}
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: B.setdefault(q[1].lower(),[]).append((q[0],q[2]))
out=['addr\tform\tincl_engine\tleaf\tnew\tbindings(sym@witness)']
for l in open(Q,errors='replace'):
    if not l.startswith('PRIORITY beh8'): continue
    q=l.rstrip('\n').split('\t'); a=q[1][2:].lower(); new=q[2]
    fs=glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')
    if not fs: out.append(f'{a}\tNOFILE\t\t\t{new}\t'); continue
    t=open(fs[0],errors='replace').read()
    leaf=(re.search(r'// Leaf: (\S+)',t) or [None,'?'])[1]
    code=[x for x in t.split('\n') if not x.startswith('//')]
    if any(x.startswith('#include "../src/') for x in code): form='thin'
    elif re.search(r'^class \w+\s*[:{]|^struct \w+\s*[:{]',t,re.M): form='local'
    else: form='header'
    inc=','.join(sorted(set(re.findall(r'#include "engine/(\w+)\.h"',t))))[:120]
    bs=';'.join(f'{s[:70]}@{w}' for s,w in B.get(a,[]))[:400]
    out.append(f'{a}\t{form}\t{inc}\t{leaf}\t{new}\t{bs}')
open(A+'/CLASSIFY.tsv','w').write('\n'.join(out)+'\n')
