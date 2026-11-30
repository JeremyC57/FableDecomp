#!/usr/bin/env python3
"""deflink506.py (NF506: deflink505 + Option S thin batch rows: a batch row whose NEW text #includes an owner TU stands for that TU on the
new side, so the owner's own object is linked on the HEAD side only; DL_EXT_DEF=1 also adds every tcensus / census object that DEFINES
a DL_WATCH symbol). deflink505.py <b> [<extra addr>...]: RHP8-6 definer-link inputs for a self-respell batch (NF506). The set = every batch row's object
(HEAD: work/wd_<b>h, new: work/wd_<b>n) plus, unchanged on both sides, the compiled object of every landed row that names a new self's
member (the batch census work/rs_<b>/REFS.tsv hits of the NEW spellings outside the batch, any census object on disk) and any extra
address given. One object per TU: a thin row (#includes a compiled file) is replaced by its owner. Writes work/deflink_<b>.args (the
deflink504.sh argument list: watch regex, planted object, HEAD objects -- NEW objects) and evidence/deflink_expect.txt (R504-8: the
planted object's strong definitions, stated before the run)."""
import sys, os, re, glob, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b = sys.argv[1]; B = W + '/batches/' + b; extra = sys.argv[2:]
rows = open(B + '/rows.txt').read().split()
sren = [l.rstrip('\n').split('\t') for l in open(B + '/selfren.tsv') if l.strip()]
new = {x[2] for x in sren}
hits = set(extra)
p = W + '/work/rs_%s/REFS.tsv' % b
if os.path.exists(p):
    for l in open(p).read().splitlines()[1:]:
        f = l.split('\t')
        if f[0] in new and len(f) > 2: hits |= {a for a in f[2].split(',') if a and a not in rows}
def owner(a):
    s = nf.src_of(a); t = open(s, encoding='utf-8', errors='replace').read() if s and os.path.exists(s) else ''
    m = re.search(r'#\s*include\s*"(?:\.\./)+src/compiled/([^"]+)"', re.sub(r'//[^\n]*', '', t))
    if not m: return a
    return SRC2A.get(m.group(1), a)
_ps = open('/home/user/FableDecomp/rebuild/build_candidates.ps1', encoding='utf-8-sig', errors='replace').read(); SRC2A = {}
for _blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", _ps, re.S):
    _kv = dict(re.findall(r"(\w+) = '([^']*)'", _blk))
    if _kv.get('Source') and _kv.get('Address'): SRC2A.setdefault(_kv['Source'], _kv['Address'].lower())
def anyobj(a):
    for g in ('%s/work/rs_*/wd/%s/%s/%s/%s.obj', '%s/work/tc_*/wd/%s/%s/%s/%s.obj', '%s/work/wd_*/%s/%s/%s/%s.obj'):
        x = sorted(glob.glob(g % (W, a[:2], a[2:4], a, a)))
        if x: return x[0]
    return None
hobj = [glob.glob('%s/work/wd_%sh/*/*/%s/%s.obj' % (W, b, a, a)) for a in rows]
nobj = [glob.glob('%s/work/wd_%sn/*/*/%s/%s.obj' % (W, b, a, a)) for a in rows]
missing = [a for a, h, n in zip(rows, hobj, nobj) if not h or not n]
ext, unread = [], []
for a in sorted({owner(x) for x in hits} - set(rows)):
    o = anyobj(a); (ext.append(o) if o else unread.append(a))
cls = sorted({re.sub(r'^\?[^@]+@', '', s.split('@@')[0]).split('@')[0] for s in new})
watch = os.environ.get('DL_WATCH') or '|'.join(re.escape(c) for c in cls) or 'NONE'
plant = nobj[0][0] if nobj and nobj[0] else ''
exp = subprocess.run(['python3', W + '/tools/strongdefs505.py', plant], capture_output=True, text=True).stdout if plant else 'no planted object\n'
open(B + '/evidence/deflink_expect.txt', 'w').write('planted copy: %s (row %s)\nexpected added duplicates (its strong non-COMDAT external definitions, R504-8): %s' % (os.path.basename(plant), rows[0] if rows else '-', exp))
thin_own = set()
for a in rows:
    t = open(B + '/rows/%s.cpp' % a, encoding='utf-8', errors='replace').read()
    m = re.search(r'#\s*include\s*"(?:\.\./)+src/compiled/([^"]+)"', re.sub(r'//[^\n]*', '', t))
    if m and m.group(1) in SRC2A: thin_own.add(SRC2A[m.group(1)])
for a in sorted(thin_own - set(rows)):
    o = anyobj(a)
    if o and o not in ext: ext.append(o)
ownobj = {anyobj(a) for a in thin_own}
args = [watch, plant] + [h[0] for h in hobj if h] + ext + ['--'] + [n[0] for n in nobj if n] + [e for e in ext if e not in ownobj]
print('thin owners (HEAD side only):', sorted(thin_own))
open(W + '/work/deflink_%s.args' % b, 'w').write('\n'.join(args) + '\n')
print('deflink505', b, 'rows', len(rows), 'missing', missing, 'definer objects', len(ext), 'unread', unread, 'expected', exp.split('\n')[0])
