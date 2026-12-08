"""grpsim.py <grp.json>... : replay RULE.md section 2 (group pass 0x107A8F54, pass 1 regions + pass 2 barrier sites) from the
   sets a grp.py trace dumped, and compare with what c2 did (block +0x38 region numbers, the region register sets, and the
   ordered list of barrier sites)."""
import json, sys
for f in sys.argv[1:]:
    ev = json.load(open(f)); i = 0; call = -1
    while i < len(ev):
        e = ev[i]
        if e[0] != 'grp': i += 1; continue
        call += 1; j = i + 1; reg = None; bars = []
        while j < len(ev) and ev[j][0] not in ('grp', 'split'):
            if ev[j][0] == 'regions': reg = ev[j]
            if ev[j][0] == 'gbar': bars.append((ev[j][1].split(':')[0], ev[j][2]))
            j += 1
        i = j
        if reg is None: print(f, 'call', call, 'ids', e[2], ': per-candidate mode, not replayed'); continue
        cls = set(reg[5]); blocks = sorted(reg[4], key=lambda b: b[0]); B = {b[0]: b for b in blocks}
        region = {}; used = {}; count = 0; chain = []
        for b in blocks:                                   # pass 1, layout order
            o = b[0]
            if not b[7]: continue                          # (+0x50 & ids) empty
            chain.append(o); A = cls - set(b[2])
            if not A: region[o] = 0; continue
            done = False
            for lst in (b[8], b[9]):                       # preds in list order, then succs in list order
                for q in lst:
                    r = region.get(q, 0)
                    if r and (A - used[r]):
                        region[o] = r; used[r] |= set(b[2]); done = True; break
                if done: break
            if not done:
                count += 1; used[count] = set(b[2]); region[o] = count
        ok1 = all(B[o][1] == region[o] for o in chain) and all(b[1] == 0 for b in blocks if b[0] not in region)
        ok1s = count == reg[2] and all(used[count - k] == set(s) for k, s in enumerate(reg[3]))
        sim = []                                           # pass 2, chain last to first
        for o in reversed(chain):
            b = B[o]; r = region[o]
            if r == 0: sim.append(('start+end', o)); continue
            m = sum(1 for p in b[8] if region.get(p, 0) == r)
            if m < len(b[8]):
                if m == 0: sim.append(('start', o))
                else: sim += [('pred_end', p) for p in b[8] if region.get(p, 0) != r]
            m = sum(1 for s in b[9] if region.get(s, 0) == r)
            if m < len(b[9]):
                if m == 0: sim.append(('end', o))
                else: sim += [('succ_start', s) for s in b[9] if region.get(s, 0) != r]
        print(f.split('/')[-1], 'call', call, 'ids', e[2], '| involved blocks', len(chain), 'regions', count,
              '| pass 1 region numbers', 'EQUAL' if ok1 else 'DIFFER', '| region register sets', 'EQUAL' if ok1s else 'DIFFER',
              '| pass 2 barrier sites (%d, in order)' % len(bars), 'EQUAL' if sim == bars else 'DIFFER')
        if sim != bars:
            for k, (x, y) in enumerate(zip(sim, bars)):
                if x != y: print('    first difference at', k, 'sim', x, 'c2', y); break
            print('    lengths', len(sim), len(bars))
