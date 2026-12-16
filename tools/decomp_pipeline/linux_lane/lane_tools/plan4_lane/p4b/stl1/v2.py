#!/usr/bin/env python3
# v2.py ROWS.tsv OUTROOT [rows...] : (STL1, R7 V2) in each V2-only row source, move the member's declaration / inline definition inside
# `class _Rb_tree` under `private:` (VC7.1 `A` access letter, as STLport 4.6.2 declares _M_insert / _M_lower_bound / _M_upper_bound),
# restoring `public:` after it; the `// Leaf:` line takes the canonical spelling when it names the full old one. Writes OUTROOT/<Source>.
import csv, os, re, sys
rows = [r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t') if r['kinds'] == 'V2_access_letter']
out = sys.argv[2]; only = set(sys.argv[3:])
for r in rows:
    if only and r['row'] not in only: continue
    src = 'rebuild/src/compiled/' + r['source']; t = open(src, encoding='utf-8').read()
    mem = re.match(r'\?([A-Za-z_]+)@', r['canonical']).group(1)
    m = re.search(r'\n(?:class|struct) _Rb_tree\b[^;{]*\{', t)
    if not m: print(r['row'], 'NO_CLASS'); continue
    # the class body end: brace matching from the class's opening brace
    i = m.end(); depth = 1
    while depth:
        c = t[i]; depth += (c == '{') - (c == '}'); i += 1
    body0, body1 = m.end(), i
    lines = t[body0:body1].split('\n'); off = []
    hit = [k for k, l in enumerate(lines) if re.search(r'\b' + mem + r'\s*\(', l) and not l.lstrip().startswith('//')]
    if not hit: print(r['row'], 'NO_DECL', mem); continue
    k = hit[0]
    # extent: up to the line ending the declaration (`;` at depth 0) or the inline body's closing brace
    j = k; d = 0; seen = False
    while True:
        l = re.sub(r'//.*', '', lines[j]); d += l.count('{') - l.count('}'); seen |= '{' in l
        if (seen and d == 0) or (not seen and l.rstrip().endswith(';')): break
        j += 1
    ind = re.match(r'\s*', lines[k]).group(0)
    new = lines[:k] + ['private:   // STLport 4.6.2 _tree.h declares %s private (retail spelling: VC7.1 access letter A; STL1, ruling R7)' % mem] + lines[k:j + 1] + ['public:'] + lines[j + 1:]
    t2 = t[:body0] + '\n'.join(new) + t[body1:]
    old_leaf = re.search(r'^// Leaf: (\S+)', t2, re.M)
    if old_leaf and old_leaf.group(1).startswith('?' + mem + '@'):
        t2 = t2.replace('// Leaf: ' + old_leaf.group(1), '// Leaf: ' + r['canonical'], 1)
    p = os.path.join(out, r['source']); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', encoding='utf-8').write(t2)
    print(r['row'], 'EDITED', mem, 'lines', k, j, 'leaf', 'canonical' if old_leaf and old_leaf.group(1).startswith('?' + mem + '@') else (old_leaf.group(1)[:40] if old_leaf else '-'))
