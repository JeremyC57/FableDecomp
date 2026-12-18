#!/usr/bin/env python3
"""pipeline.py RUN <stage> [options] : symbol map decisions -> triage -> route -> per-row pre-proof -> kit packing -> gate.  See README.md.

  init PLAN.tsv|LEADS.tsv [--family E1,E3] [--unit U] [--shape S] [--match ADDR_REGEX] [--limit N]   take decisions into RUN/STATE.json:
              map_to_decisions.py PLAN.tsv columns, or a MAP_LEADS file (address current_symbol proposed_symbol basis evidence shape;
              unit / family / rows_touched are read from plan5/assign/<lane>/)
  triage      route each decision: G (??_G recipe), A (autoport member / signature port), R (plain respell), H (hand-back); claimed
              addresses (reserved.py) are refused here
  prove_r     route R pre-proof in one throwaway batch: respell_batch prep, pl_redit.py token renames in the row's own files, build,
              gate step 4; tokens the header policy refuses go to route A, binders are handed back by class of difference
  prove       per-row pre-proof, nothing kept: G = emitter survey + thin-row plan (leafeq, every emitter comdat_cmp IDENTICAL);
              A = autoport survey run (leaf equal to HEAD under the new name). Resumable: a row with a result is not run again
  pack        group proven rows by unit into kits (--min 20 --max 40), build each with respell_batch (prep / build --headers --hand:
              rename equality or leafeq per row, tracker check), write README / DECISIONS, run the reservation check
  gate [--kit NAME]  land_check on the current branch tip, one kit at a time; a stop drops every row the logs attribute (all at
              once), then the kit is rebuilt and gated again (at most 2 re-gates; a moved tip rebuilds without counting, at most 4)
  rebuild KIT build one kit again from the state (after a tool fix; then `gate`)
  report      counts: rows in, per route, proven, per kit, gate seconds, failures by reason; HANDBACK.tsv grouped by reason
  all PLAN.tsv [...]   every stage in order
Options anywhere: --lane L (sets FABLE_LANE: P1, P2, P3 or CODEX; A / C / B are aliases of P1 / P2 / P3), --scratch-ok (FABLE_SCRATCH_OK=1: allow resetting the main clone).
State: RUN/STATE.json (one record per address; each stage only does what is missing). Settings: README.md (p5cfg.py).
init, triage and report read FABLE_ROOT and need no compiler; prove, pack, gate and rebuild reset FABLE_ROOT (guarded, p5cfg.guard)."""
import os, sys, json, csv, re, subprocess, time, collections, glob
for _f, _e in (('--lane', 'FABLE_LANE'),):
    if _f in sys.argv: _i = sys.argv.index(_f); os.environ[_e] = sys.argv[_i + 1]; del sys.argv[_i:_i + 2]
if '--scratch-ok' in sys.argv: sys.argv.remove('--scratch-ok'); os.environ['FABLE_SCRATCH_OK'] = '1'
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); import p5cfg as C
C.export_env(); AD = HERE + '/autoport'; W = C.ROOT; KITS = C.KITS_OUT; WORK = C.WORK
sys.path.insert(0, AD)
RUN = os.path.abspath(sys.argv[1]); ST = RUN + '/STATE.json'; os.makedirs(RUN, exist_ok=True)
def load(): return json.load(open(ST)) if os.path.exists(ST) else dict(rows={}, kits={}, log=[])
def save(s): json.dump(s, open(ST + '.tmp', 'w'), indent=1); os.replace(ST + '.tmp', ST)
def opt(n, d=None): return sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
def sh(cmd, **kw): return subprocess.run(cmd, capture_output=True, text=True, **kw)
def clean(): C.require_guard(); sh(['git', '-C', W, 'checkout', '-q', '--', '.']); sh(['git', '-C', W, 'clean', '-fdq', '--', C.PENDING])   # the gate's own untracked kit copies block a checkout once the kit lands

