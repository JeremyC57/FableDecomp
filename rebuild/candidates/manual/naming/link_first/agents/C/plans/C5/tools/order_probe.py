#!/usr/bin/env python3
"""order_probe.py: compiles every WRONG unit of tmp/ORDER_UNITS.tsv that is a row (not a test) as landed; lists those whose object holds a table with SetChildPrimitive slots (they need the switch)
and compiles these again with FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER defined first: grade and table. Writes tmp/ORDER_PROBE.tsv."""
import contextlib, io, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.argv = sys.argv[:1]; import cc, grade
R = os.environ['S'] + '/research/C5'; SW = 'FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER'; o = open(R + '/tmp/ORDER_PROBE.tsv', 'w')
def go(a, t):
    p = R + '/tmp/try/%s.cpp' % a; open(p, 'w').write(t)
    with contextlib.redirect_stdout(io.StringIO()): r = cc.one(p)
    b = R + '/tmp/obj/%s/%s.obj' % (a, a); tb = grade.tables(open(b, 'rb').read()) if os.path.exists(b) else {}
    return r[1], {k: [x for x in v if x and 'SetChildPrimitive' in x] for k, v in tb.items() if any(x and 'SetChildPrimitive' in x for x in v)}
def order(v): return 'right' if v and all('AAVCEnginePrimitiveHandle' in x[0] for x in v.values() if len(x) == 2) else 'wrong'
for l in open(R + '/tmp/ORDER_UNITS.tsv'):
    a, f, v, n = l.rstrip('\n').split('\t')
    if v != 'WRONG' or f.endswith('_test.cpp') or '/compiled/' not in f: continue
    t = open(os.environ['FABLE_ROOT'] + '/' + f, encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n'); s, T = go(a, t); use = len(re.findall(r'SetChildPrimitive', re.sub(r'//.*', '', t)))
    x = [a, s, 'tables ' + (' '.join(k[4:] for k in T) or '-'), order(T) if T else '-', 'own text names it %d times' % use]
    if T or use:
        i = re.search(r'^[ \t]*#', t, re.M).start(); s2, T2 = go(a, t[:i] + '#define %s\n' % SW + t[i:]); x += [s2, order(T2) if T2 else '-']
    else: x += ['', '']
    o.write('\t'.join(x) + '\n'); o.flush()
