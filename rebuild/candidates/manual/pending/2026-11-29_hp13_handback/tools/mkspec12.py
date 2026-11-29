#!/usr/bin/env python3
"""mkspec12.py <out.json> <line>...: HP13 tracker spec (trk_sandbox.py `units`). Each line is
addr,newsrc,len,head_obj,new_obj,new_leaf: relpairs_old / relpairs_new from reloc_identity.check on the HEAD / new object against
the retail bytes (FABLE_EXE; never written out), head_symbol = the address's self_symbols.tsv line, new_symbol = new_leaf.
Repo root, lane env, python3 -I -B."""
import sys, os, json, csv
csv.field_size_limit(1 << 30)
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv; sys.argv = ['x']
import reloc_identity as RI
sys.argv = argv
ss = {}
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): ss[r['address'].lower()] = r['symbol']
units = []
for ln in sys.argv[2:]:
    a, src, n, ho, no, nl = ln.split(',')
    retail = RI.retail_bytes(os.environ['FABLE_EXE'], int(a, 16), int(n))
    def pairs(obj, leaf):
        h, w, p = RI.check('/home/user/FableDecomp', os.environ.get('FABLE_OBJDUMP', 'objdump'), obj, leaf, a, retail)
        return sorted(set((q[2], f'{q[3]:08x}' if isinstance(q[3], int) else str(q[3])) for q in p))
    units.append({'addr': a, 'src': os.path.abspath(src), 'relpairs_old': [list(x) for x in pairs(ho, ss.get(a, ''))],
                  'relpairs_new': [list(x) for x in pairs(no, nl)], 'head_symbol': ss.get(a, '-'), 'new_symbol': nl})
json.dump({'units': units}, open(sys.argv[1], 'w'), indent=1)
print(sys.argv[1], len(units))
