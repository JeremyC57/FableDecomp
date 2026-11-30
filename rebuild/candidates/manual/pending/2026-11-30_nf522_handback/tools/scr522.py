#!/usr/bin/env python3
"""scr522.py <T1_full.tsv> <cen_a.tsv> <out.tsv>: HEAD text screen of every pool line (run from the repo root, read only).
Per line: binder source; binder identifier count in it (stale = no source or 0); table line (binder spelling, target, binder);
target class -> engine header (namespaces joined by '_', template args dropped, outer class for nested classes); the row includes it
directly / transitively; the header declares the member name inside the class, and with which state under the row's own #defines
(decl = declaration only, inline = body in the header, optin = only under a macro the row does not define); a local class/struct model
of the binder or target class in the row; T3 col 2/3 hits (binder / target); lock; open claims; HP27 stay-off."""
import sys, os, re, glob
S = os.environ['S']; st, cen, out = sys.argv[1:4]
HP27 = {'0043b570','00442d50','00442e60','00443840','00443930','004446e0','004448a0','0064d3da','006542a4','0043fcf0','00444d90','00444dd0','00444e10','00444e50'}
ENG = 'rebuild/include/engine/'
tab = set()
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) == 3: tab.add((q[0], q[1].lower(), q[2].lower()))
t3 = []
for i, l in enumerate(open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv')):
    if i == 0: continue
    q = l.rstrip('\n').split('\t'); t3.append((i + 1, ((q[1] if len(q) > 1 else '') + ' ' + (q[2] if len(q) > 2 else '')).lower()))
claims = [l.lower() for l in list(open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'))[1:]
          if l.split('\t')[4:5] and l.split('\t')[4] not in ('done', 'released') and 'NF522' not in l]
dm = {}
for l in list(open(cen))[1:]:
    q = l.rstrip('\n').split('\t'); dm[q[0]] = (q[2], q[4], q[5])
def src(a):
    return sorted(set(glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp') + glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a.upper()}.cpp')))
def topsplit(s, sep):
    out, d, cur, i = [], 0, '', 0
    while i < len(s):
        c = s[i]
        if c in '<([': d += 1
        elif c in '>)]': d -= 1
        if d == 0 and s.startswith(sep, i): out.append(cur); cur = ''; i += len(sep); continue
        cur += c; i += 1
    out.append(cur); return out
def qualname(d):
    """scope parts and name from a demangled function: the text before the top-level '(' after the calling convention"""
    if not d or 'Invalid' in d: return None
    s = re.sub(r'\) const$', ')', d.strip())
    dd = 0; j = None
    for i in range(len(s) - 1, -1, -1):
        if s[i] == ')': dd += 1
        elif s[i] == '(':
            dd -= 1
            if dd == 0: j = i; break
    if j is None: return None
    head = s[:j]
    m = re.search(r'__(thiscall|cdecl|fastcall|stdcall) ', head)
    if not m: return None
    parts = topsplit(head[m.end():], '::')
    return [re.sub(r'<.*', '', p) for p in parts[:-1]], parts[-1]
def header_for(scope):
    if not scope or scope[0] == 'std': return None
    for k in range(len(scope), 0, -1):
        for cand in ('_'.join(scope[:k]), scope[k - 1]):
            if os.path.exists(ENG + cand + '.h'): return cand + '.h'
    return None
inc_cache = {}
def engine_includes(path):
    if path in inc_cache: return inc_cache[path]
    try: t = open(path, encoding='utf-8', errors='replace').read()
    except OSError: t = ''
    r = set(re.findall(r'#include\s+"engine/([^"]+)"', t)); inc_cache[path] = r; return r
def closure(direct):
    seen = set(); todo = list(direct)
    while todo:
        h = todo.pop()
        if h in seen: continue
        seen.add(h); todo += list(engine_includes(ENG + h))
    return seen
def cond_eval(expr, defs):
    e = re.sub(r'defined\s*\(\s*(\w+)\s*\)', lambda m: ' 1 ' if m.group(1) in defs else ' 0 ', expr)
    e = re.sub(r'defined\s+(\w+)', lambda m: ' 1 ' if m.group(1) in defs else ' 0 ', e)
    e = re.sub(r'//.*', '', e).replace('&&', ' and ').replace('||', ' or ')
    e = re.sub(r'!(?!=)', ' not ', e)
    e = re.sub(r'\b[A-Za-z_]\w*\b', lambda m: m.group(0) if m.group(0) in ('and', 'or', 'not') else '0', e)
    try: return bool(eval(e, {}, {}))
    except Exception: return False
def member_state(hpath, klass, name, defs):
    """'decl' / 'inline' (active under defs), 'optin:<macros>' (only under macros the row lacks), '-' (not found)"""
    try: lines = open(hpath, encoding='utf-8', errors='replace').read().split('\n')
    except OSError: return '-'
    if name.startswith('~'): pat = re.compile(r'~\s*' + re.escape(klass) + r'\s*\(')
    elif name == klass: pat = re.compile(r'(?<![~\w])' + re.escape(klass) + r'\s*\(')
    elif name.startswith('operator'): pat = re.compile(re.escape(name) + r'\s*\(')
    else: pat = re.compile(r'\b' + re.escape(name) + r'\s*\(')
    stack = []  # (active_this, taken, macros)
    inclass = False; found = []
    for i, l in enumerate(lines):
        s = l.strip()
        m = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', s)
        if m:
            k, rest = m.group(1), m.group(2)
            mac = set(re.findall(r'\b(FABLE_\w+)', rest))
            if k == 'ifdef': v = rest.split()[0] in defs if rest.split() else False; stack.append([v, v, mac])
            elif k == 'ifndef': v = rest.split()[0] not in defs if rest.split() else True; stack.append([v, v, mac])
            elif k == 'if': v = cond_eval(rest, defs); stack.append([v, v, mac])
            elif k == 'elif' and stack:
                v = (not stack[-1][1]) and cond_eval(rest, defs); stack[-1][0] = v; stack[-1][1] |= v; stack[-1][2] |= mac
            elif k == 'else' and stack: stack[-1][0] = not stack[-1][1]; stack[-1][1] = True
            elif k == 'endif' and stack: stack.pop()
            continue
        if re.match(r'(class|struct)\s+' + re.escape(klass) + r'\b(?!\s*;)', s): inclass = True; continue
        if inclass and re.match(r'^};', l): inclass = False; continue
        if inclass and pat.search(l) and not s.startswith('//'):
            active = all(x[0] for x in stack)
            tail = ' '.join(lines[i:i + 4])
            k2 = tail.find(')')
            rest = tail[k2:] if k2 >= 0 else tail
            kind = 'inline' if re.match(r'\)[^;{]*\{', rest) else 'decl'
            macs = set().union(*[x[2] for x in stack]) if stack else set()
            found.append((active, kind, macs))
    if not found: return '-'
    act = [f for f in found if f[0]]
    if act: return 'decl' if any(f[1] == 'decl' for f in act) else 'inline'
    ms = sorted(set().union(*[f[2] for f in found]) - {m for m in set().union(*[f[2] for f in found]) if m.endswith('_H')})
    return 'optin:' + '|'.join(ms)
def ident_of(sp, d):
    q = qualname(d)
    if q:
        sc, nm = q
        nm = re.sub(r'<.*', '', nm)
        if nm.startswith('~') or (sc and nm == sc[-1]) or nm.startswith('operator') or nm.startswith('`'): return sc[-1] if sc else None
        return nm
    m = re.match(r'[_@]?([A-Za-z_]\w*?)(@\d+)?$', sp)
    return m.group(1) if m else None
fo = open(out, 'w')
cols = ['order', 'target', 'binder', 'nsrc', 'table', 'bid', 'stale', 'tclass', 'thdr', 'inc', 'member', 'local', 't3b', 't3t', 'lock', 'claim', 'hp27', 'src']
fo.write('\t'.join(cols) + '\n')
for l in list(open(st))[1:]:
    q = l.rstrip('\n').split('\t'); o = q[0]
    tgt, tself, b, bsp = q[1].lower(), q[2], q[3].lower(), q[4]
    c522, tdm, bdm = dm.get(o, ('', '', ''))
    f = src(b); body = open(f[0], encoding='utf-8', errors='replace').read() if f else ''
    idn = ident_of(bsp, bdm)
    code = re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', '', body, flags=re.S))
    bid = code.count(idn) if idn and code else 0
    intab = (bsp, tgt, b) in tab
    stale = 'nosrc' if not f else ('stale:id' if bid == 0 else ('stale:table' if not intab else '-'))
    tq = qualname(tdm); bq = qualname(bdm)
    tsc = tq[0] if tq else []
    th = header_for(tsc) if tsc else None
    direct = set(re.findall(r'#include\s+"engine/([^"]+)"', body))
    inc = '-'
    if th: inc = 'direct' if th in direct else ('trans' if th in closure(direct) else 'no')
    defs = set(re.findall(r'#\s*define\s+(\w+)', body))
    mem = '-'
    if th and tq: mem = member_state(ENG + th, tsc[-1], tq[1], defs)
    local = []
    for k in {(tsc[-1] if tsc else None), (bq[0][-1] if bq and bq[0] else None)} - {None}:
        if re.search(r'\b(struct|class)\s+' + re.escape(k) + r'\b\s*[:{]', body): local.append(k)
    t3b = ','.join(str(n) for n, s in t3 if '0x' + b in s); t3t = ','.join(str(n) for n, s in t3 if '0x' + tgt in s)
    lk = ''
    p = f'{S}/w22/nflocks/{b}/owner'
    if os.path.exists(p): lk = open(p).read().strip()
    ch = [x for x in (b, tgt) if any('0x' + x in s for s in claims)]
    hp = [x for x in (b, tgt) if x in HP27]
    fo.write('\t'.join([o, tgt, b, str(len(f)), 'T' if (bsp, tgt, b) in tab else '-', str(bid), stale, '::'.join(tsc) or '-', th or '-', inc, mem,
                        ','.join(sorted(local)) or '-', t3b or '-', t3t or '-', lk or '-', ','.join(ch) or '-', ','.join(hp) or '-',
                        f[0] if f else '-']) + '\n')
