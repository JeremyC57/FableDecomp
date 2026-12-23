#!/usr/bin/env python3
"""inline_places.py HOME:PLACE,PLACE ... : evidence from Fable.exe that a function is inline at the named places ($S: the scratch folder that holds dl/game; run in the repo root).
Two things are read. (1) Does the place call or jump to the home? Then it is not inline there. That it does not is no proof: a place that never uses the function has no call either
(account B, 2026-12-23: three rows were accepted by mistake because only this was read). (2) What the home itself refers to, functions it calls and addresses in the data sections: the place has to
hold each of them. The verdict is FOUND when the home has at least one reference that few functions share and the place holds all of them, READ IT when there is nothing to compare or the
references are common ones, MISSING when the place lacks one, CALLS IT when it calls the home. A function that the home calls may be inline at the place as well: then what that one refers to is looked
for. READ IT: a person compares the instructions. MISSING is not inline unless somebody shows where the missing reference went (a dead table store, a third function inline). Exit code 1 for CALLS IT and MISSING."""
import bisect, collections, os, re, struct, sys
RARE = 200                                  # a reference that more functions than this hold says nothing about one of them
class Exe:
    def __init__(self, path, starts):
        self.d = d = open(path, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; o = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
        self.base = struct.unpack_from('<I', d, pe + 52)[0]; self.secs = [struct.unpack_from('<8sIIII', d, o + 40 * i) for i in range(n)]
        t = next(s for s in self.secs if s[0].startswith(b'.text')); self.t0, self.t = self.base + t[2], d[t[4]:t[4] + t[3]]
        self.lo = min(self.base + s[2] for s in self.secs if s[2] > t[2]); self.hi = max(self.base + s[2] + max(s[1], s[3]) for s in self.secs)
        self.starts = sorted(set(starts)); self.set = set(self.starts); self.count = collections.Counter(); self.memo = {}
    def body(self, a):
        i = bisect.bisect_right(self.starts, a); e = self.starts[i] if i < len(self.starts) else self.t0 + len(self.t)
        b = self.t[a - self.t0:e - self.t0]
        for i in range(1, len(b)):          # the function ends where int3 fills up to the next 16 bytes; small functions without a row may stand behind it
            k = -(a + i) % 16
            if k and b[i:i + k] == b'\xcc' * k and (k > 2 or b[i - 1] == 0xc3 or b[i - 3:i - 2] == b'\xc2'): return b[:i]
        return b.rstrip(b'\xcc')
    def refs(self, a):
        """(functions called or jumped to, data addresses) of the code that starts at a; found by value, so without an instruction boundary: a rare false one is possible"""
        if a in self.memo: return self.memo[a]
        b = self.body(a); f, g = set(), set()
        for i in range(len(b) - 3):
            v = struct.unpack_from('<I', b, i)[0]
            if self.lo <= v < self.hi: g.add(v)
            if i and b[i - 1] in (0xe8, 0xe9):
                x = (a + i + 4 + struct.unpack_from('<i', b, i)[0]) & 0xffffffff
                if x in self.set and x != a: f.add(x)
        self.memo[a] = f, g; return f, g
    def tally(self):
        for a in self.starts:
            if self.t0 <= a < self.t0 + len(self.t):
                f, g = self.refs(a)
                for x in f | g: self.count[x] += 1
def judge(e, home, place):
    f, g = e.refs(home); F, G = e.refs(place)
    if home in F: return 'CALLS IT', 'not inline at this place'
    want = f | g; miss, also = set(), []
    for x in want - (F | G):                # a function the home calls can itself be inline at the place: then the place holds what that function refers to
        h = set().union(*e.refs(x)) if x in e.set else set()
        if h and not h - (F | G): also.append('%08x inline too (%s)' % (x, ' '.join('%08x' % y for y in sorted(h)))); want = want - {x} | h
        else: miss.add(x)
    rare = [x for x in want if e.count[x] <= RARE]
    if miss: return 'MISSING', 'the place lacks ' + ' '.join('%08x' % x for x in sorted(miss))
    if not rare: return 'READ IT', 'no reference to compare' if not want else 'only common references: ' + ' '.join('%08x (%d)' % (x, e.count[x]) for x in sorted(want))
    return 'FOUND', 'the place holds ' + ' '.join('%08x' % x for x in sorted(want)) + ''.join('; ' + x for x in also)
def rows(): return [int(x, 16) for x in re.findall(r"        Address = '([0-9A-Fa-f]{8})'", open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read())]
def main(argv):
    if not argv: print(__doc__); return 2
    e = Exe(os.path.join(os.environ['S'], 'dl/game/Fable The Lost Chapters/Fable.exe'), rows()); e.tally(); bad = 0
    for a in argv:
        h, p = a.split(':'); h = int(h, 16)
        for x in (int(q, 16) for q in p.split(',') if q):
            if x not in e.set: v, why = 'READ IT', 'no row starts at the place'
            else: v, why = judge(e, h, x)
            bad += v in ('CALLS IT', 'MISSING'); print('%08x at %08x: %s: %s' % (h, x, v, why))
    return 1 if bad else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
