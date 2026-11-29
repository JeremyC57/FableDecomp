#!/usr/bin/env python3
"""layout490.py <newdir> <selfren.tsv|-> <addr...>: the R484-1 layout condition, FIELD-WISE (NF490; layout488 compared whole dumps, which
false-DIFFs a shrunk leading pad or a dropped stand-in vptr member). The class Q is qualified from the row's OLD self (selfren.tsv col 2,
or the pool when '-'). clang MS-ABI record layout of Q in the HEAD source v <newdir>/<addr>.cpp:
  - every named field (inherited ones included, keyed by base path + name) at the same offset, none added, none dropped;
  - every base subobject (keyed by path) at the same offset; sizeof equal;
  - pad-like fields (_pad*, pad*, m_pad*, unk*, gap*) and stand-in vptr members (__vftable, _vptr, vtbl, vfptr, VTable ...) are exempt
    (they may shrink / go: the vfptr takes their bytes), and a NEW vfptr is allowed.
Verdict SAME_FIELDS / FIELD_MOVED / NO_DUMP -> <newdir>/LAYOUT490.tsv, dumps in <newdir>/layout490_<addr>.txt."""
import sys, os, re, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
A = str(nf.A); R = '/home/user/FableDecomp'; S = str(nf.S)
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled',
      '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
PAD = re.compile(r'^_*(m_)?(pad|unk|gap|padding|_padding_|reserved|filler)\w*$', re.I)
VPT = re.compile(r'^_*(m_)?(vftable|vptr|vtbl|vfptr|vtable|vft|pvtbl)_?$', re.I)
def qual(m):
    body = m[1:].split('@@')[0].split('@'); return '::'.join(reversed(body[1:]))
def dump(src, q, tag, a, d):
    t = open(src, encoding='utf-8').read() + '\ntypedef char z490_layout_probe[sizeof(%s)];\n' % q
    p = os.path.join(d, '_lay490_%s_%s.cpp' % (a, tag)); open(p, 'w', encoding='utf-8').write(t)
    r = subprocess.run(CL + ['-I' + os.path.dirname(str(nf.src_of(a))), p], capture_output=True, text=True, timeout=300)
    os.replace(p, p + '.txt')
    for b in r.stdout.split('*** Dumping AST Record Layout')[1:]:
        ls = b.strip('\n').splitlines()
        if ls and re.match(r'\s*0 \| (class|struct) %s( \(empty\))?$' % re.escape(q), ls[0]):
            end = next((i for i, l in enumerate(ls) if l.strip() == ''), len(ls))
            return ls[:end], [l for l in r.stderr.splitlines() if ' error: ' in l]
    return None, [l for l in r.stderr.splitlines() if ' error: ' in l]
def parse(ls):
    fields, bases, size, vfp = {}, {}, None, []
    stack = []
    for l in ls[1:]:
        ms = re.search(r'\[sizeof=(\d+)', l)
        if ms: size = int(ms.group(1)); continue
        m = re.match(r'\s*(\d+)(?::\d+-\d+)? \|( +)(.*)$', l)
        if not m: continue
        off, depth, what = int(m.group(1)), (len(m.group(2)) - 1) // 2, m.group(3).strip()
        stack = stack[:depth - 1]
        mb = re.match(r'(?:class|struct) (.+?) \((?:primary |non-virtual |virtual )?base\)( \(empty\))?$', what)
        if mb: stack.append(mb.group(1)); bases['/'.join(stack)] = off; continue
        if 'vftable pointer' in what or 'vfptr' in what or 'vbtable pointer' in what: vfp.append(('/'.join(stack), off)); continue
        mf = re.search(r'(\w+)(\s*\[\d+\])?$', what)
        if not mf: continue
        nm = mf.group(1)
        if depth - 1 > len(stack): continue   # a member of a by-value member record (its own layout): the member itself is keyed
        key = '/'.join(stack + [nm])
        fields[key] = (off, nm)
    return fields, bases, size, vfp
nd, sr, addrs = sys.argv[1], sys.argv[2], sys.argv[3:]
old = {}
if sr != '-':
    for l in open(sr):
        f = l.rstrip('\n').split('\t')
        if len(f) > 1: old[f[0]] = f[1]
else:
    for l in open(A + '/input/SELF_FLIP_POOL.tsv'):
        f = l.rstrip('\n').split('\t'); old[f[0]] = f[1]
res = []
for a in addrs:
    q = qual(old[a]); h, he = dump(str(nf.src_of(a)), q, 'head', a, nd); n, ne = dump(os.path.join(nd, a + '.cpp'), q, 'new', a, nd)
    if h is None or n is None:
        v, why = 'NO_DUMP', 'head %s / new %s' % (he[:1] or 'ok', ne[:1] or 'ok')
    else:
        hf, hb, hs, hv = parse(h); nf_, nb, ns_, nv = parse(n); why = []
        for k, (o, nm) in hf.items():
            if PAD.match(nm) or VPT.match(nm): continue
            if k not in nf_: why.append('dropped %s@%d' % (k, o))
            elif nf_[k][0] != o: why.append('moved %s %d->%d' % (k, o, nf_[k][0]))
        for k, (o, nm) in nf_.items():
            if k not in hf and not (PAD.match(nm) or VPT.match(nm)): why.append('added %s@%d' % (k, o))
        for k, o in hb.items():
            if k in nb and nb[k] != o: why.append('base moved %s %d->%d' % (k, o, nb[k]))
            if k not in nb: why.append('base dropped %s' % k)
        for k in nb:
            if k not in hb: why.append('base added %s@%d' % (k, nb[k]))
        if hs != ns_: why.append('sizeof %s->%s' % (hs, ns_))
        v = 'FIELD_MOVED' if why else 'SAME_FIELDS'
        why = '; '.join(why) or 'every named field / base at its HEAD offset, sizeof %s; vfptr %s -> %s' % (hs, hv or '-', nv or '-')
    open(os.path.join(nd, 'layout490_%s.txt' % a), 'w').write('Q %s\nverdict %s: %s\n--- HEAD\n%s\n--- NEW\n%s\n' % (q, v, why, '\n'.join(h or he), '\n'.join(n or ne)))
    res.append('%s\t%s\t%s\t%s' % (a, q, v, why)); print(res[-1][:300], flush=True)
open(os.path.join(nd, 'LAYOUT490.tsv'), 'w').write('address\tclass\tverdict\tdetail\n' + '\n'.join(res) + '\n')
