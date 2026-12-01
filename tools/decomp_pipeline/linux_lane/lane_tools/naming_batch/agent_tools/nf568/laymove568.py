#!/usr/bin/env python3
"""laymove568.py <batch> [--plant]: R484-1 layout check, NF568 stand-in for the lost laymove548 (mode: CLANG_MS_RECORD_DUMP).
For every row: clang++ -target i686-pc-windows-msvc -fms-compatibility-version=13.10 -Xclang -fdump-record-layouts-complete on the
HEAD source (orig/rows/<a>.cpp) and the new source (rows/<a>.cpp). Spec = every (class, field) of every class / struct the row's own
text defines (`class X {` / `struct X :` ...) on the HEAD side, with the absolute offset clang prints (base-subobject members are listed
by clang inside the derived record at their absolute offsets, so inherited fields resolve: no NO_FIELD trap). Each spec line is looked
up in the new side's dump of the same class (the same class name; a class move would give a new_class column). Verdict per line:
SAME_OFFSET / MOVED (numbers differ) / NO_RECORD / NO_FIELD. Writes evidence/layout/spec.tsv (address, head file, head class, head field,
new file, new class, new field: laymove548's spec form) and LAYMOVE.tsv (address, head_class, head_field, head_off, new_class,
new_member, new_off, verdict). --plant: also check a planted control (the first spec row's field offset +1 must read MOVED)."""
import sys, os, re, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'; S = os.environ['S']
b = sys.argv[1]; B = W + '/batches/' + b; E = B + '/evidence/layout'; os.makedirs(E, exist_ok=True)
def dump(f):
    cmd = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
           '-fsyntax-only', '-w', '-Wno-address-of-temporary', '-ferror-limit=50', '-Xclang', '-fdump-record-layouts-complete',
           '-I' + R + '/rebuild/include', '-isystem', S + '/wine/vc71/include', f]
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=300)
    recs = {}; cur = None
    for l in r.stdout.splitlines():
        if l.startswith('*** Dumping'): cur = None; continue
        m = re.match(r'^\s*(\d+) \| (?:class|struct|union) (\S+)(?: \(.*\))?$', l)
        if m and cur is None and m.group(1) == '0':
            cur = m.group(2); recs.setdefault(cur, {}); continue
        if cur is None: continue
        m = re.match(r'^\s*(\d+)(?::\d+-\d+)? \|\s+(.*\S)\s*$', l)
        if m:
            fld = m.group(2).split()[-1]
            if fld.startswith('(') or fld.endswith(')'): continue
            recs[cur].setdefault(fld, int(m.group(1)))
    errs = [l for l in r.stderr.splitlines() if ' error' in l]
    return recs, errs
spec = []; lay = []; summ = []
for a in open(B + '/rows.txt').read().split():
    hf, nf_ = B + '/orig/rows/%s.cpp' % a, B + '/rows/%s.cpp' % a
    text = open(hf, encoding='utf-8', errors='replace').read()
    own = set(re.findall(r'^\s*(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{', text, re.M))
    h, he = dump(hf); n, ne = dump(nf_)
    c = {}
    for k in sorted(own):
        hk = [x for x in h if x == k or x.endswith('::' + k)]
        if not hk: lay.append('%s\t%s\t-\t-\t%s\t-\t-\tNO_RECORD' % (a, k, k)); c['NO_RECORD'] = c.get('NO_RECORD', 0) + 1; continue
        for fld, off in sorted(h[hk[0]].items(), key=lambda x: x[1]):
            spec.append('\t'.join([a, hf, hk[0], fld, nf_, hk[0], fld]))
            nk = n.get(hk[0])
            if nk is None: v, no = 'NO_RECORD', '-'
            elif fld not in nk: v, no = 'NO_FIELD', '-'
            else: no = nk[fld]; v = 'SAME_OFFSET' if no == off else 'MOVED'
            lay.append('%s\t%s\t%s\t%d\t%s\t%s\t%s\t%s' % (a, hk[0], fld, off, hk[0], fld, no, v)); c[v] = c.get(v, 0) + 1
    summ.append('%s\t%s\terrs H=%d N=%d' % (a, ' '.join('%s=%d' % kv for kv in sorted(c.items())) or 'NO_SPEC', len(he), len(ne)))
open(E + '/spec.tsv', 'w').write('\n'.join(spec) + '\n')
open(E + '/LAYMOVE.tsv', 'w').write('address\thead_class\thead_field\thead_off\tnew_class\tnew_member\tnew_off\tverdict\n' + '\n'.join(lay) + '\n')
open(E + '/SUMMARY.tsv', 'w').write('# mode CLANG_MS_RECORD_DUMP (laymove568.py)\n' + '\n'.join(summ) + '\n'); print('\n'.join(summ))
if '--plant' in sys.argv and lay:
    x = [l for l in lay if l.endswith('SAME_OFFSET')][0].split('\t'); planted = int(x[6]) + 1
    print('PLANT', x[0], x[1], x[2], 'head', x[3], 'new(planted)', planted, '->', 'MOVED' if planted != int(x[3]) else 'SAME_OFFSET (vacuous!)')
