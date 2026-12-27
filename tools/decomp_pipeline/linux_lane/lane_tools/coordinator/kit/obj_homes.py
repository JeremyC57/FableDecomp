#!/usr/bin/env python3
"""obj_homes.py ADDRESS|?name[:PLACE,PLACE] ... : which object file supplied a function in the PDBs' builds (run in the repo root; ghidra_out/egor_obj_functions.tsv, fablewin_obj_functions.tsv,
egod_carved_functions.tsv). A function written once in a source file comes from the same object in every build. Verdicts:
  INLINE   two builds took it from different objects: it stood in both, so it was inline in a header
  LOOK     one object only: compare its name with the class (an object that has nothing to do with the class speaks for inline, the class's own object against it)
  NONE     no build has the function under this name
With places (functions that hold it inline, shown by inline_places.py or by the compiler): INLINE as well when a build supplied a place from another object than the home, because then two
source files knew the body. OWN OBJECT ONLY: every place stands in the home's object, which proves nothing (the compiler expands a plain function of the same file too).
Ego_d is read by the undecorated name (its list has no decorated one), so it counts only when that name is not overloaded in the other lists."""
import collections, glob, re, sys
def load():
    by, plain = collections.defaultdict(dict), collections.defaultdict(lambda: collections.defaultdict(set))
    names = collections.defaultdict(set)
    for build, f, k in (('Ego_r', 'egor_obj_functions', 6), ('FableWin', 'fablewin_obj_functions', 6)):
        for l in open('ghidra_out/%s.tsv' % f, encoding='utf-8', errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > k and q[k].startswith('?') and same(q[k], q[5]): by[q[k]].setdefault(build, set()).add(obj(q[0])); names[q[5]].add(q[k])
    for l in open('ghidra_out/egod_carved_functions.tsv', encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 4: plain[q[4]]['Ego_d'].add(obj(q[0]))
    return by, plain, names
def same(dec, proc):
    """the object really has the function `dec`: the linker folds equal functions, and then the last column (the public name of the address) belongs to only one of them, while proc_name is
    each object's own (account C, 2026-12-27: OnActivate of CActionBase seemed to come from four objects of Ego_r.pdb, three of them had another function of five bytes)"""
    d, t = 0, ''
    for c in proc.replace('operator<', 'operator_').replace('operator->', 'operator_').replace('operator>', 'operator_'):
        d += (c == '<') - (c == '>'); t += c if d == 0 and c != '>' else ''
    q = t.replace(' ', '').split('::'); last = q[-1]; scope = q[-2] if len(q) > 1 else ''
    if scope and '@' + scope + '@' not in '@' + re.sub(r'^\?\??(_?[0-9A-Z])?|\$', '@', dec).replace('?', '@'): return "'" in scope   # an unnamed namespace
    if dec.startswith('??0'): return last == scope
    if dec.startswith('??1'): return last.startswith('~')
    if dec.startswith('??$?'): return True
    if dec.startswith('??$'): return dec[3:].startswith(last + '@')
    if dec.startswith('??'): return 'operator' in last or "'" in last
    return dec[1:].startswith(last + '@') or dec[1:].startswith('?')
def obj(x): return x.replace('/', '\\').split('\\')[-1].lower()
def judge(name, by, plain, names):
    d = dict(by.get(name, {})); und = [n for n, s in names.items() if name in s]
    if len(und) == 1 and len(names[und[0]]) == 1 and und[0] in plain: d['Ego_d'] = set(plain[und[0]]['Ego_d'])
    if not d: return 'NONE', d
    sets = list(d.values())
    return ('INLINE' if any(not a & b for a in sets for b in sets) or any(len(a) > 1 for a in sets) else 'LOOK'), d
def main(argv):
    if not argv: print(__doc__); return 2
    selves = {}
    for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1 and q[1].startswith('?'): selves[q[0].lower()] = q[1]
    by, plain, names = load()
    def full(a):
        k = a.lower().removeprefix('0x').zfill(8); n = a if a.startswith('?') else selves.get(k, '')
        if not n:                           # not every row stands in the table: then its source's own Leaf line
            for f in glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp' % (k[:2], k[2:4], k)):
                m = re.search(r'^// Leaf: (\?\S+)', open(f, encoding='utf-8', errors='replace').read(), re.M); n = m[1] if m else ''
        return n
    for x in argv:
        a, _, places = x.partition(':') if not x.startswith('?') else (x, '', ''); n = full(a)
        if not n: print('NO NAME\t%s\tneither the table nor the source gives a full name: pass the name itself' % a); continue
        v, d = judge(n, by, plain, names); other, same = [], []
        for q in (q for q in places.split(',') if q):
            e = judge(full(q), by, plain, names)[1] if full(q) else {}
            for b in d:
                if b in e: (same if d[b] & e[b] else other).append('%s in %s (%s)' % (q, ', '.join(sorted(e[b])), b))
        if v == 'LOOK' and other: v = 'INLINE'
        elif v == 'LOOK' and same: v = 'OWN OBJECT ONLY'
        print('%s\t%s\t%s\t%s%s' % (v, a, '; '.join('%s: %s' % (b, ', '.join(sorted(s))) for b, s in sorted(d.items())), n[:70], '\tplace ' + other[0] if other else ''))
    return 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
