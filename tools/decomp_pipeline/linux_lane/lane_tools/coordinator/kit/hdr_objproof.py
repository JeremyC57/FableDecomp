#!/usr/bin/env python3
"""hdr_objproof.py KIT OLD_INCLUDE ROWS WORK [N]: the object proof that step 4b accepts for a declared repo-wide header respelling (coordinator ruling 2026-12-22,
first user B_CTRAITS_1: STLport char_traits class -> struct). ROWS: the landed rows outside the kit whose preprocessed text the header change alters.
It replaces "the text is identical" by "the object is identical apart from the declared names", and only for a kit that carries both files:
  HDR_TEXT_MAP.tsv   kind, header, old, new. kind `text`: every replaced header must be HEAD's text with exactly these replacements (each `old` must occur), so the
                     kit cannot carry any other header change. kind `name`: a substring of the mangled names, old -> new (header column `-`).
  HDR_OBJPROOF.tsv   address, source_sha1, named, verdict: the producer's full compile of every row in ROWS, HEAD tree against kit tree. verdict SAME, or
                     SAME_RENAMED (equal after the name map); named = y when a declared old name occurs in the HEAD object. Any other verdict, a missing
                     row or a source that is no longer the proven text stops the run.
Then N rows (default 150, two thirds of them named = y), chosen at random at each run, are compiled again here with both trees and compared whole: sections, flags,
COMDAT selection, bytes, relocations and symbol table (only .debug$S, which holds the object's own path, is not read). One difference stops the run."""
import csv, hashlib, os, random, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.dont_write_bytecode = True
kit, old, rowsf, work = sys.argv[1:5]; n = int(sys.argv[5]) if len(sys.argv) > 5 else 150
here = os.path.dirname(os.path.abspath(__file__)); lt = os.path.dirname(os.path.dirname(here)); sys.path.insert(0, os.path.join(lt, 'naming_batch'))
import decl_check as DC   # noqa: E402  (its COFF reader)
def die(m): print('HDR_OBJPROOF STOP', m); sys.exit(1)
def tsv(f): return list(csv.DictReader(open(os.path.join(kit, f), encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE))
maps = tsv('HDR_TEXT_MAP.tsv'); names = [(m['old'], m['new']) for m in maps if m['kind'] == 'name']
if not names or any(m['kind'] not in ('text', 'name') for m in maps): die('HDR_TEXT_MAP.tsv: kind must be text or name, with at least one name line')
hdrs = [r['staged_path'] for r in tsv('FILES.tsv') if r['staged_path'].startswith('rebuild/include/')]
for h in hdrs:
    o = os.path.join(old, h[len('rebuild/include/'):])
    if not os.path.exists(o): die('new header %s: land it separately' % h)
    t = open(o, encoding='utf-8', newline='').read()
    for m in maps:
        if m['kind'] == 'text' and m['header'] == h:
            if m['old'] not in t: die('%s: the old text does not occur: %s' % (h, m['old']))
            t = t.replace(m['old'], m['new'])
    if t != open(h, encoding='utf-8', newline='').read(): die('%s differs from HEAD by more than HDR_TEXT_MAP.tsv' % h)
rows = open(rowsf).read().split(); proof = {r['address'].lower(): r for r in tsv('HDR_OBJPROOF.tsv')}
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); cat = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: cat[kv['Address'].lower()] = kv
bad = []
for a in rows:
    p = proof.get(a)
    if not p: bad.append(a + ' no proof line')
    elif p['verdict'] not in ('SAME', 'SAME_RENAMED'): bad.append(a + ' ' + p['verdict'])
    elif hashlib.sha1(open('rebuild/src/compiled/' + cat[a]['Source'], 'rb').read()).hexdigest() != p['source_sha1']: bad.append(a + ' source changed since the proof')
if bad: die('%d of %d rows: %s' % (len(bad), len(rows), '; '.join(bad[:12])))
def nm(s):
    for x, y in names: s = s.replace(x, y)
    return s
def shape(path, f):
    secs, syms = DC.read(path)
    def raw(s):   # .debug$S records the object file's own path, .drectve spells symbols (/alternatename): the first is skipped, the second is read through the name map
        return ('-', 0) if s['name'] == '.debug$S' else (f(s['raw'].decode('latin1')) if s['name'] == '.drectve' else s['raw'], s['size'])
    S = [(s['name'], s['ch'], s['sel'], s['assoc'], raw(s), tuple((o, t, f(syms[i]['name'])) for o, i, t in s['rel'])) for s in secs]
    return S, sorted((f(y['name']), y['value'], y['sec'], y['cls'], y['typ']) for y in syms.values())
def one(a):
    kv = cat[a]; src = 'rebuild/src/compiled/' + kv['Source']; fl = [x for x in kv.get('CompilerFlags', '').split() if x not in ('/O2', '/Oy', '/W3')]; out = []
    for tag, inc in (('head', ['-I' + os.path.abspath(old)]), ('kit', [])):
        o = os.path.join(work, a + '.' + tag + '.obj')
        r = subprocess.run([sys.executable, '-I', os.path.join(lt, 'c32x/fx/cc.py'), src, o] + inc + fl, capture_output=True, text=True)
        if r.returncode or not os.path.exists(o): return a, 'COMPILE_FAIL ' + tag + ' ' + (r.stdout + r.stderr)[-200:].replace('\n', ' ')
        out.append(o)
    h, k = shape(out[0], nm), shape(out[1], lambda s: s)
    return a, 'ok' if h == k else 'DIFFERENT'
os.makedirs(work, exist_ok=True); y = [a for a in rows if proof[a]['named'] == 'y']; z = [a for a in rows if proof[a]['named'] != 'y']
pick = random.sample(y, min(len(y), n * 2 // 3)); pick += random.sample(z, min(len(z), n - len(pick)))
with ThreadPoolExecutor(int(os.environ.get('FABLE_J', '4'))) as ex: res = list(ex.map(one, pick))
wrong = [r for r in res if r[1] != 'ok']
if wrong: die('%d of %d sampled rows: %s' % (len(wrong), len(res), '; '.join(a + ' ' + v for a, v in wrong[:8])))
print('HDR_OBJPROOF OK: %d rows proven by the kit (%d name a declared symbol), %d compiled again here and equal' % (len(rows), len(y), len(res)))
