#!/usr/bin/env python3
"""regroup.py RAW.tsv OUT.tsv : causes.py output -> the N2 DIFF_CAUSES grouping. causes.py's `names` cause splits into vftable (the
differing names are subobject vftables), letters (the differing callee names agree but for the access / const / virtual letters after the
scope) and callees (anything else). Groups: flags -> size mode (compile flags); outofline, inlined -> out-of-line inline body;
callees, standin -> stand-in body; codegen, letters, vftable -> other. Adds a `group` column after `cause`."""
import sys, re
G = {'flags': 'size mode (compile flags)', 'outofline': 'out-of-line inline body', 'inlined': 'out-of-line inline body', 'callees': 'stand-in body',
     'standin': 'stand-in body', 'codegen': 'other', 'letters': 'other', 'vftable': 'other'}
LET = re.compile(r'@@[A-Z][A-E]?(?=[A-Z?_$0-9])')
def split(detail):
    m = re.match(r'kept (.*?) \| home (.*)$', detail)
    return (m.group(1).split(), m.group(2).split()) if m else ([], [])
L = open(sys.argv[1]).read().splitlines(); h = L[0].split('\t'); out = ['\t'.join(h[:2] + ['group'] + h[2:])]
for l in L[1:]:
    q = l.split('\t'); c = q[1]
    if c == 'names':
        k, hm = split(q[-1]); allv = k + hm
        if allv and all(x.startswith('??_7') for x in allv): c = 'vftable'
        elif k and len(k) == len(hm) and sorted(LET.sub('@@?', x) for x in k) == sorted(LET.sub('@@?', x) for x in hm): c = 'letters'
        else: c = 'callees'
    out.append('\t'.join([q[0], c, G[c]] + q[2:]))
open(sys.argv[2], 'w').write('\n'.join(out) + '\n')
