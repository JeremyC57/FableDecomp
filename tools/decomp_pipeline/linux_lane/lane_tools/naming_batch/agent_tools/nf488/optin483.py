#!/usr/bin/env python3
"""optin483.py <gen_batch> <header> [<header>...]: for each row of work/port_<b>.tsv that failed clang with `use of undeclared identifier 'X'`
or `no member named 'X'`, find a declaration of X in the given engine headers whose #ifdef guard is a LANDED opt-in (#defined by some
landed row source); append `address MACRO...` to work/extra_<b>.tsv (rows already listed get the union). Prints what it found / missed."""
import sys, os, re, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
b = sys.argv[1]; hdrs = sys.argv[2:]
landed = set()
for f in glob.glob(R + '/rebuild/src/compiled/**/*.cpp', recursive=True):
    for m in re.finditer(r'^\s*#\s*define\s+(FABLE_\w+)', open(f, encoding='utf-8', errors='replace').read(), re.M): landed.add(m.group(1))
def guards_for(name):
    res = []
    for h in hdrs:
        stack = []
        for l in open(R + '/rebuild/include/engine/' + h, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(.*)', l)
            if m:
                if m.group(1) in ('ifdef', 'ifndef', 'if'): stack.append((m.group(1), m.group(2)))
                elif m.group(1) == 'endif' and stack: stack.pop()
                elif stack: stack[-1] = ('else', stack[-1][1])
                continue
            if re.search(r'\b%s\s*\(' % re.escape(name), l) and not l.strip().startswith('//'):
                g = [x for x in stack[1:]]
                if all(k == 'ifdef' and c.split()[0] in landed for k, c in g): res.append([c.split()[0] for k, c in g])
    return res
rep = [l.rstrip('\n').split('\t') for l in open(A + '/work/port_%s.tsv' % b)]
ex = collections.OrderedDict()
p = A + '/work/extra_%s.tsv' % b
if os.path.exists(p):
    for l in open(p):
        if l.strip(): ex.setdefault(l.split()[0], set()).update(l.split()[1:])
for r in rep:
    if r[1] != 'LAYOUT_FAIL': continue
    names = re.findall(r"(?:undeclared identifier|no member named) '(\w+)'", r[2])
    for n in names:
        g = guards_for(n)
        if g: ex.setdefault(r[0], set()).update(min(g, key=len)); print(r[0], n, min(g, key=len))
        else: print(r[0], n, 'NO_LANDED_OPTIN')
open(p, 'w').write(''.join('%s %s\n' % (a, ' '.join(sorted(m))) for a, m in ex.items()))
