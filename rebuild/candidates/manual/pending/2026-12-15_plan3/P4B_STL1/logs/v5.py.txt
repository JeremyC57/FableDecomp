#!/usr/bin/env python3
# v5.py ROWS.tsv OUTROOT row... : (STL1, R7 V5) make a row-local `_M_find` the STLport 4.6.2 member template (`template <class _KT>
# _Link_type _M_find(const _KT& __k) const`): the class declaration, the out-of-class definition, and an explicit instantiation of
# `_M_find<key>` after the row's `template class _Rb_tree<...>;` (a class instantiation does not instantiate member templates).
# With `private` (V2 too) the declaration is also put under `private:` unless it already is. Leaf lines naming the old full spelling
# take the canonical one.
import csv, os, re, sys
rows = {r['row']: r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t')}
out = sys.argv[2]
def split_top(s):
    out, d, cur = [], 0, ''
    for c in s:
        if c == '<': d += 1
        if c == '>': d -= 1
        if c == ',' and d == 0: out.append(cur.strip()); cur = ''; continue
        cur += c
    return out + [cur.strip()]
for row in sys.argv[3:]:
    r = rows[row]; src = 'rebuild/src/compiled/' + r['source']; t = open(src, encoding='utf-8').read(); L = t.split('\n')
    dk = [i for i, l in enumerate(L) if re.search(r'\b_M_find\(const (\w+)& (\w+)\) const;', l) and not l.lstrip().startswith('//')]
    assert len(dk) == 1, (row, 'decl', dk)
    i = dk[0]; m = re.search(r'_M_find\(const (\w+)& (\w+)\) const;', L[i]); K, v = m.group(1), m.group(2)
    ind = re.match(r'\s*', L[i]).group(0)
    L[i] = ind + 'template <class _KT> ' + L[i].strip().replace('_M_find(const %s& %s) const;' % (K, v), '_M_find(const _KT& %s) const;' % v)
    if 'V2_access_letter' in r['kinds']:
        prev = [l.strip() for l in L[:i] if l.strip().rstrip(':') in ('public', 'private', 'protected')]
        if not prev or prev[-1] != 'private:':
            L[i:i + 1] = [ind + 'private:   // STLport 4.6.2 _tree.h: _M_find is a private member template (STL1, ruling R7)', L[i], ind + 'public:']
    df = [j for j, l in enumerate(L) if re.search(r'::_M_find\(const %s& %s\) const' % (K, v), l)]
    assert len(df) == 1, (row, 'def', df)
    j = df[0]; L[j] = L[j].replace('::_M_find(const %s& %s) const' % (K, v), '::_M_find(const _KT& %s) const' % v)
    tj = max(k for k in range(j) if L[k].startswith('template <'))
    L.insert(tj + 1, 'template <class _KT>   // STLport 4.6.2: the member template (STL1, ruling R7)')
    t2 = '\n'.join(L)
    m = re.search(r'\ntemplate class ((?:std::)?)_Rb_tree<', t2)
    assert m, (row, 'no template class')
    k = m.end(); d = 1
    while d: d += (t2[k] == '<') - (t2[k] == '>'); k += 1
    args = t2[m.end():k - 1]; e = t2.index(';', k) + 1; ns = m.group(1)
    a = split_top(args); key, val = a[0], a[1]
    inst = '\ntemplate %s_Rb_tree_node<%s >* %s_Rb_tree<%s >::_M_find<%s >(const %s&) const;   // the member template\'s explicit instantiation (STL1)' % (ns, val, ns, args.strip(), key, key)
    t2 = t2[:e] + inst + t2[e:]
    ol = re.search(r'^// Leaf: (\S+)', t2, re.M)
    if ol and ol.group(1).startswith('?_M_find@'): t2 = t2.replace('// Leaf: ' + ol.group(1), '// Leaf: ' + r['canonical'], 1)
    p = os.path.join(out, r['source']); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', encoding='utf-8').write(t2)
    print(row, 'EDITED key', key[:50], 'leaf', (ol.group(1)[:30] if ol else '-'))
