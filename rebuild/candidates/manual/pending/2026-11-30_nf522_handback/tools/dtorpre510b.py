#!/usr/bin/env python3
"""dtorpre510b.py (NF510, advisor follow-up to dtorpre510): re-ranks PRESCREEN_DTOR.tsv with UPPER-BOUND text counts, prefiltered on the
class name (each landed source read once): namers_upper = rows outside the class's dtor / ??_G rows whose comment-stripped text has
`~X` at all (calls through inline destructors and delete included); emitters_upper = rows whose text has a polymorphic body of X
(`class|struct X ... {` with `virtual` inside it) or defines `X::X(` / `X::~X(`; compiled = the old-??1 REFS count NF507 compiled
(DT_hold evidence/REFS.tsv; `-` = never compiled). Drops 009d5ee0 (landed, D8S + C3) and flags `_$E` / atexit-thunk rows (0121xxxx
range, the self a class ??1 by name only). Sort: compiled-or-upper namers + emitters_upper + header + missing-slots."""
import csv, os, re, json, sys
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
rows = list(csv.DictReader(open(W + '/PRESCREEN_DTOR.tsv'), delimiter='\t'))
rec = json.load(open(W + '/work/trk_base0/rec.json'))
classes = sorted({r['class'] for r in rows})
comp = {}
for l in open(R + '/rebuild/candidates/manual/pending/2026-11-29_nf507_handback/batches/DT_hold/evidence/REFS.tsv').read().splitlines()[1:]:
    f = l.split('\t'); m = re.fullmatch(r'\?\?1(\w+)@@QAE@XZ', f[0])
    if m: comp[m.group(1)] = len([x for x in f[2].split(',') if x]) if len(f) > 2 else 0
hits = {c: [] for c in classes}
for a, x in rec.items():
    if x.get('landed') != 'y' or not x.get('source'): continue
    try: t = open(R + '/rebuild/src/compiled/' + x['source'], encoding='utf-8', errors='replace').read()
    except OSError: continue
    cs = [c for c in classes if c in t]
    if not cs: continue
    t = re.sub(r'/\*.*?\*/', ' ', re.sub(r'//[^\n]*', '', t), flags=re.S)
    for c in cs: hits[c].append((a, t))
out = []
for r in rows:
    a, c = r['dtor_row'], r['class']
    if a == '009d5ee0': continue
    own = {a} | set(x for x in r['G_rows'].split(',') if x and x != '-')
    nu = sorted(b for b, t in hits[c] if b not in own and re.search(r'~\s*%s\b' % re.escape(c), t))
    eu = sorted(b for b, t in hits[c] if b != a and (re.search(r'(?<![\w:.>~])%s\s*::\s*~?%s\s*\(' % (re.escape(c), re.escape(c)), t)
               or any('virtual' in m.group(1) for m in re.finditer(r'\b(?:class|struct)\s+%s\b[^;{]*\{(.*?)\n\s*\};' % re.escape(c), t, re.S))))
    thunk = a.startswith('0121') or a.startswith('0122')
    n_nam = comp.get(c, len(nu)) if c in comp else len(nu)
    b = n_nam + len(eu) + (r['header'] != '-') + (r['sub_shape'] == 'missing-slots')
    out.append([str(b), a, c, r['status'], r['sub_shape'] + (' (atexit thunk row)' if thunk else ''), r['retail_slots'], r['local_virtuals'], r['G_rows'],
                r['n_old_namers'], str(len(nu)), str(comp[c]) if c in comp else '-', ','.join(nu[:12]) + (',...' if len(nu) > 12 else '') or '-',
                str(len(eu)), ','.join(eu[:12]) + (',...' if len(eu) > 12 else '') or '-', r['header']])
out.sort(key=lambda x: (int(x[0]), x[1]))
with open(W + '/PRESCREEN_DTOR.tsv', 'w') as f:
    f.write('blockers\tdtor_row\tclass\tstatus\tsub_shape\tretail_slots\tlocal_virtuals\tG_rows\tnamers_text_strict\tnamers_text_upper\tnamers_compiled_nf507\tnamers_upper_list\temitters_upper\temitters_upper_list\theader\n')
    for x in out: f.write('\t'.join(x) + '\n')
print(len(out))
