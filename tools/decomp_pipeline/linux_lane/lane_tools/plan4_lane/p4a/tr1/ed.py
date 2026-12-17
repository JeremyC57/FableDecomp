#!/usr/bin/env python3
# ed.py WT : apply the Transfer<> binder respells listed in edits.tsv (binder target old new) to copies of the binder sources in new/
import re, glob, os, sys, collections
WT = sys.argv[1]; M = os.path.dirname(os.path.abspath(__file__)); NEW = M + '/new'
SKIP = set(open(M + '/skip.txt').read().split()) if os.path.exists(M + '/skip.txt') else set()
PRIM = {'M': 'float', 'J': 'long', 'K': 'unsigned long', '_N': 'bool', 'E': 'unsigned char', 'H': 'int', 'D': 'char', 'F': 'short', 'G': 'unsigned short', 'I': 'unsigned int', 'N': 'double', 'C': 'signed char'}
def targ(n):
    a = n[len('??$Transfer@'):n.index('@CPersistContext@@')]
    if a in PRIM: return ('prim', PRIM[a], [], a)
    ptr = a.startswith('PA')
    if ptr: a = a[2:]
    kind = {'W4': 'enum', 'V': 'class', 'U': 'struct'}[a[:2] if a.startswith('W4') else a[0]]
    body = a[2:] if a.startswith('W4') else a[1:]
    parts = body.rstrip('@').split('@')
    return (kind, parts[0], list(reversed(parts[1:])), a, ptr)
def cxx(t):
    k, name, scopes = t[:3]
    return name if k == 'prim' else '::'.join(scopes + [name]) + ('*' if len(t) > 4 and t[4] else '')
def ensure_type(text, t, before):
    k, name, scopes = t[:3]
    if k == 'prim': return text
    if re.search(r'\b(enum|class|struct)\s+' + re.escape(name) + r'\b', text): return text
    decl = ('enum %s { };' % name) if k == 'enum' else ('%s %s;' % (k, name))
    for s in reversed(scopes): decl = 'namespace %s { %s }' % (s, decl)
    decl += '   // PLAN5 P4A_TR1: the Transfer<T> argument type'
    i = text.index(before)
    return text[:i] + decl + '\n' + text[i:]
E = collections.defaultdict(list)
for l in open(M + '/edits.tsv'):
    b, a, o, n = l.rstrip('\n').split('\t')
    if b in SKIP or a in SKIP: continue
    E[b].append((a, o, n))
report = []
for b, lst in sorted(E.items()):
    f = glob.glob(f'{WT}/rebuild/src/compiled/00/{b[2:4]}/*_{b}.cpp')[0]
    t = open(f).read(); orig = t
    m = re.search(r'(class|struct)\s+CPersistContext\b[^{;]*\{', t)
    if not m: report.append((b, 'NO_CPERSISTCONTEXT')); continue
    cls_start = m.start(); body_open = m.end()
    # class body end: matching brace
    d = 1; i = body_open
    while d:
        c = t[i]; d += (c == '{') - (c == '}'); i += 1
    cls_end = i
    cls = t[body_open:cls_end]
    ok = True
    for a, o, n in lst:
        tt = targ(n); T = cxx(tt)
        name = o[1:].split('@')[0]
        params = o.split('@@QAEX', 1)[1] if '@@QAEX' in o else ''
        ptr = params.startswith('PA')
        # drop the declaration of the old method from the class body
        if name == 'Transfer':
            pat = r'\bvoid\s+Transfer\s*\(\s*(?:const\s+)?' + re.escape(tt[1]) + r'\s*[&*][^;]*\)\s*;(?:[ \t]*//[^\n]*)?'
        else:
            pat = r'\bvoid\s+' + re.escape(name) + r'\s*\([^;]*\)\s*;(?:[ \t]*//[^\n]*)?'
        cls2, k = re.subn(pat, '', cls, count=1)
        if k != 1: report.append((b, a, 'DECL_NOT_FOUND', name)); ok = False; continue
        cls = cls2
        if name != 'Transfer':
            # rewrite the calls outside the class body
            def rw(mm):
                arg = mm.group(2).strip()
                if ptr: return '%sTransfer(*(%s*)(%s))' % (mm.group(1), T, arg)
                return '%sTransfer(*(%s*)&(%s))' % (mm.group(1), T, arg)
            rest = t[cls_end:]
            rest2, k = re.subn(r'((?:\.|->))' + re.escape(name) + r'\s*\(((?:[^()]|\([^()]*\))*)\)', lambda mm: rw(mm), rest)
            if k == 0: report.append((b, a, 'NO_CALLS', name)); ok = False; continue
            t = t[:cls_end] + rest2  # keep class body positions (cls replaced below)
        report.append((b, a, 'OK', name, T))
    if not ok: continue
    if not re.search(r'template\s*<\s*(class|typename)\s+\w+\s*>\s*void\s+Transfer\s*\(\s*\w+\s*&\s*\w*\s*\)', cls):
        cls = '\npublic:\n    template <class T> void Transfer(T& value);   // the one-argument CPersistContext::Transfer<T> (PLAN5 P4A_TR1)\n' + cls
    t = t[:body_open] + cls + t[cls_end:]
    for a, o, n in lst: t = ensure_type(t, targ(n), t[cls_start:cls_start + 1] and m.group(0)[:20])
    note = '// PLAN5 agent A (2026-12-17, P4A_TR1; coordinator ruling on the Transfer<>() unit): the CPersistContext calls bind the one-argument template\n//   spelling ??$Transfer@T@CPersistContext@@QAEXAAT@Z of their targets (was: ' + ', '.join(sorted(set(o for a, o, n in lst)))[:400] + ').\n'
    lines = t.split('\n', 1); t = lines[0] + '\n' + note + lines[1]
    open(NEW + '/' + os.path.basename(f), 'w').write(t)
for r in report: print(*r, sep='\t')
