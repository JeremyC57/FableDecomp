#!/usr/bin/env python3
"""order_link.py [--write] [HOME:COPY ...] : keeps rebuild/oracles/link_order.txt (the order of the objects in our link) in step with what must stand before what.
Run in the repo root. It reads
  link_order_first.tsv     a home (row_object) before the object with a differing copy of its function (link.exe keeps the first pick-any copy)
  link_order_startup.txt   the objects with start-up code, in retail's order; never broken
  link_order_rings.tsv     pairs known to have no order (each wants to be first): left out, printed as a number
and the pairs on the command line (as a kit would add them); a thin row there counts as the row it includes. Without --write it only reports; exit 0 = every pair stands right. With --write it orders the
file again, keeping every other object where it is as far as possible, and adds the command line's pairs to link_order_first.tsv. Exit 1 = a pair stands wrong
(no --write), a row is missing, or a new ring: then nothing is written and the pairs of the ring are printed; the copy has to be cured."""
import collections, glob, heapq, re, sys
O = 'rebuild/oracles/link_order'
def rd(p): return [l.rstrip('\n').split('\t') for l in open(O + p, encoding='utf-8') if l.strip()]
def order(objs, E):
    """objs in their present order, moved only where an edge a -> b (a first) asks for it; shorter than objs when a ring is left"""
    pos = {o: i for i, o in enumerate(objs)}; I = collections.Counter(b for a in E for b in E[a]); h = [i for o, i in pos.items() if not I[o]]; heapq.heapify(h); out = []
    while h:
        o = objs[heapq.heappop(h)]; out.append(o)
        for b in E.get(o, ()):
            I[b] -= 1
            if not I[b]: heapq.heappush(h, pos[b])
    return out
def wrong(objs, pairs):
    p = {o: i for i, o in enumerate(objs)}; return [(a, b) for a, b in pairs if p[a] >= p[b]]
def ring(rest, E):
    """one ring among the objects that order() could not place"""
    pre = collections.defaultdict(set)
    for a in rest:
        for b in E.get(a, ()):
            if b in rest: pre[b].add(a)
    v = min(x for x in rest if pre[x]); seen = []
    while v not in seen: seen.append(v); v = min(pre[v])
    return (seen[seen.index(v):] + [v])[::-1]
def owner(a, have, src=None):
    """the row whose object holds row a: a itself, or for a thin row (no line of its own) the row it includes; '' when there is none"""
    seen = []
    while a not in have:
        if a in seen: return ''
        seen.append(a); t = (src or read)(a); m = re.search(r'^[ \t]*#[ \t]*include[ \t]*"[^"\n]*_([0-9a-f]{8})\.cpp"', t, re.M)
        if not m: return ''
        a = m[1]
    return a
def read(a):
    f = glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp' % (a[:2], a[2:4], a)); return open(f[0], encoding='utf-8', errors='replace').read() if f else ''
def solve(objs, first, start, rings, new=()):
    """-> (new order or None, messages)"""
    pairs = [p for p in dict.fromkeys(list(first) + list(new)) if p not in rings]; have = set(objs); msg = []
    miss = sorted({x for p in pairs for x in p} - have)
    if miss: return None, ['no line in link_order.txt: ' + ' '.join(miss[:10])]
    E = collections.defaultdict(set)
    for a, b in pairs + [p for p in zip(start, start[1:]) if p[0] != p[1]]: E[a].add(b)
    out = order(objs, E)
    if len(out) < len(objs): return None, ['ring, no order exists: ' + ' -> '.join(ring(have - set(out), E))]
    return out, msg
def main(argv):
    new = [tuple(x.lower().replace('0x', '').split(':')) for x in argv if ':' in x]; write = '--write' in argv
    objs = [q[0] for q in rd('.txt')]; have = set(objs)
    if new:
        r = [(owner(a, have) or a, owner(b, have) or b) for a, b in new]; same = sum(a == b for a, b in r); new = [p for p in dict.fromkeys(r) if p[0] != p[1]]
        if same: print('%d pairs are one object (thin rows)' % same)
    F = rd('_first.tsv')[1:]; first = [(q[0], q[1]) for q in F]; start = [q[0] for q in rd('_startup.txt')]; rings = {(q[0], q[1]) for q in rd('_rings.tsv')[1:]}
    out, msg = solve(objs, first, start, rings, new)
    if out is None: print('\n'.join(msg)); return 1
    bad = wrong(objs, [p for p in dict.fromkeys(first + new + list(zip(start, start[1:]))) if p not in rings and p[0] != p[1]])
    print('objects %d, pairs %d, start-up objects %d, known rings %d; in the wrong order now: %d%s' % (len(objs), len(set(first + new)), len(start), len(rings), len(bad), ' ' + ' '.join('%s:%s' % b for b in bad[:8]) if bad else ''))
    if not write: return 1 if bad else 0
    with open(O + '.txt', 'w', encoding='utf-8') as f: f.write('\n'.join(out) + '\n')
    add = [p for p in new if p not in first]
    if add:
        with open(O + '_first.tsv', 'a', encoding='utf-8') as f: f.writelines('%s\t%s\t-\t-\t-\n' % p for p in add)
    print('written: %d objects moved, %d pairs added' % (sum(a != b for a, b in zip(objs, out)), len(add))); return 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
