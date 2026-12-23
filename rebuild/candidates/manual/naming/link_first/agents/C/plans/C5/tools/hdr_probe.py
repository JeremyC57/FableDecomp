#!/usr/bin/env python3
"""hdr_probe.py [--overlay DIR] [CLASS...]: what table do the shared headers make? Per class one unit: the opt-in macros, the header, and a class T derived from it
with an out-of-line destructor (its table = the class's own but for the destructor slot). Compared with retail slot by slot by grade.check. Writes tmp/HDRPROBE.tsv."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fix_row as F, grade, slottab as ST
T = ST.T; ov = sys.argv[sys.argv.index('--overlay') + 1] if '--overlay' in sys.argv else ''
mac = {}
if ov:                                                       # classes whose block gives them a switch of their own
    for l in open(ov + '/MACROS.tsv'): c, h, m = l.rstrip('\n').split('\t'); mac[c] = (h, m.replace(' ', '\n#define '))
tabs = {}
for r in ST.TAB:
    c, b = ST.pdbclass(r['table'])
    if r['table'].count('@@6B') and re.search(r'@@6B@$', r['table']) or c not in tabs: tabs[c] = r['table']
USE = {}
def preludes(h, extra):
    """how landed rows open this header: their text up to its include line, shortest first (tmp/USE.tsv: header, row file)"""
    if not USE:
        for l in open(T + '/USE.tsv'): a, b = l.rstrip('\n').split('\t'); USE.setdefault(a, []).append(b)
    out = []
    for f in USE.get(h, []):
        x = open(ST.W + '/' + f, errors='replace').read(); i = x.find('#include "%s"' % h)
        L = [l for l in x[:i].split('\n') if re.match(r'\s*#\s*(define|undef|ifdef|ifndef|endif|else|if|include)\b', l)]
        out.append((len(L), '\n'.join(L)))
    out = sorted(set(out)); d = []; seen = set()
    want = extra.replace('#define', '').split()
    for n, x in sorted(out, key=lambda q: -sum(w in q[1] for w in want) * 100 + q[0]):
        if x not in seen: seen.add(x); d.append(x)
    return d[:6]
def run(c, t):
    r = run1(c, t)
    if r[0] != 'NO COMPILE': return r
    h, m = mac.get(c) or F.hdrs()[c]
    for p in preludes(h, m):
        q = run1(c, t, p + '\n')
        if q[0] in ('RIGHT', 'WRONG'): return q[0], q[1] + ('' if q[0] == 'WRONG' else 'with the switches of a landed row')
    return r
def run1(c, t, pl='', ctor=False):
    h, m = mac.get(c) or F.hdrs()[c]; pre = 'NParticleEngine::' if c.startswith('NParticleEngine::') else ''; q = c
    src = pl + ''.join('#ifndef %s\n#define %s\n#endif\n' % (x, x) for x in m.split('\n#define ') if x) + '#include "%s"\nstruct T_probe : %s { virtual ~T_probe(); };\nT_probe::~T_probe() { }\n' % (h, q)
    if ctor: src = src.split('struct T_probe')[0] + 'struct T_probe : %s { T_probe(); virtual void zz(); };\nT_probe::T_probe() { }\n' % q
    os.makedirs(T + '/hp', exist_ok=True); f = T + '/hp/p.cpp'; open(f, 'w').write(src); o = T + '/hp/p.obj'
    if os.path.exists(o): os.remove(o)
    v = 'Z:' + os.environ['FABLE_VC71']; e = dict(os.environ, INCLUDE=';'.join((['Z:' + ov] if ov else []) + ['Z:' + ST.W + '/rebuild/include', v + '/include']))
    try: p = subprocess.run(['nice', '-n', '15', os.environ.get('WINE', 'wine'), os.environ['FABLE_VC71'] + '/bin/cl.exe', '/nologo', '/c', '/O2', '/Oy', '/W0', '/GR', '/GX', '/FoZ:' + o, 'Z:' + f], stdout=open(T + '/hp/p.out', 'w'), stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env=e, timeout=12)
    except subprocess.TimeoutExpired: return 'TIMEOUT', ''
    if not os.path.exists(o): return 'NO COMPILE', next((l[-200:] for l in open(T + '/hp/p.out', errors='replace').read().splitlines() if 'error' in l), '')
    tb = grade.tables(open(o, 'rb').read()); sy = tb.get('??_7T_probe@@6B' + t.split('@@6B')[1]) or tb.get('??_7T_probe@@6B@') or next((v for k, v in sorted(tb.items()) if k.startswith('??_7T_probe@@6BCBankFile')), None)
    if not sy and 'zz()' not in src:                          # destructors that vanish: a constructor keeps the table
        return run1(c, t, pl, True)
    if sy and 'zz()' in src: sy = sy[:-1]
    if not sy: return 'NO TABLE', ''
    v, ln = grade.check(t, sy); bad = [x for x in ln if ' BAD' in x and '_probe@@' not in x and 'slot 0 BAD: ??_' not in x]
    return ('RIGHT' if not bad else 'WRONG'), ' ;; '.join(x.strip()[:400] for x in bad)
if __name__ == '__main__':
    A = [x for x in sys.argv[1:] if not x.startswith('-') and x != ov]; L = []
    done = {l.split('\t')[0]: tuple(l.rstrip('\n').split('\t')) for l in open(T + '/hp/done.tsv')} if os.path.exists(T + '/hp/done.tsv') and not A and not ov else {}
    skip = set(open(T + '/hp/ovdone.txt').read().split()) if ov and os.path.exists(T + '/hp/ovdone.txt') else set()
    for c in (A or sorted(set(tabs) & set(mac) if ov else set(tabs) & set(F.hdrs()))):
        if c in done: L.append(done[c]); continue
        r = run(c, tabs[c]); L.append((c, F.hdrs().get(c, ('', ''))[0], *r)); print(c, *[x[:9000 if '--full' in sys.argv else 300] for x in r]) if r[0] != 'RIGHT' or A else None
        if not A and not ov: open(T + '/hp/done.tsv', 'a').write('\t'.join((c, F.hdrs().get(c, ('', ''))[0], *r)) + '\n')
    import collections; print(collections.Counter(x[2] for x in L))
    if ov and not A:
        import json; fo = {}
        for c, h, s_, d in L:
            n = set(re.findall(r'(?:pdb |BAD: )\?(\w+)@', d)) | ({'~'} if '??1' in d else set())
            if s_ == 'WRONG' and n: fo[c] = sorted(n)
        json.dump(fo, open(T + '/force_new.json', 'w'))
    if not A: open(T + '/HDRPROBE%s.tsv' % ('_OV' if ov else ''), 'w').write(''.join('\t'.join(x) + '\n' for x in L))