def init(plan):
    s = load(); fam = set((opt('--family') or '').split(',')) - {''}; unit = opt('--unit'); lim = int(opt('--limit', '0')); n = 0
    dl = os.path.join(os.path.dirname(plan), 'decisions_check.log'); bad = {l.split('\t')[2] for l in open(dl) if l.startswith('FAIL')} if os.path.exists(dl) else set()   # a failing decision would refuse its whole kit
    shp = set((opt('--shape') or '').split(',')) - {''}
    rows = list(csv.DictReader(open(plan), delimiter='\t'))
    if rows and 'proposed_symbol' in rows[0]:            # a MAP_LEADS file: the unit, family and rows_touched come from the lane's assign records
        asg = {}
        for f in sorted(glob.glob('%s/assign/%s/*.tsv' % (C.P5, C.PLAN5_LANE.lower()))):
            for x in csv.DictReader(open(f, errors='replace'), delimiter='\t'): asg.setdefault(x['address'].lower(), x)
        conv = []
        for r in rows:
            x = asg.get(r['address'].lower(), {})
            conv.append(dict(address=r['address'].lower(), new_symbol=r['proposed_symbol'], basis=r['basis'], evidence=r['evidence'], lane=C.PLAN5_LANE,
                             unit=x.get('unit') or 'address:' + r['address'].lower(), family=x.get('family', ''), shape=r['shape'],
                             rows_touched=x.get('rows_touched', ''), tracker_status=x.get('tracker_status', ''), current_symbol=r.get('current_symbol', ''),
                             assigned='yes' if x else 'no'))
        rows = conv
    for r in rows:
        if fam and r['family'].split('_')[0] not in fam: continue
        if unit and r['unit'] != unit: continue
        if r['address'] in bad or (shp and r['shape'] not in shp): continue
        if opt('--match') and not re.search(opt('--match'), r['address']): continue
        if r['address'] in s['rows']: continue
        if lim and n >= lim: break
        s['rows'][r['address']] = dict(dec=r, route=None, proof=None, kit=None); n += 1
    s['log'].append('init %s +%d rows' % (plan, n)); save(s); print('init: %d rows (total %d)' % (n, len(s['rows'])))

def triage():
    import autoport as AP, reserved
    s = load(); cat = AP.CP.catalog(W)
    for a, r in s['rows'].items():
        if r['route']: continue
        d = r['dec']; sym = d['new_symbol']; rw = reserved.why(a)
        def H(why): r['route'] = 'H'; r['proof'] = dict(ok=False, reason=why)
        if rw: H('claimed: ' + rw); continue
        if a not in cat: H('no_catalog_row'); continue
        if AP.N(AP.self_of(a) or '') == AP.N(sym) and d['shape'] != 'binders': H('already_spelt'); continue
        if len([x for x in re.split(r'[,\s]+', d.get('rows_touched', '')) if x]) > 1 and d['shape'] == 'signature': H('touches_several_rows'); continue
        if d['shape'] in ('token', 'binders'): r['route'] = 'R'; continue      # plain respell (main's ruling 2026-12-18: a ??_G token respell is an ordinary respell)
        if sym.startswith('??_G') and sym.endswith('@@UAEPAXI@Z'):
            if '--gdtor' in sys.argv: r['route'] = 'G'
            else: H('gdtor_thin_row_route_closed (main 2026-12-18: tried, supply about nil)')
            continue
        if sym.startswith('??_E'): H('vector_deleting_destructor'); continue
        q = AP.parse_sym(sym)
        if not q or not q['cls']: H('not_a_class_member'); continue
        if '<' in q['cls'] or sym.startswith('??$'): H('template'); continue
        if '`' in q['und'] or q['name'].startswith('operator'): H('compiler_generated_or_operator'); continue
        if not any(os.path.exists('%s/rebuild/include/engine/%s.h' % (W, n)) for n in (q['cls'].split('::')[-1], q['cls'].replace('::', '_'))): H('no_shared_header'); continue   # (P3) namespaced headers: engine/NInventory_CTCInventoryBase.h
        r['route'] = 'A'
    save(s); print('triage:', dict(collections.Counter(r['route'] for r in s['rows'].values())))

def set_leaf(path, sym):
    t = open(path, newline='', errors='replace').read(); n = re.sub(r'(?m)^(//\s*Leaf:\s*)\S+', lambda m: m.group(1) + sym, t, count=1)
    if not re.search(r'(?m)^//\s*Leaf:', t): n = '// Leaf: %s\n' % sym + t      # respell_batch adds the line the strict-leaf grade needs
    if n != t: open(path, 'w', newline='').write(n)
def regrade(out, addrs, wt):
    """land_check step 4 on the worktree as it stands (pl_regrade.py): {'ok': [...], 'bad': {addr: reason}}"""
    q = sh([sys.executable, HERE + '/pl_regrade.py', out] + list(addrs), cwd=wt); l = [x for x in q.stdout.splitlines() if x.startswith('{')]
    return json.loads(l[-1]) if l else dict(ok=[], bad={a: 'regrade tool: ' + (q.stdout + q.stderr)[-200:] for a in addrs})

KITHDR = 'address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'
def kitline(a, d): return '%s\t%s\trespell\t%s\t\t%s\t%s\t\n' % (a, d['family'].split('_')[0], 'X_self' if d['shape'] == 'token' else 'P_self', d['new_symbol'], d['rows_touched'] or a)
ACC = re.compile(r'^\?(\w+)@((?:\w+@)+)@([A-Z])([A-E]?)(.*)$')
def binder_class(X, P):
    px, pp = ACC.match(X), ACC.match(P)
    if px and pp and px.group(1, 2, 5) == pp.group(1, 2, 5): return 'access_or_virtual_letter_only'
    if px and pp and px.group(1, 2) == pp.group(1, 2): return 'signature_differs'
    if px and pp and px.group(1) == pp.group(1): return 'class_differs'
    if px and pp and px.group(2) == pp.group(2): return 'member_name_differs'
    if not X.startswith('?') or re.match(r'\?\w+@@Y', X): return 'free_function_standin'
    return 'special_member_or_template_standin'
