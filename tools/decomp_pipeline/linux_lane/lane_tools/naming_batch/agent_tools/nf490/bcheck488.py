#!/usr/bin/env python3
"""bcheck488.py gen|cmp (NF488: bcheck484 + an access label before the declaration on the same line) <addr...>: step 3 of NF484 (the 14 (b) rows: no engine header for the class or its primary bases). A census
classification, never a landing (no locks; census compiles). gen: work/bcheck/<a>.cpp = the HEAD source with `virtual ` added to the
self's declaration in the row's own derived local model (the T2 `virtual` form), plus a clang -fsyntax-only check. cmp (after the VC7.1
compiles, run by bcheck484.sh): HEAD v new object: COMDAT sections keyed by first external symbol; any new / dropped / changed ??_7 /
??_G / ??_E COMDAT, any other section-set change, and the self DEF (QAE -> UAE) -> work/bcheck/RESULT.tsv."""
import sys, os, re, subprocess, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'; S = str(nf.S); D = A + '/work/bcheck'
pool = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + '/input/SELF_FLIP_POOL.tsv')}
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled', '-isystem', S + '/wine/vc71/include']
def bal(t, i):
    d = 0
    for j in range(i, len(t)):
        if t[j] == '{': d += 1
        elif t[j] == '}':
            d -= 1
            if d == 0: return j
    return -1
mode, addrs = sys.argv[1], sys.argv[2:]
if mode == 'gen':
    for a in addrs:
        old = pool[a][1]; m = re.match(r'\?(\w+)@(\w+)@', old); M, leaf = m.group(1), m.group(2)
        s = open(nf.src_of(a), encoding='utf-8').read()
        hm = re.search(r'^[ \t]*(?:class|struct) %s\b[^;{]*\{' % re.escape(leaf), s, re.M)
        if not hm: print(a, 'NO_MODEL'); continue
        e = bal(s, hm.end() - 1); body = s[hm.end():e]
        dm = re.search(r'^([ \t]*(?:(?:public|private|protected)\s*:\s*)?)((?!virtual)[^\n;{}():]*\b%s\s*\([^;{}]*\)\s*(const)?\s*;)' % re.escape(M), body, re.M)
        if not dm: print(a, 'NO_DECL'); continue
        nb = body[:dm.start(2)] + 'virtual ' + body[dm.start(2):]
        t = s[:hm.end()] + nb + s[e:]
        open(D + '/%s.cpp' % a, 'w', encoding='utf-8').write(t)
        p = subprocess.run(CL + [D + '/%s.cpp' % a], capture_output=True, text=True, timeout=300)
        er = [l for l in p.stderr.splitlines() if ' error: ' in l]
        print(a, 'GEN', 'clang PASS' if not er else 'clang FAIL ' + er[0][-160:], '|', dm.group(2).strip()[:100])
else:
    out = open(D + '/RESULT.tsv', 'w'); out.write('address\tverdict\tself_def\tcomdat_delta\tother\n')
    def load(o):
        secs, sl = nf.coff(o); first = {}
        for i, nm, v, sec, t, scl in sl:
            if scl == 2 and sec > 0 and sec not in first: first[sec] = nm
        keys = {}
        for k, x in enumerate(secs, 1):
            if x['name'].startswith('.debug'): continue
            kk = first.get(k, x['name']) if x['ch'] & 0x1000 else x['name']
            keys.setdefault(kk, []).append((x['data'], len(x['rel'])))
        return keys, {s[4:] for s in nf.ext_syms(o) if s.startswith('DEF ')}
    for a in addrs:
        oh = glob.glob(A + '/work/g/%s_BH/%s.obj' % (a, a)); on = glob.glob(A + '/work/g/%s_BN/%s.obj' % (a, a))
        if not oh or not on: out.write('%s\tNO_OBJ\t\t\t\n' % a); continue
        kh, dh = load(oh[0]); kn, dn = load(on[0])
        old, new = pool[a][1], pool[a][2]
        sd = ('%s->%s' % ('old' if old in dh else '-', 'new' if new in dn else ('old' if old in dn else '-')))
        vt = [k for k in set(kh) | set(kn) if re.match(r'\?\?_[7GE]', k) and kh.get(k) != kn.get(k)]
        oth = [k for k in set(kh) | set(kn) if not re.match(r'\?\?_[7GE]', k) and k not in (old, new) and (k in kh) != (k in kn)]
        v = 'HOLD_NEW_COMDAT' if vt or oth else ('NO_VTABLE_COMDAT' if sd == 'old->new' else 'SELF_NOT_FLIPPED')
        out.write('%s\t%s\t%s\t%s\t%s\n' % (a, v, sd, ';'.join(sorted('%s%s' % ('+' if k not in kh else ('-' if k not in kn else '~'), k) for k in vt)), ';'.join(sorted(oth))[:300]))
        print(a, v, sd, vt[:3], oth[:3])
