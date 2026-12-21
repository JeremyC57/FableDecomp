#!/usr/bin/env python3
"""gate_drops.py GATE.log SELF_SYMBOLS.tsv : kit rows a failed land_check names. First the rows at line starts inside the failing step
(between its "[step X]" header and "[step stop]"), else any kit row on a FAIL / MISSING / DIFFER / CLASH / ORPHAN / LNK line. Prints
"<addr>\t<step>\t<line>" per row; nothing when no kit row is named (the stop is not row-attributable)."""
import sys, re
L = open(sys.argv[1], errors='replace').read().split('\n')
rows = {l.split('\t')[0].strip().lower() for l in open(sys.argv[2]) if l.strip() and not l.startswith('address')}
if not any('CHAIN_STOP' in l or '[step stop]' in l for l in L): sys.exit(0)
stop = max(i for i, l in enumerate(L) if '[step stop]' in l or 'CHAIN_STOP' in l)
hdr = max((i for i in range(stop) if re.match(r'\[step (?!stop)', L[i])), default=0)
step = L[hdr][:20]; out = {}
for l in L[hdr:stop]:   # step 8: a side address that gains a spelling -> the kit rows whose callee HAND pair (relpair.out) names it
    g = re.match(r'addresses that gain a spelling outside EXPECTED_MOVES: \d+ (.*)', l)
    if g:
        import os, glob as _g
        side = set(g.group(1).split())
        for rp in _g.glob(os.path.dirname(os.path.abspath(sys.argv[2])).replace('/auto1/kits/', '/auto1/kits_in/') + '/relpair.out'):
            for q in open(rp):
                q = q.rstrip('\n').split('\t')
                if len(q) > 3 and q[3] in side and q[0] in rows: out.setdefault(q[0], ('8', 'callee pair gives %s a second spelling' % q[3]))
        continue
    if l.startswith('MOVE\t') and not re.search(r'MISSING|WRONG|UNEXPECTED', l): continue
    if re.search(r'no-home pick-any copies gained \d+:.* stopping 0 \(', l): continue   # AUTO1 run 2: a step-5 line with 'stopping 0' is a row that did not stop (the 20:26 P1 gate dropped all 23 rows on it)
    m = re.match(r'\s*(?:0x)?([0-9a-fA-F]{8})\b', l)
    if m and m.group(1).lower() in rows: out.setdefault(m.group(1).lower(), (step, l[:160]))
if not out:   # AUTO1 run 2: a kit row named on the CHAIN_STOP line itself (step 6: "vtgate2 owner 00c15100 differs from its HEAD verdict")
    for l in L[stop:stop + 2]:
        for a in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', l):
            if a.lower() in rows: out.setdefault(a.lower(), (step, l[:160]))
if not out:   # a kit row named anywhere inside the failing step (e.g. step 3c "... gained 005cbdbd")
    for l in L[hdr:stop]:
        for a in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', l):
            if a.lower() in rows: out.setdefault(a.lower(), (step, l[:160]))
if not out:
    for l in L:
        if re.search(r'FAIL|MISSING|DIFFER|CLASH|ORPHAN|LNK2', l):
            for a in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', l):
                if a.lower() in rows: out.setdefault(a.lower(), ('any', l[:160]))
if not out:   # step 4 regrade: rows the strict header policy or the regrade itself refused (the gate dir's vland_strict.log)
    import os
    v = os.path.join(os.path.splitext(sys.argv[1])[0], 'vland_strict.log') if len(sys.argv) < 4 else sys.argv[3]
    for v in (v, v.replace('vland_strict.log', 'vland_hdr_as_head.log')):   # AUTO1 run 2: HDR_AS_HEAD rows are regraded into a second log (P4: 005bb5ae LINK_FAIL was only there)
      if os.path.exists(v):
        for l in open(v, errors='replace'):
              q = l.split()
              if len(q) > 2 and q[0].lower() in rows and q[1] != 'WARN' and not (q[1] in ('MATCH', 'RELOCATION_MATCH', 'LIBRARY_MATCH') and q[2] == 'PASS'): out.setdefault(q[0].lower(), ('4', l[:160].rstrip()))   # the gate counts `<addr> MATCH|RELOCATION_MATCH PASS` lines only: a LINK_FAIL after RELOCATION_MATCH is a refusal too
for a, (s, l) in sorted(out.items()): print('%s\t%s\t%s' % (a, s, l))