def bport(rows, T):
    """hport binder ports (hport/brebind.py): every binder row of a binder decision is rebound to the PDB spelling and proven on its
    whole object (objeq_rename). The decision becomes route B only when every binder row ports (the tracker record moves only then);
    else it stays handed back, with each row's reason. Nothing is kept in the worktree."""
    todo = {a: r for a, r in rows.items() if r.get('binders')}
    if not todo: return
    import reserved
    sh(['git', '-C', W, 'checkout', '-q', '--', '.'])
    for a, r in sorted(todo.items()):
        P = r['dec']['new_symbol']; res = []; t0 = time.time()
        for o, xs in r['binders']:
            rw = reserved.why(o) if o != a else None      # a binder row another producer owns or has in flight is not edited
            if rw: res.append(dict(row=o, status='LEFT', reason='binder_row_reserved', detail=rw)); continue
            q = sh([sys.executable, HERE + '/hport/brebind.py', o] + [y for x in xs for y in (x, P)] + ['--target', a, '--out', T + '/bp'])
            try: res.append(json.loads(q.stdout.strip().splitlines()[-1]))
            except Exception: res.append(dict(row=o, status='LEFT', reason='crash', detail=q.stderr[-200:]))
        bad = [x for x in res if x.get('status') != 'PORTED']
        if bad:
            r['proof'] = dict(ok=False, reason='binder_port: ' + ','.join(sorted({x['reason'] for x in bad})), secs=round(time.time() - t0, 1),
                              detail='%d of %d binder rows ported; left: %s' % (len(res) - len(bad), len(res), '; '.join('%s %s %s' % (x['row'], x['reason'], str(x.get('detail', ''))[:80]) for x in bad)[:400]))
        else:
            cls = P.split('@@')[0].split('@')[1:]; hd = sorted({h for x in res for h in x.get('headers', [])})
            r['route'] = 'B'; r['proof'] = dict(ok=True, reason=None, cls='::'.join(reversed(cls)) if not P.startswith('??') else '', optin=bool(hd), header=hd,
                                                 detail='%d binder rows rebound: %s' % (len(res), ' '.join('%s[%s]' % (x['row'], '+'.join(x.get('decls', []))) for x in res)), secs=round(time.time() - t0, 1))
    sh(['rm', '-rf', T + '/bp'])

