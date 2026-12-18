#!/usr/bin/env python3
"""pipeline.py RUN <stage> [options] : symbol map decisions -> triage -> route -> per-row pre-proof -> kit packing -> gate.  See README.md.

  init PLAN.tsv|LEADS.tsv [--family E1,E3] [--unit U] [--shape S] [--match ADDR_REGEX] [--limit N]   take decisions into RUN/STATE.json:
              map_to_decisions.py PLAN.tsv columns, or a MAP_LEADS file (address current_symbol proposed_symbol basis evidence shape;
              unit / family / rows_touched are read from plan5/assign/<lane>/)
  triage      route each decision: G (??_G recipe), A (autoport member / signature port), R (plain respell), H (hand-back); claimed
              addresses (reserved.py) are refused here
  prove       per-row pre-proof, nothing kept: G = emitter survey + thin-row plan (leafeq, every emitter comdat_cmp IDENTICAL);
              A = autoport survey run (leaf equal to HEAD under the new name). Resumable: a row with a result is not run again
  pack        group proven rows by unit into kits (--min 20 --max 40), build each with respell_batch (prep / build --headers --hand:
              rename equality or leafeq per row, tracker check), write README / DECISIONS, run the reservation check
  gate        land_check on the current origin/FullDecomp head, one kit at a time; on a stop that names a row, that row is dropped,
              the kit rebuilt and gated once more (the drop is logged)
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
        if not os.path.exists('%s/rebuild/include/engine/%s.h' % (W, q['cls'].split('::')[-1])): H('no_shared_header'); continue
        r['route'] = 'A'
    save(s); print('triage:', dict(collections.Counter(r['route'] for r in s['rows'].values())))

def set_leaf(path, sym):
    t = open(path, newline='', errors='replace').read(); n = re.sub(r'(?m)^(//\s*Leaf:\s*)\S+', lambda m: m.group(1) + sym, t, count=1)
    if n != t: open(path, 'w', newline='').write(n)
def regrade(out, addrs, wt):
    """land_check step 4 on the worktree as it stands (pl_regrade.py): {'ok': [...], 'bad': {addr: reason}}"""
    q = sh([sys.executable, HERE + '/pl_regrade.py', out] + list(addrs), cwd=wt); l = [x for x in q.stdout.splitlines() if x.startswith('{')]
    return json.loads(l[-1]) if l else dict(ok=[], bad={a: 'regrade tool: ' + (q.stdout + q.stderr)[-200:] for a in addrs})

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
    k['proven'] = [a for a in rows if a in own]; k['left'] = {l[0]: l[-1][:200] for l in left if l[0] in rows and l[0] not in own}
    for a, why in k['left'].items(): s['rows'][a]['proof'] = dict(ok=False, reason='respell_batch: ' + re.sub(r'[?@][^ ]*|\b[0-9a-f]{8}\b', '', why)[:80].strip(), detail=why); s['rows'][a]['kit'] = None
    k['base'] = open(WORK + '/kitwork/%s/BASE' % kit).read().strip(); k['moves'] = len(open(OUT + '/EXPECTED_MOVES.tsv').read().splitlines()) - 1
    q = sh([sys.executable, HERE + '/pl_finish.py', OUT, kit, k['base'], ST]); k['reserved'] = q.stdout.strip().splitlines()[-1] if q.stdout.strip() else q.stderr[-200:]
    dc = sh([sys.executable, 'rebuild/candidates/manual/naming/plan5/tools/decisions_check.py', '--pending', OUT + '/DECISIONS.tsv'], cwd=W)   # the kit's own decisions, at this head and ledger
    k['decisions_check'] = (dc.stdout.strip().splitlines() or ['?'])[-1][:200]; open(OUT + '/logs/decisions_check.log', 'w').write(dc.stdout + dc.stderr)
    k['status'] = 'built' if k['reserved'] == 'RESERVED_OK' and k['proven'] and dc.returncode == 0 else 'build_refused'
    return k['status'] == 'built'

def pack():
    C.require_guard(); s = load(); mn = int(opt('--min', '20')); mx = int(opt('--max', '40')); tag = opt('--tag', os.path.basename(RUN).upper())
    units = collections.defaultdict(list)
    for a, r in sorted(s['rows'].items()):
        if r['proof'] and r['proof'].get('ok') and not r['kit']: units[r['dec']['unit']].append(a)
    cur = []; kits = []
    for u, rows in sorted(units.items(), key=lambda kv: -len(kv[1])):          # a unit is never split across kits unless it alone exceeds --max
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
    C.require_guard(); s = load()
    for kit, k in s['kits'].items():
        if k['status'] != 'built': continue
        for attempt in (1, 2):
            t0 = time.time(); q = sh(['bash', C.GATE_SLOT, AD + '/gd_gate.sh', kit] if C.GATE_SLOT else ['bash', AD + '/gd_gate.sh', kit]); k['gate_secs'] = round(time.time() - t0)
            log = WORK + '/gate/%s.log' % kit; txt = open(log).read() if os.path.exists(log) else ''
            if 'HEAD_MOVED' in q.stdout: build(kit, s); save(s); continue
            if ('KIT_%s_GATES_PASS' % kit) in txt[-400:]:
                OUT = KITS + '/' + kit; open(OUT + '/logs/gate_%s.log' % kit, 'w').write(txt)
                r = OUT + '/README.md'; t = open(r).read().replace('GATE_LINE', 'Gated at %s: `KIT_%s_GATES_PASS`, %d s (`logs/gate_%s.log`).' % (k['base'], kit, k['gate_secs'], kit)); open(r, 'w').write(t)
                k['status'] = 'GATES_PASS'; break
            tail = '\n'.join(txt.splitlines()[-25:]); own = set(k['proven']); plans = json.load(open(KITS + '/%s/logs/PLAN.json' % kit))['plans']
            back = {x: p['addr'] for p in plans for x in [p['addr'], p['parent']] + p['fixes']}; back.update({a: a for a in own})
            hit = [back[x] for x in re.findall(r'\b[0-9a-f]{8}\b', tail.lower()) if x in back and back[x] in own]
            if 'CHAIN_STOP regrade' in tail:               # step 4: the rows whose grade or behaviour test is not MATCH / RELOCATION_MATCH + PASS
                for f in glob.glob(WORK + '/gate/%s/vland_*.log' % kit):
                    for m in re.finditer(r'(?m)^([0-9a-f]{8})\s+(\S+)\s+(\S+)\s', open(f).read()):
                        if m.group(2) != 'WARN' and (m.group(2) not in ('MATCH', 'RELOCATION_MATCH') or m.group(3) != 'PASS') and back.get(m.group(1)) in own:
                            hit.insert(0, back[m.group(1)]); tail += '\n' + m.group(0)
            k['gate_stop'] = tail[-600:]
            if attempt == 2 or not hit: k['status'] = 'gate_stopped'; break
            d = hit[0]; k.setdefault('dropped', []).append(d); s['rows'][d]['proof'] = dict(ok=False, reason='gate_stop', detail=tail[-300:]); s['rows'][d]['kit'] = None
            s['log'].append('%s: dropped %s after a gate stop' % (kit, d)); build(kit, s); save(s)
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
            if r['route'] == 'R' and not r['proof']: f.write('plain_respell_route_not_wired\t%s\t%s\t%s\tR\tshape %s: apply_tokens.py + respell_batch.py prep --auto by hand\n' % (a, r['dec']['new_symbol'], r['dec']['unit'], r['dec'].get('shape')))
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
if st in ('prove', 'pack', 'gate', 'rebuild', 'all'): compiler_env()
if st == 'rebuild': rebuild(sys.argv[3]); sys.exit(0)
if st == 'init': init(sys.argv[3])
elif st == 'all': init(sys.argv[3]); triage(); prove(); pack(); gate(); report()
else: dict(triage=triage, prove=prove, pack=pack, gate=gate, report=report)[st]()
