#!/usr/bin/env python3
"""thunkdat503.py <pairs.txt> <rec.json>: per (initializer, thunk) line, the data addresses the thunk's retail body names (absolute
operands in the .data range read from the catalog bytes; no bytes printed), each with the tracker status / PDB spelling at that address."""
import sys, json, struct
sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524/tools'); import nf
rec = json.load(open(sys.argv[2])); cat = nf.catalog()
for l in open(sys.argv[1]):
    i, t = l.split()[:2]
    b = bytes.fromhex(cat[t]['bytes']); ds = []
    for o in range(len(b) - 3):
        v = struct.unpack_from('<I', b, o)[0]
        if 0x01250000 <= v < 0x01500000 and '%08x' % v not in ds: ds.append('%08x' % v)
    out = []
    for d in ds:
        r = rec.get(d, {})
        out.append('%s %s pdb=%s sp=%s' % (d, r.get('status', '-'), r.get('pdb_spelling', '')[:110], r.get('n_spellings', '')))
    print('%s\t%s\t%d\t%s\t%s' % (i, t, len(b), rec[t]['self_leaf'][:40], ' ;; '.join(out)))
