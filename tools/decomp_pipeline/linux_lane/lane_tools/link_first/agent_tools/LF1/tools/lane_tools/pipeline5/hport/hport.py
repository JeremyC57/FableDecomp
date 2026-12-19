#!/usr/bin/env python3
"""hport.py: unattended header ports for a list of open naming records (pipeline5 hport).

  hport.py plan   OUT ADDRS [--map MAP_DIR]   classify every address: a decision (OUT/<producer>/PLAN.tsv) or a refusal (OUT/REFUSED.tsv)
  hport.py run    OUT [--min 6] [--max 12] [--tag T] [--only P1,P2] [--until STAGE]
                                              per producer: pipeline.py init, triage, prove_r (token respells + binder ports), prove
                                              (autoport), pack (class units), gate, report. Resets FABLE_ROOT (a scratch worktree).
  hport.py report OUT                         OUT/RESULT.tsv: one line per address: ported | refused | not_ported, with the reason

ADDRS: a file whose first column is an address (a header line starting with `address` is skipped). Nothing commits or pushes.

A record is PORTED only inside a kit whose gate passed. REFUSED reasons are the fixed list below; every other outcome is NOT_PORTED
(portable by hand, never called a refusal).

Refusal reasons (fixed list, coordinator 2026-12-18):
  held                    a T3_PORT_QUEUE line marks the address held (unit `held`, or a reason that says held / object mode)
  template_T_unproven     the target or the self names a template instance (`?$`), or the unit is a template family: never guess a T
  name_evidence_too_thin  no proven-tier symbol-map name and no tracker pdb_spelling for the address, or plan5 decisions_check fails
                          the decision (STANDIN, ONE_ADDRESS, TWO_NAMES, BASIS)
  data_record             the record is a datum or vftable (not a header port of a function row)
  reserved_or_in_flight   autoport/reserved.py refuses the address or a binder row (another producer, RESERVED, a pending kit)
  name_conflict           two spellings at the address are both PDB names: a naming kit decides first (coordinator 2026-12-18)
  edit_kind_not_ruled     the port needs a virtual in a shared header that is not a proven override (owner 2026-12-18) and whose
                          exact retail slot the declaration cannot produce (EXTRA_RULES "proven virtuals" (a): the row is in no primary
                          retail vftable of the class, or the declaration lands at another slot)
Name rule: a decision is the symbol map's proven tier (P3 / P2 / P1 / LIB) when --map is given, else the tracker's pdb_spelling under four
checks (coordinator 2026-12-18; --no-tracker-checks turns them off for audits): (1) the exact spelling is in a PDB name set, (2) a landed
witness binds it to the address (OPEN.tsv spellings, or the map's ref source), (3) no other spelling at the address is a PDB name,
(4) the spelling sits at no other address in NAMES.tsv. Every decision is then checked by plan5/tools/decisions_check.py before any
row is edited. No name is made up here."""
import csv, glob, gzip, json, os, re, subprocess, sys, collections
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); P5DIR = os.path.dirname(HERE)
sys.path.insert(0, P5DIR); import p5cfg as C   # noqa: E402
csv.field_size_limit(10 ** 9)
W = C.ROOT; N = W + '/rebuild/candidates/manual/naming'
PROD = {'a': 'P1', 'c': 'P2', 'b': 'P3'}; LANE5 = {'P1': 'A', 'P2': 'C', 'P3': 'B'}
OPEN = {'standin', 'split_unknown', 'split_fixable', 'rtti_identified', 'rtti_conflict', 'split_pdb_multi', 'catalog_standin', 'agree_unverified', 'unmeasured'}
RULED = ('virtual_slot_unproven', 'virtual_slot_mismatch')   # EXTRA_RULES proven virtuals (a): the retail slot cannot be placed exactly
def opt(n, d=None): return sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
def tsv(p): return list(csv.DictReader(open(p, encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE))
def tail(s):
    i = s.find('@@'); return s[i + 2:] if i >= 0 else ''

def plan(out, addrs):
    os.makedirs(out, exist_ok=True)
    want = [l.split('\t')[0].strip().lower().replace('0x', '') for l in open(addrs) if l.strip() and not l.startswith('address')]
    st = out + '/status'; os.makedirs(st, exist_ok=True)
    subprocess.run([sys.executable, 'tools/decomp_pipeline/naming_status.py', '--out', st], cwd=W, check=True, capture_output=True)
    names = {r['address']: r for r in tsv(st + '/NAMES.tsv')}; opn = {r['target']: r for r in tsv(st + '/OPEN.tsv')}
    asg = {}
    for lane in 'abc':
        for f in sorted(glob.glob('%s/plan5/assign/%s/*.tsv' % (N, lane))):
            for r in tsv(f): asg.setdefault(r['address'], dict(r, lane=lane))
    codex = set()
    for f in sorted(glob.glob('%s/plan5/assign/codex/*.tsv' % N)):
        for rr in tsv(f): codex.add(rr['address'])
    m = {}
    if opt('--map'):
        for f in sorted(glob.glob(opt('--map') + '/map_part*.tsv.gz')):
            for r in csv.DictReader(gzip.open(f, 'rt'), delimiter='\t', quoting=csv.QUOTE_NONE): m[r['address']] = r
    held = set()
    for r in tsv(N + '/T3_PORT_QUEUE.tsv'):
        if (r.get('unit') or '').strip() == 'held' or re.search(r'\bheld\b|object mode', r.get('reason') or ''):
            held |= {x.lower() for x in re.findall(r'0x([0-9a-fA-F]{8})', r.get('address') or '')}
    byname = collections.defaultdict(set)
    for r in names.values():
        if r.get('symbol'): byname[r['symbol']].add(r['address'])
    pdbc = {}
    def in_pdb(sym):
        """the exact decorated name is a whole field of a PDB name set (ghidra_out: Ego_r, FableWin, Ego_d carved)"""
        if sym not in pdbc:
            pdbc[sym] = False
            for f in ('egor_pdb_names.tsv', 'fablewin_pdb_names.tsv', 'egod_carved_names.tsv'):
                p = '%s/ghidra_out/%s' % (W, f)
                if not os.path.exists(p): continue
                o = subprocess.run(['grep', '-F', '--', sym, p], capture_output=True, text=True, errors='replace').stdout
                if any(sym in re.split(r'[\t ]', l) for l in o.splitlines()): pdbc[sym] = True; break
        return pdbc[sym]
    ref = []; dec = collections.defaultdict(list)
    for a in want:
        r = asg.get(a); x = names.get(a)
        if not r:   # LF1 private copy: link_first ownership overrides plan5 assign a/b/c/parked/truth; codex stays Codex's (main 2026-12-19)
            if a in codex: ref.append((a, 'reserved_or_in_flight', 'plan5/assign/codex')); continue
            r = dict(lane='a', family='LF_link_first', unit='address:' + a, self_symbol=(names.get(a) or {}).get('symbol', ''), rows_touched=a)
        if not x or x.get('status') not in OPEN: ref.append((a, 'not_open', 'tracker status %s' % (x or {}).get('status'))); continue
        prod = PROD[r['lane']]; q = opn.get(a, {}); mx = m.get(a, {}); fam = r['family'].split('_')[0]; cur = r.get('self_symbol', '')
        mname = mx.get('name', '') if mx.get('tier') in ('P3', 'P2', 'P1', 'LIB') and not mx.get('name', '').startswith('static ') else ''
        tgt = mname or q.get('pdb_spelling', '') or q.get('rtti', '')
        if a in held: ref.append((a, 'held', 'T3_PORT_QUEUE held line')); continue
        if mx.get('kind') == 'data' or fam in ('C3', 'D3', 'B7', 'C2', 'D2'): ref.append((a, 'data_record', 'family %s' % fam)); continue
        if tgt and not mname and '--no-tracker-checks' not in sys.argv:      # coordinator ruling 2026-12-18: a tracker spelling names a port only with four checks
            sp = [re.match(r'^(\S+) \((.*)\)$', x.strip()) for x in (q.get('spellings') or '').split(' || ')]; sp = [(m.group(1), m.group(2)) for m in sp if m]
            same = lambda x: x == tgt or (len(x) >= 150 and tgt.startswith(x))       # OPEN.tsv cuts long spellings
            others = [x for x, _ in sp if not same(x) and in_pdb(x)]
            why = None
            if not q.get('pdb_spelling'): why = ('name_evidence_too_thin', 'RTTI-only name, no PDB spelling')
            elif not in_pdb(tgt): why = ('name_evidence_too_thin', '(1) the spelling is in no PDB name set')
            elif not (any(same(x) for x, _ in sp) or q.get('self_leaf') == tgt or 'ref' in (mx.get('sources') or '')): why = ('name_evidence_too_thin', '(2) no landed witness binds the spelling to this address (OPEN.tsv spellings, symbol map ref)')
            elif others: why = ('name_conflict', '(3) another spelling at this address is a PDB name: %s' % others[0][:80])
            elif byname.get(tgt, {a}) - {a}: why = ('name_evidence_too_thin', '(4) the spelling also sits at 0x%s in NAMES.tsv' % sorted(byname[tgt] - {a})[0])
            if why: ref.append((a, why[0], 'tracker pdb_spelling: ' + why[1])); continue
        if not tgt: ref.append((a, 'name_evidence_too_thin', 'no proven-tier map name, no tracker pdb_spelling or RTTI name (family %s)' % fam)); continue
        proven = bool(mname or q.get('pdb_spelling'))   # a PDB spelling proves every T it names; only an unproven instance is refused
        if fam in ('C5', 'C6', 'D5', 'D5b', 'D7', 'B8', 'D4') or (not proven and ('<' in (r.get('unit') or '') or '?$' in tgt or '?$' in cur)):
            ref.append((a, 'template_T_unproven', 'template family %s' % fam if proven else 'template instance with no PDB spelling')); continue
        if not tgt.startswith('?'): ref.append((a, 'data_record', 'target %s is not a C++ function name' % tgt[:60])); continue
        if re.match(r'\?\?_[GE7]', tgt): ref.append((a, 'edit_kind_not_ruled', 'compiler-generated target %s' % tgt[:60])); continue
        shape = 'binders' if cur == tgt else 'token' if cur and tail(cur) == tail(tgt) else 'signature'
        basis = ('compiler' if tgt.startswith('??_') else 'sdk:vendor signature') if mx.get('tier') == 'LIB' and mname else 'pdb' if (mname or q.get('pdb_spelling')) else 'rtti'
        ev = ('symbol map %s: %s' % (mx['tier'], mx.get('sources', ''))) if mname else 'tracker pdb_spelling (naming/status OPEN.tsv)' if q.get('pdb_spelling') else 'tracker rtti'
        dec[prod].append(dict(address=a, new_symbol=tgt, basis=basis, evidence=ev, lane=LANE5[prod], unit=r.get('unit') or 'address:' + a, family=r['family'],
                              shape=shape, rows_touched=r.get('rows_touched', ''), tracker_status=x['status']))
    cols = 'address new_symbol basis evidence lane unit family shape rows_touched tracker_status'.split()
    for prod, ds in dec.items():
        d = '%s/%s' % (out, prod); os.makedirs(d, exist_ok=True)
        with open(d + '/ALL.tsv', 'w') as f: f.write('\t'.join(cols[:5]) + '\n' + ''.join('\t'.join(x[c] for c in cols[:5]) + '\n' for x in ds))
        chk = subprocess.run([sys.executable, N + '/plan5/tools/decisions_check.py', '--pending', d + '/ALL.tsv'], cwd=W, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        open(d + '/decisions_check.log', 'w').write(chk.stdout)
        bad = {}
        for l in chk.stdout.splitlines():
            if l.startswith('FAIL'):
                q = l.split('\t'); bad.setdefault(q[2], '%s %s' % (q[1], ' '.join(q[3:])[:160]))
        for x in ds:
            if x['address'] in bad: ref.append((x['address'], 'reserved_or_in_flight' if bad[x['address']].startswith('LANE') else 'name_evidence_too_thin', 'decisions_check: ' + bad[x['address']]))
        with open(d + '/PLAN.tsv', 'w') as f: f.write('\t'.join(cols) + '\n' + ''.join('\t'.join(x[c] for c in cols) + '\n' for x in ds if x['address'] not in bad))
    with open(out + '/REFUSED.tsv', 'w') as f: f.write('address\treason\tdetail\n' + ''.join('%s\t%s\t%s\n' % r for r in sorted(ref)))
    open(out + '/ADDRS.txt', 'w').write('\n'.join(want) + '\n')
    print('plan: %d addresses, decisions %s, refused %s' % (len(want), {p: len(d) for p, d in dec.items()}, dict(collections.Counter(r[1] for r in ref))))

def run(out):
    mx = opt('--max', '12'); stop = opt('--until', 'report')
    for prod in opt('--only', 'P1,P2,P3').split(','):
        d = '%s/%s' % (out, prod)
        if not os.path.exists(d + '/PLAN.tsv') or len(open(d + '/PLAN.tsv').read().splitlines()) < 2: continue
        e = dict(os.environ, FABLE_LANE=prod, FABLE_KIT_PREFIX=os.environ.get('HPORT_KIT_PREFIX', 'HP_'))
        P = [sys.executable, P5DIR + '/pipeline.py', d + '/run']
        for stage in (['init', d + '/PLAN.tsv'], ['triage'], ['prove_r'], ['prove'], ['pack', '--tag', opt('--tag', os.path.basename(out)) + prod, '--min', opt('--min', '6'), '--max', mx, '--tail', '1', '--mix'], ['gate'], ['report']):
            q = subprocess.run(['nice', '-n', '10'] + P + stage, env=e, capture_output=True, text=True)
            open(d + '/run.log', 'a').write('== %s\n%s%s\n' % (' '.join(stage), q.stdout[-6000:], q.stderr[-3000:]))
            print(prod, stage[0], (q.stdout.strip().splitlines() or ['-'])[-1][:200], flush=True)
            if stage[0] in ('pack', 'gate'):      # the kit build's work dirs are regenerable and large (about 150 MB a kit)
                import shutil
                for x in glob.glob(d + '/run/kits/*/w/_work') + glob.glob(d + '/run/kits/*/rg') + glob.glob(d + '/run/tmp/*') + [C.WORK + '/gate/' + os.path.basename(x) for x in glob.glob(d + '/run/kits/*')]: shutil.rmtree(x, ignore_errors=True)
            if stage[0] == stop: break
    report(out)

def report(out):
    res = {}
    for r in (tsv(out + '/REFUSED.tsv') if os.path.exists(out + '/REFUSED.tsv') else []): res[r['address']] = ('refused' if r['reason'] != 'not_open' else 'not_open', r['reason'], r['detail'], '')
    for prod in ('P1', 'P2', 'P3'):
        sp = '%s/%s/run/STATE.json' % (out, prod)
        if not os.path.exists(sp): continue
        s = json.load(open(sp))
        for a, r in s['rows'].items():
            if a in res: continue
            k = s['kits'].get(r.get('kit') or '', {}); p = r.get('proof') or {}; why = str(p.get('reason') or ''); det = str(p.get('detail', ''))[:300].replace('\t', ' ').replace('\n', ' ')
            if r.get('kit') and k.get('status') == 'GATES_PASS' and a in k.get('proven', []) and a in k.get('moved', k.get('proven', [])): res[a] = ('ported', '', det, r['kit'])
            elif r.get('kit') and k.get('status') == 'GATES_PASS' and a in k.get('proven', []): res[a] = ('not_ported', 'self ported and gated, but the tracker record does not move (a binder row still carries a stand-in)', det, r['kit'])
            elif why.startswith('claimed') or 'reserved' in why: res[a] = ('refused', 'reserved_or_in_flight', why + ' ' + det, '')
            elif any(v in why or v in det for v in RULED): res[a] = ('refused', 'edit_kind_not_ruled', why + ' ' + det, '')
            elif p.get('ok') and r.get('kit'): res[a] = ('not_ported', 'proven, kit %s %s' % (r['kit'], k.get('status')), det, r['kit'])
            elif p.get('ok'): res[a] = ('not_ported', 'proven, not packed', det, '')
            else: res[a] = ('not_ported', why or 'route %s unproven' % r.get('route'), det, r.get('kit') or '')
    want = open(out + '/ADDRS.txt').read().split()
    with open(out + '/RESULT.tsv', 'w') as f:
        f.write('address\toutcome\treason\tkit\tdetail\n')
        for a in want:
            o = res.get(a, ('not_ported', 'no pipeline record', '', '')); f.write('%s\t%s\t%s\t%s\t%s\n' % (a, o[0], o[1], o[3], o[2]))
    c = collections.Counter(res.get(a, ('not_ported',))[0] for a in want); n = c['ported'] + c['not_ported']
    print('result: %s; ported %d of %d portable rows (%.0f %%)' % (dict(c), c['ported'], n, 100.0 * c['ported'] / max(1, n)))
    short = lambda t: re.sub(r'[?@][^ ]*|\b[0-9a-f]{8}\b', '', t)[:70]
    for (o, why), k in collections.Counter((res.get(a, ('not_ported', '?'))[0], short(res.get(a, ('', 'no pipeline record'))[1])) for a in want).most_common(): print('  %3d %s %s' % (k, o, why))

if __name__ == '__main__':
    cmd = sys.argv[1]; out = os.path.abspath(sys.argv[2])
    if cmd == 'plan': plan(out, sys.argv[3])
    elif cmd == 'run': run(out)
    elif cmd == 'report': report(out)
    else: raise SystemExit(__doc__)
