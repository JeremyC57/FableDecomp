#!/usr/bin/env python3
"""prove_d2.py [--limit N] [--kinds decl,inline,static] : prove-only measurement of the D2 / D3 edit kinds (no kit, no row kept).
For every open copy in D2D3_COPIES.tsv (copy object o, symbol s): find s's definition in o's own source (autoport mask / find_def),
make one edited source per edit kind, compile each with the row's catalog flags (build_objs.py's rule), and compare
  - the copy row's leaf (its `// Leaf:` function): bytes with relocation fields masked + relocation target names, against the head
    object (which matches retail per the row's grade): EQ or DIFF;
  - s in the edited object: decl -> undefined; inline -> pick-any COMDAT (no LNK2005); static -> internal (no external definition).
Edit kinds: decl   = the body (and a constructor's initializer list) becomes `;` (owner's "one home, the others declare it");
            inline = `inline ` before the definition (the copy stays visible to the optimizer, becomes pick-any);
            static = `static ` before a free function definition (TU-local spelling for (iii)); members are skipped.
Writes $LC/PROVE_D2.tsv. Env: FABLE_ROOT (head tree, read-only), LC."""
import os, sys, re, csv, json, subprocess, collections, time
from concurrent.futures import ThreadPoolExecutor
ROOT = os.environ['FABLE_ROOT']; LC = os.environ['LC']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
os.environ['LANDVERIFY_WORK'] = LC + '/lvwork'
import verify_and_land as V
sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5'); sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/autoport')
os.environ.setdefault('FABLE_P5_WORK', LC + '/p5w')
import autoport as AP
os.environ['LC'] = LC
exec(open(LC + '/dupcheck.py').read().split("cl = {r['item']")[0])        # load(), body(), objof(), NORM
KINDS = (sys.argv[sys.argv.index('--kinds') + 1] if '--kinds' in sys.argv else 'decl,inline,static').split(',')
LIM = int(sys.argv[sys.argv.index('--limit') + 1]) if '--limit' in sys.argv else 0
ONLYSUB = set(sys.argv[sys.argv.index('--subs') + 1].split(',')) if '--subs' in sys.argv else None
ent = AP.CP.catalog(ROOT)
rows = {r['addr']: r for r in csv.DictReader(open(LC + '/rows.tsv'), delimiter='\t')}
SELF = {}
for l in open(LC + '/leaf_self.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) == 2: SELF[q[0]] = q[1]
todo = []; seen = set()
for r in csv.DictReader(open(LC + '/D2D3_COPIES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    k = (r['copy'], r['symbol'])
    if k in seen or (ONLYSUB and r['sub'] not in ONLYSUB): continue
    seen.add(k); todo.append(r)
if LIM: todo = todo[::max(1, len(todo) // LIM)][:LIM]
if '--per-sub' in sys.argv:          # stratified sample: N copies per (class, sub-class), evenly spread over the sorted list
    N = int(sys.argv[sys.argv.index('--per-sub') + 1]); g = collections.defaultdict(list)
    for r in todo: g[(r['class'], r['sub'])].append(r)
    todo = [x for k, v in sorted(g.items()) for x in v[::max(1, len(v) // N)][:N]]
print('copies to try', len(todo), collections.Counter((r['class'], r['sub']) for r in todo), flush=True)
res = []; jobs = collections.defaultdict(list)
def note(r, kind, status, detail=''): res.append((r['item'], r['class'], r['sub'], r['copy'], r['symbol'], kind, status, detail))
for r in todo:
    o = r['copy']; s = r['symbol']; leaf = SELF.get(o)
    if o not in ent or o not in rows: note(r, '-', 'no_catalog_row'); continue
    if not leaf or not body(o, leaf): note(r, '-', 'leaf_not_in_head_obj'); continue
    if s.startswith('??$') or '?$' in s.split('@@')[0]: note(r, '-', 'template_symbol'); continue
    q = AP.parse_sym(s) if s.startswith('?') else None
    path = ROOT + '/rebuild/src/compiled/' + ent[o]['Source']; t = open(path, encoding='utf-8', errors='replace').read(); m = AP.mask(t)
    if q: cls = q['cls'].split('::')[-1]; name = q['name']
    else:
        name = re.sub(r'^[_@]|@\d+$', '', s); cls = ''
    if name.startswith('operator') or '`' in name: note(r, '-', 'operator_or_special'); continue
    if q and name == cls: pass
    try: fd = AP.find_def(t, m, cls, name)
    except Exception as e: fd = None
    if not fd: note(r, '-', 'def_not_in_row_source'); continue
    lb, rb = fd['body']; st = fd['start']
    for kind in KINDS:
        if kind == 'decl':
            head = t[st:lb].rstrip()
            if fd.get('init'): head = head[:head.rfind(fd['init'])].rstrip() if fd['init'] in head else head
            ll = head.rsplit('\n', 1)[-1]; ci = ll.find('//')
            if ci >= 0: head = head[:len(head) - len(ll)] + ll[:ci].rstrip() + ';  ' + ll[ci:]; semi = ''      # a trailing // comment must not swallow the ';'
            else: semi = ';'
            n = (t[:st] + t[rb + 1:]) if fd['qualified'] else (t[:st] + head + semi + t[rb + 1:])   # out of class: the class already declares it (C2761)
        elif kind == 'inline':
            if re.match(r'\s*(inline|__forceinline)\b', t[st:]): note(r, kind, 'already_inline'); continue
            n = t[:st] + 'inline ' + t[st:]
        elif kind == 'static':
            if q and q['cls']: note(r, kind, 'member_skip'); continue
            n = t[:st] + 'static ' + t[st:]
        rw = rows[o]; jobs[(rw['toolset'], rw['flags'])].append((r, kind, o, leaf, s, V.vc71(n)))
os.makedirs(LC + '/pd2', exist_ok=True)
envs = {}
for want in set(k[0] for k in jobs):
    V.use_toolset(want); envs[want] = (str(V.CL_EXE), V.toolset_env(V.env()))
V.use_toolset('')
def leafsig(objpath, sym):
    _cache.pop('__x', None)
    global OBJ
    d, f = os.path.split(objpath); keep = OBJ; OBJ = d
    try:
        _cache.pop(f[:-4], None); b = body(f[:-4], sym); x = load(f[:-4])
        st = 'undefined'
        if x and s_name in x['byname']:
            val, sec = x['byname'][s_name]; sc = x['secs'][sec - 1]
            st = 'strong' if not (sc['ch'] & 0x1000) or sc['sel'] == 1 else 'pickany'
        elif x and any(v[0] == s_name for v in x['syms'].values()): st = 'internal_or_undef'
        return b, st
    finally: OBJ = keep; _cache.pop(f[:-4], None)
batches = []
for (want, flags), lst in jobs.items():
    for i in range(0, len(lst), 40): batches.append((want, flags, lst[i:i + 40]))
lock = __import__('threading').Lock(); t0 = time.time()
def run(bt):
    want, flags, lst = bt
    d = '%s/pd2/b_%s_%d' % (LC, lst[0][2], os.getpid() ^ id(lst)); os.makedirs(d, exist_ok=True)
    names = []
    for j, (r, kind, o, leaf, s, src) in enumerate(lst):
        fn = '%s_%s_%d' % (o, kind, j); open('%s/%s.cpp' % (d, fn), 'w', encoding='utf-8').write(src); names.append(fn)
    exe, e = envs[want]; rsp = d + '/cl.rsp'
    open(rsp, 'w').write('\n'.join(['/nologo', '/c'] + flags.split() + ['/Fo' + V.wpath(d) + '\\', '/Fd' + V.wpath(d) + '\\'] + ['"%s"' % V.wpath('%s/%s.cpp' % (d, fn)) for fn in names]) + '\n')
    try: out = subprocess.run(([V.WINE] if V.WINE else []) + [exe, '@' + V.wpath(rsp)], capture_output=True, text=True, errors='replace', env=e, timeout=1800, cwd=d); txt = out.stdout + out.stderr
    except subprocess.TimeoutExpired: txt = 'TIMEOUT'
    loc = []
    for (r, kind, o, leaf, s, src), fn in zip(lst, names):
        op = '%s/%s.obj' % (d, fn)
        if not os.path.exists(op):
            err = [l for l in txt.splitlines() if fn + '.cpp' in l and 'error' in l][:1]
            loc.append((r, kind, 'compile_error', (err[0].split('error', 1)[-1][:150] if err else txt[-150:]).replace('\t', ' '))); continue
        global s_name
        with lock:
            s_name = s; nb, st = leafsig(op, leaf); hb = body(o, leaf)
        eq = nb is not None and hb is not None and nb[1] == hb[1] and nb[2] == hb[2]
        want_st = {'decl': ('undefined', 'internal_or_undef'), 'inline': ('pickany', 'undefined', 'internal_or_undef'), 'static': ('undefined', 'internal_or_undef')}[kind]
        why = ''
        if not eq and nb and hb:
            why = ' bytes ' + ('same' if nb[1] == hb[1] else 'differ') + '; relocs ' + ('same' if nb[2] == hb[2] else 'new-head %s' % sorted(set(map(str, nb[2])) ^ set(map(str, hb[2])))[:4])
        loc.append((r, kind, ('PASS' if st in want_st else 'LEAF_EQ_BUT_' + st) if eq else 'LEAF_DIFF' + why, 'leaf %s; copy now %s' % ('EQ' if eq else 'DIFF(%s v %s bytes)' % (len(nb[1]) if nb else '-', len(hb[1]) if hb else '-'), st)))
    for f in os.listdir(d): os.unlink(d + '/' + f)
    os.rmdir(d)
    with lock:
        for x in loc: note(x[0], x[1], x[2], x[3])
        print('batch done', len(res), round(time.time() - t0), flush=True)
    return len(loc)
with ThreadPoolExecutor(2) as ex: n = sum(ex.map(run, batches))
with open(LC + '/PROVE_D2.tsv', 'w') as f:
    f.write('item\tclass\tsub\tcopy\tsymbol\tedit\tstatus\tdetail\n')
    for x in res: f.write('\t'.join(str(y) for y in x) + '\n')
c = collections.Counter((x[2], x[5], x[6]) for x in res)
for k, v in sorted(c.items()): print(v, k)
print('compiled', n, 'in', round(time.time() - t0), 's')
