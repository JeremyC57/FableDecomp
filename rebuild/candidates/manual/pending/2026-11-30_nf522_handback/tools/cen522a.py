#!/usr/bin/env python3
"""cen522a.py <T1_STATUS.tsv> <shape521.tsv> <out.tsv>: item 1(a) census on demangled names (llvm-undname).
Per pool line: parse target_self_pdb and binder_spelling into (access, virt/static, return, callconv, scope, name, params, this-cv) and
classify:
  qual_only[+rename]  same scope, return, callconv, params; only access / virtual / static / this-const differ (and maybe the identifier)
  neutral:<flags>     only parameter / return types differ, and every difference is in the code-neutral set after normalisation:
                      ptrref (* <-> &), pointee/param const, long<->int (and unsigned), struct/class/union keyword, enum<->int
  risky:<flags>       as neutral, but also signedness, char<->signed char, void* <-> T*  (the caller's code may change)
  types               a parameter or return type changes class / width (not rename-only)
  scope               scope (class / namespace / template arguments) differs
  name_only           only the identifier differs
  unparsed            llvm-undname could not demangle one side (C names, data)"""
import sys, re, subprocess
st, shp, out = sys.argv[1:4]
rows = [l.rstrip('\n').split('\t') for l in open(st)]
shape = dict(l.rstrip('\n').split('\t')[:2] for l in open(shp) if '\t' in l)
def undname(names):
    p = subprocess.run(['llvm-undname'], input='\n'.join(names) + '\n', capture_output=True, text=True)
    blocks = p.stdout.split('\n\n'); res = {}
    for b in blocks:
        ls = b.strip('\n').split('\n')
        if len(ls) >= 2: res[ls[0]] = ls[1]
    return res
def topsplit(s, sep):
    out, d, cur, i = [], 0, '', 0
    while i < len(s):
        c = s[i]
        if c in '<([': d += 1
        elif c in '>)]': d -= 1
        if d == 0 and s.startswith(sep, i):
            out.append(cur); cur = ''; i += len(sep); continue
        cur += c; i += 1
    out.append(cur); return out
CC = ('__thiscall', '__cdecl', '__fastcall', '__stdcall')
def parse(dm):
    if not dm or dm.startswith('invalid') or 'Invalid' in dm: return None
    s = dm.strip(); acc = ''
    for a in ('public: ', 'protected: ', 'private: '):
        if s.startswith(a): acc = a[:-2]; s = s[len(a):]
    vs = ''
    for v in ('virtual ', 'static '):
        if s.startswith(v): vs = v.strip(); s = s[len(v):]
    if not s.endswith(')') and not s.endswith(') const'): return None
    cv = 'const' if s.endswith(') const') else ''
    if cv: s = s[:-6]
    # find the '(' matching the final ')'
    d = 0; j = None
    for i in range(len(s) - 1, -1, -1):
        if s[i] == ')': d += 1
        elif s[i] == '(':
            d -= 1
            if d == 0: j = i; break
    if j is None: return None
    params = [p.strip() for p in topsplit(s[j + 1:-1], ',')]
    head = s[:j]
    cc = ''; ret = ''; qn = head
    for c in CC:
        k = head.find(' ' + c + ' ')
        if k < 0 and head.startswith(c + ' '): k = -1; cc = c; ret = ''; qn = head[len(c) + 1:]; break
        if k >= 0: cc = c; ret = head[:k].strip(); qn = head[k + len(c) + 2:]; break
    if not cc: return None
    parts = topsplit(qn, '::')
    return dict(acc=acc, vs=vs, cv=cv, cc=cc, ret=ret, scope='::'.join(parts[:-1]), name=parts[-1], params=params)
def norm(t, flags):
    o = t
    t = re.sub(r'\bconst\b', '', t)
    if t != o: flags.add('const')
    if '&' in t: flags.add('ptrref'); t = t.replace('&', '*')
    t2 = re.sub(r'\b(struct|class|union) ', '', t)
    if t2 != t: flags.add('tagkw'); t = t2
    t2 = re.sub(r'\benum [\w:<>]+', 'int', t)
    if t2 != t: flags.add('enum'); t = t2
    t2 = re.sub(r'\bunsigned long\b', 'unsigned int', t); t2 = re.sub(r'(?<!unsigned )\blong\b', 'int', t2)
    if t2 != t: flags.add('long'); t = t2
    return re.sub(r'\s+', ' ', t).strip()
def risky(t, flags):
    t2 = re.sub(r'\bsigned char\b', 'char', t)
    if t2 != t: flags.add('schar'); t = t2
    t2 = re.sub(r'\bunsigned ', '', t)
    if t2 != t: flags.add('sign'); t = t2
    return t
def tdiff(a, b):
    """compare two type lists; return ('same'|'neutral'|'risky'|'types', flags)"""
    if len(a) != len(b): return 'types', {'arity'}
    fl = set(); worst = 'same'
    for x, y in zip(a, b):
        if x == y: continue
        f = set(); nx, ny = norm(x, f), norm(y, f)
        if nx == ny: fl |= f; worst = max(worst, 'neutral', key=('same', 'neutral', 'risky', 'types').index); continue
        rx, ry = risky(nx, f), risky(ny, f)
        if rx == ry: fl |= f; worst = max(worst, 'risky', key=('same', 'neutral', 'risky', 'types').index); continue
        # void* vs T*
        if re.fullmatch(r'void \*', rx) and rx != ry and ry.endswith('*') or re.fullmatch(r'void \*', ry) and rx.endswith('*'):
            fl |= f | {'voidptr'}; worst = max(worst, 'risky', key=('same', 'neutral', 'risky', 'types').index); continue
        return 'types', fl | f | {'type:%s->%s' % (y, x)}
    return worst, fl
names = set()
for r in rows[1:]: names.add(r[2]); names.add(r[4])
dm = undname(sorted(names))
from collections import Counter
C = Counter(); fo = open(out, 'w')
fo.write('order\tshape521\tcensus522\tflags\ttarget_dm\tbinder_dm\n')
for r in rows[1:]:
    o = r[0]; sh = shape.get(o, '?')
    t, b = parse(dm.get(r[2])), parse(dm.get(r[4]))
    flags = set()
    if not t or not b: k = 'unparsed'
    elif t['scope'] != b['scope']: k = 'scope'
    else:
        ren = t['name'] != b['name']
        qd = [x for x in ('acc', 'vs', 'cv') if t[x] != b[x]]
        if t['cc'] != b['cc']: qd.append('cc')
        res, fl = tdiff([t['ret']] + t['params'], [b['ret']] + b['params'])
        flags |= fl
        for x in qd: flags.add('%s:%s->%s' % (x, b[x] or '-', t[x] or '-'))
        if 'cc' in qd: k = 'types'
        elif res == 'same' and not qd: k = 'name_only' if ren else 'identical'
        elif res == 'same': k = 'qual_only' + ('+rename' if ren else '')
        elif res in ('neutral', 'risky'): k = res + ('+qual' if qd else '') + ('+rename' if ren else '')
        else: k = 'types'
    C[(sh, k)] += 1
    fo.write('\t'.join([o, sh, k, ','.join(sorted(flags)), dm.get(r[2], ''), dm.get(r[4], '')]) + '\n')
for (sh, k), n in sorted(C.items()): print(sh, k, n, sep='\t')
