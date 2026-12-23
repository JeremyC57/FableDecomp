"""virtuals.py: (1) blocks/VIRTUALS.tsv, for every table of TABLES.tsv the virtual functions its own class declares, in slot order, with access, name and retail
address; (2) work/headers.tsv, every shared header that declares such a class with a body and lacks an override (or has a virtual the class does not own)."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fill import *
SG = {**SIG, 'OnPredicateFail': 'virtual void OnPredicateFail();', 'OnInterrupted': 'virtual void OnInterrupted();', 'GetParentScript': 'virtual CScriptBase* GetParentScript() const;'}
ACC = {'E': 'private', 'A': 'private', 'I': 'protected', 'M': 'protected', 'Q': 'public', 'U': 'public'}
def own(t, w):
    p = scope('?x@' + t[4:]); pn = p or undname(['?x@' + t[4:].split('@@6B@')[0] + '@@2HA'])['?x@' + t[4:].split('@@6B@')[0] + '@@2HA'].split(' int ')[-1].rsplit('::x', 1)[0]; r = []
    for i, s in enumerate(w['slots']):
        n = FIX.get(s[0]) or s[2] or s[1]
        if not n: r.append((i, s[0], '', '', 'no right name known')); continue
        if n == '__purecall' or not (n.startswith('??_G') or scope(n) == p): continue
        if n.startswith('??_G'): r.append((i, s[0], n, 'public', 'virtual ~%s();' % re.sub('<.*', '', pn).split('::')[-1])); continue
        m = method(n); x = (SG[m], ACC[re.search(r'@@([A-Z])[A-E]', n[1:]).group(1)], 0) if m in SG and w['fam'] else decl(n, p) if p else None
        r.append((i, s[0], n, x[1] if x else '', x[0] if x else 'write by hand: ' + undname([n])[n]))
    return p, r
if __name__ == '__main__':
    out = open(ME + '/blocks/VIRTUALS.tsv', 'w'); out.write('table\tretail_table\tslot\tretail_address\tname\taccess\tdeclaration\n'); O = {}
    for t in sorted(want):
        for ra, w in sorted(want[t].items()):
            p, r = own(t, w); O[t] = (p, r)
            for i, a, n, ac, d in r: out.write('\t'.join([t, ra, str(i), a, n, ac, d]) + '\n')
    H = collections.defaultdict(list); rep = []
    names_ = {p.split('::')[-1].split('<')[0]: (t, p, r) for t, (p, r) in O.items() if p}
    for f in sorted(glob.glob(INC + '/engine/**/*.h', recursive=True)):
        s = open(f, encoding='utf-8', errors='surrogateescape', newline='').read()
        if not any(re.search(r'\b(?:class|struct)\s+(?:FABLE_\w+\s+)?%s\b[^;(){}]*\{' % k, s) for k in set(re.findall(r'\b(?:class|struct)\s+(\w+)', s)) & set(names_)): continue
        b = cxx.blank(s)
        for d in cxx.classes(b):
            if d['name'] not in names_: continue
            t, p, r = names_[d['name']]
            if '::' in p and p.split('::')[-2] not in s: continue
            have = {re.search(r'(~?\w+)\s*\(', re.sub(r'\bvirtual\b', '', m[2])).group(1) for m in cxx.members(b, d) if re.search(r'(~?\w+)\s*\(', re.sub(r'\bvirtual\b', '', m[2])) and re.match(r'(?:FABLE_\w+\s+)?virtual', m[2])}
            hall = {x for m in cxx.members(b, d) for x in re.findall(r'(~?\w+)\s*\(', m[2])}
            miss = [(i, a, n, ac, dd) for i, a, n, ac, dd in r if i and n and method(n) not in have]
            if miss: rep.append((os.path.relpath(f, W), p, 'polymorphic' if d['bases'] or have else 'no base, no virtual', len(have), [(method(n), 'declared without virtual' if method(n) in hall else 'missing') for i, a, n, ac, dd in miss]))
    with open(ME + '/work/headers.tsv', 'w') as fo:
        for x in rep: fo.write('\t'.join([x[0], x[1], x[2], str(x[3]), '; '.join('%s %s' % y for y in x[4])]) + '\n')
    print(len(O), 'tables;', len(rep), 'header classes lack overrides', collections.Counter(x[2] for x in rep), 'own-slot lines by hand', sum('by hand' in q[4] or 'no right' in q[4] for p, r in O.values() for q in r))