def prove_r():
    """route R pre-proof, one throwaway batch: respell_batch prep, pl_redit.py (token renames in the row's own files), build, then the
    gate's step 4 on the proven rows. Token rows the header policy refuses (a shared header exists) go to route A; binder lines have no
    mechanical edit (measured 2026-12-18: 1 letters-only line of 283, and that one a virtual letter) and are handed back by class."""
    s = load(); rows = {a: r for a, r in s['rows'].items() if r['route'] == 'R' and not r['proof']}
    if not rows: return
    C.require_guard(); clean(); sh(['git', '-C', W, 'fetch', '-q', C.REMOTE, C.BRANCH]); sh(['git', '-C', W, 'checkout', '-q', '--detach', 'FETCH_HEAD'])
    T = RUN + '/tmp/rprove'; sh(['rm', '-rf', T]); os.makedirs(T); t0 = time.time()
    open(T + '/KIT.tsv', 'w').write(KITHDR + ''.join(kitline(a, r['dec']) for a, r in sorted(rows.items())))
    open(T + '/HAND.tsv', 'w').write('owner\told\tnew\ttarget\n'); RB = 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py'
    q = sh([sys.executable, RB, 'prep', T + '/KIT.tsv', T + '/out', '--cache', C.CENSUS], cwd=W); log = q.stdout + q.stderr
    L = list(csv.DictReader(open(T + '/out/_work/LINES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
    q = sh([sys.executable, HERE + '/pl_redit.py', T + '/KIT.tsv', T + '/out/_work/LINES.tsv', '--report', T + '/redit.tsv'], cwd=W); log += q.stdout + q.stderr
    ed = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1:] for l in open(T + '/redit.tsv').read().splitlines()[1:]}
    q = sh(['nice', '-n', '5', sys.executable, RB, 'build', T + '/KIT.tsv', T + '/out', '--hand', T + '/HAND.tsv', '--kit-id', 'RPROVE', '--headers', '--cache', C.CENSUS], cwd=W); log += q.stdout + q.stderr
    open(T + '/log.txt', 'w').write(log); rd = lambda n: [l.split('\t') for l in open(T + '/out/' + n).read().splitlines()[1:]] if os.path.exists(T + '/out/' + n) else []
    own = {q[0] for q in rd('OWNERS.tsv')}; left = {}; fnd = {q[0]: q[2] for q in rd('FINDINGS.tsv') if len(q) > 2 and q[1] == 'tracker'}
    for q in rd('LEFT.tsv'): left.setdefault(q[0], q[-1])
    g = regrade(RUN + '/tmp/rg', sorted(a for a in own if a in rows), W) if own & set(rows) else dict(ok=[], bad={})
    for a, r in rows.items():
        d = r['dec']
        if d['shape'] == 'binders':
            xs = [(l['owner'], l['X']) for l in L if l['target'] == a]; wrong = [x for x in xs if x[1] != '-']
            why = 'binder_no_wrong_spelling_at_head (table-only decision or already done)' if not wrong else 'binder_needs_declaration_port: ' + ','.join(sorted({binder_class(x, d['new_symbol']) for _, x in wrong}))
            r['route'] = 'H'; r['proof'] = dict(ok=False, reason=why, detail='%d binder rows, %d with another spelling: %s' % (len(xs), len(wrong), ' '.join(sorted({x for _, x in wrong}))[:200]))
            if wrong: r['binders'] = sorted((o, sorted({x for oo, x in wrong if oo == o})) for o in {o for o, _ in wrong})      # hport: the binder port engine tries these below
            continue
        st = ed.get(a, ['SKIP no_edit_line'])
        if a in own and a in fnd: r['proof'] = dict(ok=False, reason='tracker_move_not_predicted', detail=fnd[a])
        elif a in own and a in g.get('ok', []): r['proof'] = dict(ok=True, reason=None, detail=' '.join(st[1:]), cls='', regrade=g.get('secs'))
        elif a in own: r['proof'] = dict(ok=False, reason='regrade', detail=str(g.get('bad', {}).get(a))[:300])
        elif not st[0].startswith('EDITED'): r['proof'] = dict(ok=False, reason='token_edit: ' + st[0][5:60], detail=' '.join(st))
        elif 'SHARED_HEADER_AVAILABLE' in left.get(a, '') and not d['new_symbol'].startswith('??_'):
            r['route'] = 'A'; r['proof'] = None; r['was_r'] = left[a][:160]      # a shared header exists: a header port (autoport), not a rename
        else:
            why = left.get(a, 'not in OWNERS or LEFT')
            r['proof'] = dict(ok=False, reason='header_policy: a shared header exists (needs a header port; main\'s condition 3)' if 'SHARED_HEADER_AVAILABLE' in why else 'respell_batch: ' + re.sub(r'[?@][^ ]*|\b[0-9a-f]{8}\b|\d+', '', why)[:70].strip(), detail=why[:300])
        if r['proof']: r['proof']['secs'] = round((time.time() - t0) / max(1, len(rows)), 1)
    bport(rows, T)
    clean(); s['log'].append('prove_r: %d rows, %d proven' % (len(rows), sum(1 for r in rows.values() if r['proof'] and r['proof'].get('ok')))); save(s)
    print('prove_r:', dict(collections.Counter((r['route'], (r['proof'] or {}).get('ok'), str((r['proof'] or {}).get('reason'))[:50]) for r in rows.values())))

def prove():
    C.require_guard(); clean(); sh(['git', '-C', W, 'fetch', '-q', C.REMOTE, C.BRANCH]); sh(['git', '-C', W, 'checkout', '-q', '--detach', 'FETCH_HEAD'])   # pre-proof on the current head
    import autoport as AP, reserved, gdtor_survey as GS, gd_edit as GE
    s = load(); sv = RUN + '/survey.jsonl'; have = {json.loads(l)['addr'] for l in open(sv)} if os.path.exists(sv) else set(); n = 0
    lim = int(opt('--limit', '0'))
    for a, r in s['rows'].items():
        if r['proof'] or r['route'] not in ('G', 'A'): continue
        if lim and n >= lim: break
        t0 = time.time(); sym = r['dec']['new_symbol']; n += 1; clean()
        try:
            if r['route'] == 'G':
                x = GS.survey(a, sym)
                if a not in have: open(sv, 'a').write(json.dumps(x) + '\n'); have.add(a)
                if x['cls_'] != 'A': r['proof'] = dict(ok=False, reason={'C': 'no_landed_emitter', 'B': 'emitter_leaf_differs'}.get(x['cls_'], x.get('why', x['cls_'])))
                else:
                    p, why = GE.plan(x, RUN + '/tmp'); clean()
                    r['proof'] = dict(ok=True, parent=p['parent'], fixes=p['fixes']) if p else dict(ok=False, reason=re.sub(r'\b[0-9a-f]{8}\b|\(.*\)|->.*', '', why).strip(), detail=why)
            else:
                q = sh([sys.executable, AD + '/autoport.py', a, sym, '--max-preludes', '8', '--keep', '--out', RUN + '/tmp/o'], timeout=600)
                j = json.loads(q.stdout.strip().splitlines()[-1]) if q.stdout.strip().startswith('{') or '{' in q.stdout else dict(status='LEFT', reason='tool_crash', detail=q.stderr[-200:])
                r['proof'] = dict(ok=j['status'] == 'PORTED', reason=j.get('reason'), detail=str(j.get('detail', ''))[:300], cls=(AP.parse_sym(sym) or {}).get('cls'), optin=bool(j.get('optin')), header=j.get('header') or [], file=j.get('file'))
                if r['proof']['ok']:                # the gate's step 4 on the ported row (compile, strict leaf grade, behaviour test), before packing
                    set_leaf(W + '/' + j['file'], sym); g = regrade(RUN + '/tmp/rg', [a], W); r['proof']['regrade'] = g.get('secs')
                    if a not in g.get('ok', []): r['proof'].update(ok=False, reason='regrade', detail=str(g.get('bad', {}).get(a) or g)[:300])
        except Exception as e: r['proof'] = dict(ok=False, reason='tool_exception', detail=repr(e)[:300])
        clean(); r['proof']['secs'] = round(time.time() - t0, 1); save(s)
        print(a, r['route'], 'OK' if r['proof']['ok'] else 'LEFT ' + str(r['proof'].get('reason')), r['proof']['secs'], flush=True)
    print('prove: %d rows run' % n)

def build(kit, s):
    K = RUN + '/kits/' + kit; os.makedirs(K, exist_ok=True); k = s['kits'][kit]
    rows = [a for a in k['rows'] if a not in k.get('dropped', [])]
    open(K + '/G.txt', 'w').write(''.join(a + '\n' for a in rows if s['rows'][a]['route'] == 'G'))
    open(K + '/A.tsv', 'w').write(''.join('%s\t%s\t%s\n' % (a, s['rows'][a]['dec']['new_symbol'], s['rows'][a]['proof']['cls'].split('::')[-1]) for a in rows if s['rows'][a]['route'] == 'A'))
    open(K + '/R.tsv', 'w').write(''.join(kitline(a, s['rows'][a]['dec']) for a in rows if s['rows'][a]['route'] in ('R', 'B')))
    open(K + '/B.tsv', 'w').write(''.join('%s\t%s\t%s\t%s\n' % (o, a, s['rows'][a]['dec']['new_symbol'], ' '.join(xs)) for a in rows if s['rows'][a]['route'] == 'B' for o, xs in s['rows'][a]['binders']))
    OUT = KITS + '/' + kit
    for attempt in (1, 2):
        open(K + '/AVOID.txt', 'w').write('\n'.join(sorted(k.get('avoid', []))) + '\n')
        t0 = time.time(); q = sh(['bash', HERE + '/pl_kit.sh', kit, RUN]); open(K + '/build%d.log' % attempt, 'w').write(q.stdout + q.stderr); k['build_secs'] = round(time.time() - t0)
        if not os.path.exists(OUT + '/OWNERS.tsv'): k['status'] = 'build_failed'; return False
        left = [l.split('\t') for l in open(OUT + '/LEFT.tsv').read().splitlines()[1:]]
        plans = {p['addr']: p for p in json.load(open(OUT + '/logs/PLAN.json'))['plans']}
        more = {plans[l[0]]['parent'] for l in left if l[0] in plans and 'pk_all: NEQ pick-any' in l[-1]} - set(k.get('avoid', []))
        if attempt == 1 and more: k.setdefault('avoid', []).extend(sorted(more)); continue   # another parent for the thin rows whose parent TU carries a NEQ copy
        break
    # a row whose tracker move respell_batch did not predict (FINDINGS.tsv `tracker` line) leaves the kit: the gate's step 8 would stop on it
    fnd = [l.split('\t')[0] for l in open(OUT + '/FINDINGS.tsv').read().splitlines()[1:] if '\ttracker\t' in l] if os.path.exists(OUT + '/FINDINGS.tsv') else []
    fnd = [a for a in fnd if a in rows]
    if fnd and not k.get('findings_retry'):
        k['findings_retry'] = True; k.setdefault('dropped', []).extend(fnd)
        for a in fnd: s['rows'][a]['proof'] = dict(ok=False, reason='tracker_move_not_predicted', detail='respell_batch FINDINGS.tsv'); s['rows'][a]['kit'] = None
        s['log'].append('%s: dropped %s (unpredicted tracker move)' % (kit, ' '.join(fnd))); return build(kit, s)
    own = {l.split('\t')[0] for l in open(OUT + '/OWNERS.tsv').read().splitlines()[1:]}
    # the gate's step 4 on the built kit (the worktree keeps the proven edits): every row that is not MATCH / RELOCATION_MATCH + PASS leaves at once
    g = regrade(K + '/rg', sorted(own), W) if own else dict(ok=[], bad={}); k['regrade'] = dict(n=g.get('n'), secs=g.get('secs'), bad=g.get('bad', {}), includers_bad=g.get('includers_bad', {}))
    badr = [a for a in g.get('bad', {}) if a in rows]
    if badr and k.get('regrade_retry', 0) < 2:
        k['regrade_retry'] = k.get('regrade_retry', 0) + 1; k.setdefault('dropped', []).extend(badr)
        for a in badr: s['rows'][a]['proof'] = dict(ok=False, reason='regrade (kit)', detail=str(g['bad'][a])[:300]); s['rows'][a]['kit'] = None
        s['log'].append('%s: dropped %s (kit regrade)' % (kit, ' '.join(badr))); return build(kit, s)
    if g.get('bad') or g.get('includers_bad'): k['status'] = 'build_refused'; k['reserved'] = 'kit regrade not clean: %s' % str(dict(g.get('bad', {}), **g.get('includers_bad', {})))[:300]; return False
    moved = {l.split('\t')[0] for l in open(OUT + '/EXPECTED_MOVES.tsv').read().splitlines()[1:]}
    # a binder record (route B) is proven when its tracker record moves (every binder row respelt): its own row is not edited
    k['proven'] = [a for a in rows if a in own or (s['rows'][a]['route'] == 'B' and a in moved)]
    k['left'] = {l[0]: l[-1][:200] for l in left if l[0] in rows and l[0] not in k['proven']}
    k['moved'] = sorted(moved & set(rows))
    for a in rows:
        if s['rows'][a]['route'] == 'B' and a not in k['proven'] and a not in k['left']: k['left'][a] = 'binder port: the tracker record does not move (a binder row left the kit)'
    for a, why in k['left'].items(): s['rows'][a]['proof'] = dict(ok=False, reason='respell_batch: ' + re.sub(r'[?@][^ ]*|\b[0-9a-f]{8}\b', '', why)[:80].strip(), detail=why); s['rows'][a]['kit'] = None
    k['base'] = open(WORK + '/kitwork/%s/BASE' % kit).read().strip(); k['moves'] = len(open(OUT + '/EXPECTED_MOVES.tsv').read().splitlines()) - 1
    q = sh([sys.executable, HERE + '/pl_finish.py', OUT, kit, k['base'], ST]); k['reserved'] = q.stdout.strip().splitlines()[-1] if q.stdout.strip() else q.stderr[-200:]
    dc = sh([sys.executable, 'rebuild/candidates/manual/naming/plan5/tools/decisions_check.py', '--pending', OUT + '/DECISIONS.tsv'], cwd=W)   # the kit's own decisions, at this head and ledger
    k['decisions_check'] = (dc.stdout.strip().splitlines() or ['?'])[-1][:200]; open(OUT + '/logs/decisions_check.log', 'w').write(dc.stdout + dc.stderr)
    big = sh(['find', OUT, '-type', 'f', '-size', '+400k']).stdout.split(); k['oversize'] = big
    k['status'] = 'built' if k['reserved'] == 'RESERVED_OK' and k['proven'] and dc.returncode == 0 and not big else 'build_refused'
    return k['status'] == 'built'

def pack():
    C.require_guard(); s = load(); mn = int(opt('--min', '20')); mx = int(opt('--max', '40')); tag = opt('--tag', os.path.basename(RUN).upper())
    # groups: rows sharing a unit, or a shared header an opt-in edits, stay in one kit (union-find); ??_G token respells, other plain
    # respells and autoport rows are packed apart (main, 2026-12-18)
    cand = [a for a, r in sorted(s['rows'].items()) if r['proof'] and r['proof'].get('ok') and not r['kit']]
    par = {}
    def find(x):
        while par.setdefault(x, x) != x: par[x] = par[par[x]]; x = par[x]
        return x
    fam = lambda r: ('RG' if r['dec']['new_symbol'].startswith('??_G') else 'A' if '--mix' in sys.argv else 'RT') if r['route'] == 'R' else 'A'   # --mix: non-??_G token respells ride with the autoport rows
    for a in cand:
        r = s['rows'][a]; f = fam(r); par[find('row:' + a)] = find('unit:%s:%s' % (f, r['dec']['unit']))
        if r['proof'].get('optin'):
            for h in r['proof'].get('header') or []: par[find('row:' + a)] = find('hdr:%s:%s' % (f, h))
        cl = (r['proof'].get('cls') or '').split('::')[-1]
        if cl: par[find('row:' + a)] = find('cls:%s:%s' % (f, cl))
    units = collections.defaultdict(list)
    for a in cand: units[(fam(s['rows'][a]), find('row:' + a))].append(a)
    if '--one-family-kits' not in sys.argv: units = collections.OrderedDict(sorted(units.items(), key=lambda kv: kv[0][0]))
    cur = []; kits = []
    lastf = None
    for u, rows in sorted(units.items(), key=lambda kv: (kv[0][0], -len(kv[1]))):          # a group is never split across kits unless it alone exceeds --max
        if lastf not in (None, u[0]) and cur: kits.append(cur); cur = []      # a family change closes the kit
        lastf = u[0]
        for i in range(0, len(rows), mx):
            part = rows[i:i + mx]
            if len(cur) + len(part) > mx and cur: kits.append(cur); cur = []
            cur += part
            if len(cur) >= mn: kits.append(cur); cur = []
    if cur and (len(cur) >= int(opt('--tail', '5')) or '--force-tail' in sys.argv): kits.append(cur)
    for kit, k in s['kits'].items():                      # a kit whose build failed outright is built again
        if k['status'] == 'build_failed': ok = build(kit, s); save(s); print(kit, k['status'], 'rebuilt, proven', len(k.get('proven', [])), 'moves', k.get('moves'), flush=True)
    base = len(s['kits'])
    for i, rows in enumerate(kits):
        kit = '%s%s_%d' % (C.PREFIX, tag, base + i + 1); s['kits'][kit] = dict(rows=rows, status='planned')
        for a in rows: s['rows'][a]['kit'] = kit
        save(s); ok = build(kit, s); save(s); k = s['kits'][kit]
        print(kit, k['status'], 'rows', len(rows), 'proven', len(k.get('proven', [])), 'moves', k.get('moves'), 'build_s', k.get('build_secs'), flush=True)

def gate():
    """one kit at a time on the current origin head. A stop drops every row the logs attribute (all at once), then rebuild and gate again:
    at most 2 re-gates a kit. A moved head rebuilds the kit and does not count as a re-gate (at most 4 times)."""
    C.require_guard(); s = load(); only = opt('--kit')
    for kit, k in s['kits'].items():
        if k['status'] != 'built' or (only and kit != only): continue
        regates = 0; moved = 0
        while True:
            t0 = time.time(); q = sh(['bash', C.GATE_SLOT, AD + '/gd_gate.sh', kit] if C.GATE_SLOT else ['bash', AD + '/gd_gate.sh', kit]); k['gate_secs'] = round(time.time() - t0)
            log = WORK + '/gate/%s.log' % kit; txt = open(log).read() if os.path.exists(log) else ''
            if 'HEAD_MOVED' in q.stdout:
                moved += 1
                if moved > 4: k['status'] = 'gate_stopped'; k['gate_stop'] = 'head moved 5 times'; break
                build(kit, s); save(s)
                if k['status'] != 'built': break
                continue
            OUT = KITS + '/' + kit
            if ('KIT_%s_GATES_PASS' % kit).upper() in txt[-400:].upper():
                k['base'] = open(WORK + '/kitwork/%s/BASE' % kit).read().strip()   # (P3) gd_gate may have moved BASE to the tip
                open(OUT + '/logs/gate_%s.log' % kit, 'w').write(txt)
                r = OUT + '/README.md'; t = open(r).read().replace('GATE_LINE', 'Gated at %s: `KIT_%s_GATES_PASS`, %d s (`logs/gate_%s.log`).' % (k['base'], kit, k['gate_secs'], kit)); open(r, 'w').write(t)
                k['status'] = 'GATES_PASS'; break
            tail = '\n'.join(txt.splitlines()[-25:]); own = set(k['proven']); plans = json.load(open(OUT + '/logs/PLAN.json'))['plans']
            back = {x: p['addr'] for p in plans for x in [p['addr'], p['parent']] + p['fixes']}; back.update({a: a for a in own})
            hit = [back[x] for x in re.findall(r'\b[0-9a-f]{8}\b', tail.lower()) if x in back and back[x] in own]
            if 'CHAIN_STOP census' in tail:                # step 3b: only the lines the census flags RESIDUAL are at fault
                hit = [back[m.group(1)] for m in re.finditer(r'(?m)^\S+\t([0-9a-f]{8})\t.*\tRESIDUAL$', txt) if back.get(m.group(1)) in own]
            if 'CHAIN_STOP regrade' in tail:               # step 4: the rows whose grade or behaviour test is not MATCH / RELOCATION_MATCH + PASS
                for f in glob.glob(WORK + '/gate/%s/vland_*.log' % kit):
                    for m in re.finditer(r'(?m)^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s', open(f).read()):
                        if m.group(2) != 'WARN' and (m.group(2) not in ('MATCH', 'RELOCATION_MATCH') or m.group(3) != 'PASS') and back.get(m.group(1)) in own:
                            hit.append(back[m.group(1)]); tail += '\n' + m.group(0)
            hit = sorted(set(hit)); k['gate_stop'] = tail[-600:]
            if regates == 2 or not hit: k['status'] = 'gate_stopped'; break
            regates += 1; k.setdefault('dropped', []).extend(hit)
            for d in hit: s['rows'][d]['proof'] = dict(ok=False, reason='gate_stop', detail=tail[-300:]); s['rows'][d]['kit'] = None
            s['log'].append('%s: dropped %s after a gate stop (re-gate %d)' % (kit, ' '.join(hit), regates)); build(kit, s); save(s)
            if k['status'] != 'built': break
        save(s); print(kit, k['status'], 'gate_s', k.get('gate_secs'), 'dropped', k.get('dropped', []), flush=True)

def report():
    s = load(); R = s['rows']; c = collections.Counter(r['route'] for r in R.values())
    L = ['# Run %s' % os.path.basename(RUN), '', 'rows in: %d; routes: %s' % (len(R), dict(c)),
         'proven (pre-proof): %d; in a passing kit: %d' % (sum(1 for r in R.values() if r['proof'] and r['proof'].get('ok')), sum(len(k.get('proven', [])) for k in s['kits'].values() if k['status'] == 'GATES_PASS')), '', '## Kits']
    for kit, k in s['kits'].items(): L.append('- %s: %s, base %s, rows proven %d of %d, moves %s, build %s s, gate %s s, dropped %s' % (kit, k['status'], k.get('base'), len(k.get('proven', [])), len(k['rows']), k.get('moves'), k.get('build_secs'), k.get('gate_secs'), k.get('dropped', [])))
    fr = collections.Counter((r['route'], (r['proof'] or {}).get('reason')) for r in R.values() if r['proof'] and not r['proof'].get('ok'))
    L += ['', '## Failures by reason'] + ['- %s %s: %d' % (rt, why, n) for (rt, why), n in fr.most_common()]
    t = [r['proof']['secs'] for r in R.values() if r['proof'] and 'secs' in r['proof']]
    if t: L += ['', 'pre-proof seconds a row: median %.1f, total %.0f' % (sorted(t)[len(t) // 2], sum(t))]
    open(RUN + '/REPORT.md', 'w').write('\n'.join(L) + '\n')
    with open(RUN + '/HANDBACK.tsv', 'w') as f:
        f.write('reason\taddress\tnew_symbol\tunit\troute\tdetail\n')
        for a, r in sorted(R.items(), key=lambda kv: (str((kv[1]['proof'] or {}).get('reason')), kv[0])):
            if r['route'] == 'R' and not r['proof']: f.write('route_r_not_proven_yet\t%s\t%s\t%s\tR\tshape %s: run prove_r\n' % (a, r['dec']['new_symbol'], r['dec']['unit'], r['dec'].get('shape')))
            if r['proof'] and not r['proof'].get('ok'): f.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (r['proof'].get('reason'), a, r['dec']['new_symbol'], r['dec']['unit'], r['route'], str(r['proof'].get('detail', '')).replace('\t', ' ').replace('\n', ' ')[:300]))
    print('\n'.join(L))

def rebuild(kit):
    C.require_guard(); s = load(); build(kit, s); save(s); k = s['kits'][kit]; print(kit, k['status'], 'proven', len(k.get('proven', [])), 'moves', k.get('moves'), 'dropped', k.get('dropped', []))
def compiler_env():
    """prove / pack / gate / rebuild / all compile: source FABLE_VC71_ENV once (re-exec under bash), then put the settings back on top."""
    if not C.VC71_ENV or os.environ.get('P5_VC71_LOADED') == '1': return
    import shlex
    keep = ' '.join('%s=%s' % (k, shlex.quote(v)) for k, v in C.exports().items())
    cmd = 'source %s >/dev/null 2>&1 || { echo "FABLE_VC71_ENV failed"; exit 9; }; export %s W=%s P5_VC71_LOADED=1; exec %s' % (
        shlex.quote(C.VC71_ENV), keep, shlex.quote(C.ROOT), ' '.join(shlex.quote(x) for x in [sys.executable, os.path.abspath(sys.argv[0])] + sys.argv[1:]))
    os.execvp('bash', ['bash', '-c', cmd])
st = sys.argv[2]
if st in ('prove', 'prove_r', 'pack', 'gate', 'rebuild', 'all'): compiler_env()
if st == 'rebuild': rebuild(sys.argv[3]); sys.exit(0)
if st == 'init': init(sys.argv[3])
elif st == 'all': init(sys.argv[3]); triage(); prove_r(); prove(); pack(); gate(); report()
else: dict(triage=triage, prove=prove, prove_r=prove_r, pack=pack, gate=gate, report=report)[st]()
