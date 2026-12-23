#!/usr/bin/env python3
"""rowmodel.py: the class models that stand in a row's own source. classes(text) -> [Cls]; members(text, Cls) -> depth-1 statements with their spans.
As a command: compares every local polymorphic model in the emitter rows with the PDB and writes tmp/MODELS.tsv."""
import collections, csv, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
def blank(t):
    """comments and literals replaced by spaces of the same length"""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)
Cls = collections.namedtuple('Cls', 'key name bases start open close')
def close(b, i):
    d = 0
    for j in range(i, len(b)):
        if b[j] == '{': d += 1
        elif b[j] == '}':
            d -= 1
            if not d: return j
    return len(b)
def classes(t):
    b = blank(t); out = []
    for m in re.finditer(r'\b(class|struct)\s+((?:\w+::)*\w+)\s*(:(?!:)[^;{}()]*)?\{', b):
        if re.search(r'template\s*<[^{};]*>\s*$', b[:m.start()][-200:]): continue
        out.append(Cls(m[1], m[2], (m[3] or '').strip(': \n'), m.start(), m.end() - 1, close(b, m.end() - 1)))
    return out
def members(t, c):
    """[(start, end, text)] of the statements directly in the class body; access labels stand alone"""
    b = blank(t); i = c.open + 1; out = []; s = None; d = 0; par = 0
    while i < c.close:
        ch = b[i]
        if b[i] == '#' and s is None:
            j = b.find('\n', i); i = j if j > 0 else c.close; continue
        if s is None:
            if ch.isspace(): i += 1; continue
            m = re.compile(r'(public|protected|private)\s*:(?!:)').match(b, i)
            if m: out.append((i, m.end(), m[1] + ':')); i = m.end(); continue
            s = i
        if ch == '(': par += 1
        elif ch == ')': par -= 1
        elif ch == '{':
            j = close(b, i); k = j + 1
            while k < c.close and b[k].isspace(): k += 1
            func = '(' in b[s:i] and not re.match(r'\s*(class|struct|enum|union)\b', b[s:i])
            if func and b[k:k+1] != ';': out.append((s, j + 1, t[s:j + 1])); s = None; i = j + 1; continue
            if func: out.append((s, k + 1, t[s:k + 1])); s = None; i = k + 1; continue
            i = j + 1; continue
        elif ch == ';' and par == 0: out.append((s, i + 1, t[s:i + 1])); s = None
        i += 1
    return out
def method(x):
    """name of the method a member statement declares, None for data"""
    y = re.sub(r'\s+', ' ', blank(x)); m = re.search(r'(~\s*\w+|operator\s*[^\s(]+|\b\w+)\s*\(', y.split('{')[0])
    return m and m[1].replace(' ', '')
if __name__ == '__main__':
    import slottab as ST, decl
    rows = []; st = collections.Counter(); seen = set()
    em = list(csv.DictReader(open(ST.T + '/EMITTERS.tsv'), delimiter='\t'))
    for a in sorted({r['row'] for r in em}):
        f = next((r['file'] for r in em if r['row'] == a and r['file']), '')
        if not f: continue
        t = open(ST.W + '/' + f, errors='replace').read()
        for c in classes(t):
            ms = members(t, c); vs = [m for m in ms if re.match(r'virtual\b', m[2])]
            n = c.name
            if not vs and not c.bases: continue
            pdb = None
            for q in (n, 'NParticleEngine::' + n, 'NGameText::' + n) + tuple('::'.join(x) for x in ()):
                if decl.V(q) and decl.V(q).table(q): pdb = q; break
            if not pdb: rows.append((a, n, '-', c.bases, '', 'not in the PDB', holder(a) if 0 else '')); st['no pdb'] += 1; continue
            v = decl.V(pdb); pb = [x for x, o in v.rec(pdb)[0]]; lb = [re.sub(r'^(public|protected|private|virtual)\s+', '', x.strip()) for x in c.bases.split(',') if x.strip()]
            own = decl.own(pdb); want = [o[3] for o in own]; got = [method(m[2]) for m in vs]
            miss = list((collections.Counter(want) - collections.Counter(got)).elements()); extra = list((collections.Counter(got) - collections.Counter(want)).elements())
            bs = 'base ok' if [x.split('::')[-1] for x in pb] == [x.split('::')[-1] for x in lb] else 'base differs'
            k = bs + (', complete' if not miss and not extra else ', missing' if not extra else ', placeholder'); st[k] += 1
            rows.append((a, n, k, c.bases, ','.join(pb), 'missing ' + ' '.join(miss) + ' | not in PDB ' + ' '.join(map(str, extra)), ''))
    open(ST.T + '/MODELS.tsv', 'w').write('row\tclass\tstate\tlocal_bases\tpdb_bases\tnote\tx\n' + ''.join('\t'.join(x) + '\n' for x in rows)); print(len(rows), st)
    print(collections.Counter((r[3], r[4]) for r in rows if 'base differs' in r[2]).most_common(60))
