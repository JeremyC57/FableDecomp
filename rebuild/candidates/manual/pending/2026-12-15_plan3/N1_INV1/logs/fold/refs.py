#!/usr/bin/env python3
"""refs.py ADDR... : every retail reference to each address: E8 call / E9 jmp rel32, 0F 8x jcc rel32, EB/7x short jumps, and any
4-byte little-endian pointer (any section, any byte offset). Prints counts and up to 6 referencing sites per kind."""
import sys, struct, re, collections
sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/adv'); import rdis
T = [int(a, 16) for a in sys.argv[1:]]; ts = set(T); hit = collections.defaultdict(list)
a0, vs, ro, rs = [s for s in rdis.secs if s[0] == 0x401000][0]; tb = rdis.d[ro:ro + rs]
for i in range(len(tb) - 6):
    o = tb[i]
    if o in (0xE8, 0xE9):
        t = (a0 + i + 5 + struct.unpack_from('<i', tb, i + 1)[0]) & 0xffffffff
        if t in ts: hit[t].append(('call' if o == 0xE8 else 'jmp', a0 + i))
    elif o == 0x0F and 0x80 <= tb[i + 1] <= 0x8F:
        t = (a0 + i + 6 + struct.unpack_from('<i', tb, i + 2)[0]) & 0xffffffff
        if t in ts: hit[t].append(('jcc', a0 + i))
    elif o == 0xEB or 0x70 <= o <= 0x7F:
        t = (a0 + i + 2 + struct.unpack_from('<b', tb, i + 1)[0]) & 0xffffffff
        if t in ts: hit[t].append(('short', a0 + i))
for va, vsz, rof, rsz in rdis.secs:
    b = rdis.d[rof:rof + rsz]
    for t in T:
        for m in re.finditer(re.escape(struct.pack('<I', t)), b): hit[t].append(('ptr', va + m.start()))
for t in T:
    c = collections.Counter(k for k, _ in hit[t])
    print('%08x' % t, dict(c), ' '.join('%s@%08x' % x for x in hit[t][:6]))
