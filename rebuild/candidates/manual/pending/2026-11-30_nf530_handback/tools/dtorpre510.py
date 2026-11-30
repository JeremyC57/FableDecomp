#!/usr/bin/env python3
"""dtorpre510.py (NF510 item 2b, file reads only, no compile): the destructor-letter prescreen. Universe: every landed row whose tracker self
(work/trk_base0/rec.json self_leaf) is a non-virtual `??1X@@QAE@XZ` while X has its own RTTI vftable (rebuild/manifest/rtti-vtables-full.tsv,
class == X) or whose pdb_spelling is `??1X@@UAE@XZ`, plus the held DT rows named on the command line. Per class: sub-shape (D-e: a landed
`??_GX` row whose own text DEFINES `X::~X` too; missing-slots: retail slot count of X's vftable > the `virtual` declarations of X in the dtor
row's text; else other), the namers of the old `??1` (reloc_bindings witnesses of the old spelling + row sources outside the class's rows whose
text calls `~X(` / `X::~X` qualified or deletes through the class: a text census, uncompiled), every stand-in `??_7X` emitter (reloc_bindings
witnesses of `??_7X@@6B@` + rows whose text defines `X::X(` or `X::~X(`), and whether rebuild/include declares the class (header-lane unit).
Writes PRESCREEN_DTOR.tsv sorted by blocker count."""
import json, re, os, sys, csv, collections, glob
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
rec = json.load(open(W + '/work/trk_base0/rec.json'))
extra = [a.lower() for a in sys.argv[1:]]
vt = collections.defaultdict(lambda: collections.defaultdict(int))
for r in csv.DictReader(open(R + '/rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    vt[r['class']][r['vtable_va']] += 1
tab = [l.rstrip('\n').split('\t') for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8') if l.strip()]
src = {}
for a, x in rec.items():
    if x.get('landed') == 'y' and x.get('source'): src[a] = x['source']
def text(a):
    try: return re.sub(r'//[^\n]*', '', open(R + '/rebuild/src/compiled/' + src[a], encoding='utf-8', errors='replace').read())
    except Exception: return ''
cand = {}
for a, x in rec.items():
    s = x.get('self_leaf') or ''; p = x.get('pdb_spelling') or ''
    m = re.fullmatch(r'\?\?1([A-Za-z_]\w*)@@QAE@XZ', s)
    if not m or x.get('landed') != 'y': continue
    if m.group(1) in vt or p == '??1%s@@UAE@XZ' % m.group(1) or a in extra: cand[a] = m.group(1)
for a in extra:
    x = rec.get(a, {}); m = re.fullmatch(r'\?\?1([A-Za-z_]\w*)@@[QU]AE@XZ', x.get('self_leaf') or '')
    if m: cand[a] = m.group(1)
alltext = {a: None for a in src}
def T(a):
    if alltext[a] is None: alltext[a] = text(a)
    return alltext[a]
hdr = {}
for f in glob.glob(R + '/rebuild/include/**/*.h', recursive=True):
    t = open(f, encoding='utf-8', errors='replace').read()
    for c in set(cand.values()):
        if re.search(r'\b(class|struct)\s+%s\b[^;]*\{' % re.escape(c), t): hdr.setdefault(c, []).append(os.path.relpath(f, R + '/rebuild/include'))
out = []
for a, c in sorted(cand.items()):
    old = '??1%s@@QAE@XZ' % c
    retail_slots = max(vt[c].values()) if c in vt else 0
    nvirt = len(re.findall(r'\bvirtual\b', re.search(r'(class|struct)\s+%s\b[^;{]*\{(.*?)\n\};' % re.escape(c), T(a), re.S).group(2))) if re.search(r'(class|struct)\s+%s\b[^;{]*\{(.*?)\n\};' % re.escape(c), T(a), re.S) else -1
    g = [b for b, x in rec.items() if (x.get('self_leaf') or '').startswith('??_G%s@@' % c) and x.get('landed') == 'y']
    de = [b for b in g if re.search(r'(?<![\w:.>])%s\s*::\s*~%s\s*\(' % (re.escape(c), re.escape(c)), T(b))]
    namers = sorted({w for s, t, w in tab if s == old and w != a} | {b for b in src if b != a and b not in g and re.search(r'(?<![\w])%s\s*::\s*~%s\s*\(' % (re.escape(c), re.escape(c)), T(b))})
    emit = sorted({w for s, t, w in tab if s == '??_7%s@@6B@' % c} | {b for b in src if b != a and re.search(r'(?<![\w:.>~])%s\s*::\s*%s\s*\(' % (re.escape(c), re.escape(c)), T(b))})
    if de: shape = 'D-e'
    elif retail_slots and nvirt >= 0 and retail_slots > nvirt: shape = 'missing-slots'
    else: shape = 'other'
    blockers = len(namers) + len(emit) + (1 if c in hdr else 0) + (1 if shape == 'missing-slots' else 0)
    out.append((blockers, a, c, rec[a]['status'], shape, retail_slots, nvirt, ','.join(g) or '-', len(namers), ','.join(namers) or '-', len(emit), ','.join(emit) or '-', ';'.join(hdr.get(c, [])) or '-'))
out.sort(key=lambda r: (r[0], r[1]))
with open(W + '/PRESCREEN_DTOR.tsv', 'w') as f:
    f.write('blockers\tdtor_row\tclass\tstatus\tsub_shape\tretail_slots\tlocal_virtuals\tG_rows\tn_old_namers\told_namers\tn_standin_7_emitters\tstandin_7_emitters\theader\n')
    for r in out: f.write('\t'.join(map(str, r)) + '\n')
print(len(out))
