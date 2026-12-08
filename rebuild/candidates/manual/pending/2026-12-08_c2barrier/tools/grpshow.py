"""grpshow.py <grp.json> [call#] : print each GROUP split-barrier call (0x107A8F54): candidate ids, regions (block ranges, the
   register numbers still free in each: 1 eax 2 ecx 3 edx 4 ebx 6 ebp 7 esi 8 edi), and the barrier sites."""
import json, sys
ev = json.load(open(sys.argv[1])); which = int(sys.argv[2]) if len(sys.argv) > 2 else None
RN = {1: 'eax', 2: 'ecx', 3: 'edx', 4: 'ebx', 6: 'ebp', 7: 'esi', 8: 'edi'}
def fmt(bs):
    out = []; s = p = None
    for b in sorted(bs):
        if s is None: s = p = b
        elif b == p + 1: p = b
        else: out.append((s, p)); s = p = b
    if s is not None: out.append((s, p))
    return ' '.join(f"{a}" if a == b else f"{a}-{b}" for a, b in out)
n = -1; i = 0
while i < len(ev):
    e = ev[i]
    if e[0] == 'chosen': last = e
    if e[0] == 'walker': print(f"per-candidate walker 0x107A9634: cand #{e[1]} regs {[RN.get(x,x) for x in e[3]]} blocks {e[4]}..{e[5]}")
    if e[0] == 'wbar': print(f"    barrier {e[1]} cand #{e[2]} block {e[3]}")
    if e[0] == 'grp':
        n += 1; ids = e[2]; regs = e[3]
        print(f"== group call {n}: ids {ids} class regs {[RN.get(x,x) for x in regs]} blocks-in-function {e[4]}  (after chosen #{last[1]} -> {RN.get(last[2])})" if 'last' in dir() else f"== group call {n}: ids {ids}")
        j = i + 1; bars = []; inb = []; reg = None
        while j < len(ev) and ev[j][0] not in ('grp', 'split'):
            if ev[j][0] == 'regions': reg = ev[j]
            if ev[j][0] == 'gbar': bars.append(ev[j])
            if ev[j][0] == 'inblk_bar': inb.append(ev[j])
            j += 1
        if reg is None: print("   per-candidate mode (fewer than 3 ids or fewer than 100 blocks)")
        if reg and (which is None or which == n):
            cnt = reg[2]; mem = {}
            for b in reg[4]:
                if b[7]: mem.setdefault(b[1], []).append(b[0])
            for k in sorted(mem):
                if k == 0: print(f"   no-free-register blocks (in-block barriers before uses): {fmt(mem[k])}"); continue
                used = set(reg[3][cnt - k]); free = [RN[x] for x in regs if x not in used]
                print(f"   region {k}: blocks {fmt(mem[k])}  free {free}")
            import collections
            c = collections.defaultdict(list)
            for b in bars: c[b[1]].append(b[2])
            for k, v in c.items(): print(f"   barrier {k}: blocks {fmt(set(v))}")
            if inb: print(f"   in-block barriers (0x10740EBC, before a use with no free register since block start): {sorted(set((x[1], x[2]) for x in inb))}")
    i += 1
