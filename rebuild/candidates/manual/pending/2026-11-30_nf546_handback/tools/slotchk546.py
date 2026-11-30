#!/usr/bin/env python3
"""slotchk546.py <PAIRS.tsv>: every vftable slot pair (witness501s derive) whose symbol is not the target's self: compare the slot
symbol's member / class with the RTTI-port label at the target (ghidra_out/labels_rtti_port.tsv + _dtors) and with the target's self.
WRONG = the member or class differs from the RTTI label (a slot the emitted vftable names wrongly); STANDIN = same member and class as the
RTTI label, the target's self being a stand-in spelling (R527-1 debt)."""
import csv, sys, re, collections
lab = {}
for f in ('/home/user/FableDecomp/ghidra_out/labels_rtti_port.tsv', '/home/user/FableDecomp/ghidra_out/labels_rtti_port_dtors.tsv'):
    for l in open(f, errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 2 and re.fullmatch(r'[0-9a-fA-F]{8}', p[0]): lab.setdefault(p[0].lower(), p[1])
def mc(s):
    m = re.match(r'\?\?_[EG](\w+)@@', s)
    if m: return ('~dtor', m.group(1))
    m = re.match(r'\?(\w+)@(\w+)@@', s)
    return (m.group(1), m.group(2)) if m else (s, '')
c = collections.Counter()
for p in csv.DictReader(open(sys.argv[1]), delimiter='\t'):
    if not p.get('vftable_slot') or p['self_check'] == 'self': continue
    t = p['target']; L = lab.get(t, '')
    a, b = mc(p['symbol']), mc(L) if L else None
    v = 'NOLABEL' if not L else ('STANDIN' if a == b else 'WRONG')
    c[(p['witness'], v)] += 1
    if v != 'STANDIN': print(v, p['witness'], p['vftable_slot'], p['symbol'], t, L, p['target_self'], sep='\t')
for k, n in sorted(c.items()): print('#', k, n)
