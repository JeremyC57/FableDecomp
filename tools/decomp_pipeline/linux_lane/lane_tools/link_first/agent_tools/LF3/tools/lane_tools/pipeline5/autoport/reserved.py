#!/usr/bin/env python3
"""reserved.py: addresses the pipeline must not touch, for the producer in FABLE_LANE (PLAN6 TOOL-2: P1, P2, P3 or CODEX; the PLAN5
letters A / C / B are aliases of P1 / P2 / P3). FABLE_LANE_ALSO (PLAN7) adds further Claude producers whose records count as own.
  Ownership (who may stage an address):
  - plan6/queue/<producer>.tsv (P1.tsv, P2.tsv, P3.tsv, codex.tsv). Addresses listed in a line's addresses_or_count column (or its
    notes) belong to that producer. Every other unit (class:, group:, module:, tail:, closed:, and every unit of codex.tsv, which has
    unit / route / count only) is mapped through plan5/assign/<letter>/ (P1 = a, P2 = c, P3 = b, CODEX = codex): the producer owns its
    assign folder's records. An explicit queue listing wins over the assign folder.
  - Without plan6/queue (an older tree), plan5/assign/<letter>/ alone, as PLAN5 did.
  refused for the producer:
  - an address another producer owns (above), and every plan5/assign/parked address no producer owns;
  - plan5/RESERVED.tsv lines (kinds address / row / header) whose `lane` column is not this producer's PLAN5 lane (today every line
    is CODEX: refused for P1 / P2 / P3, allowed for CODEX);
  - plan5/SHARED_ROWS.tsv rows whose `lanes` column does not name this producer's PLAN5 lane;
  - rows of kits that are committed but not landed (OWNERS.tsv under each FABLE_PENDING_SCAN folder; landed = every owner's self symbol
    at HEAD is the kit's), and rows of the producer's own gated kits under FABLE_KITS_OUT (GATES_PASS log, not landed); RESERVED_SKIP_KIT
    names the kit being checked or rebuilt;
  - every 0x00xxxxxx address in the FABLE_PAUSE_FILES files (optional; replaces the old hard-wired PAUSE_STATE lists).
  why(addr) -> reason text or None;  why_header(relpath) -> reason or None;  owner(addr) -> (producer, source) or None
  CLI: reserved.py [--lane L] ADDR...      one line per address
       reserved.py [--lane L] --kit KITDIR every address of OWNERS / EXPECTED_MOVES / OPTION_S / SELF_SYMBOLS / TABLE_CHANGES targets+witnesses /
                                           DECISIONS and every FILES.tsv path (row address in the file name, headers by path); last line
                                           RESERVED_OK or RESERVED_HIT
Reads only FABLE_ROOT's files and HEAD (git show); runs anywhere (no compiler)."""
import os, re, sys, glob, csv, subprocess
if __name__ == '__main__' and '--lane' in sys.argv:
    i = sys.argv.index('--lane'); os.environ['FABLE_LANE'] = sys.argv[i + 1]; del sys.argv[i:i + 2]
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); import p5cfg as C
W = C.ROOT; LANE = C.LANE; L5 = C.PLAN5_LANE; P = C.P5
_c = {}
def _assign(letter):
    for f in sorted(glob.glob(P + '/assign/%s/*.tsv' % letter.lower())):
        for r in csv.DictReader(open(f, errors='replace'), delimiter='\t'):
            a = (r.get('address') or '').lower()
            if re.fullmatch(r'[0-9a-f]{8}', a): yield a, r.get('unit') or '', f
def owners():
    """{address: (producer, source)} for every producer, from plan6/queue (else plan5/assign)"""
    if 'own' in _c: return _c['own']
    own = {}; explicit = {}
    useq = os.path.isdir(C.QUEUE)
    for prod, letter in C.PRODUCERS.items():
        units = {}
        for a, u, f in _assign(letter):
            units.setdefault(u, []).append(a); own.setdefault(a, (prod, 'plan5/assign/%s/%s' % (letter.lower(), os.path.basename(f))))
        qf = C.queue_file(prod)
        if not useq or not os.path.exists(qf): continue
        for r in csv.DictReader(open(qf, errors='replace'), delimiter='\t'):
            u = r.get('unit') or ''
            col = (r.get('addresses_or_count') or '') + ' ' + (r.get('notes') or '' if u.startswith(('class:', 'group:')) and 'see notes' in (r.get('addresses_or_count') or '') else '')
            for a in re.findall(r'(?<![0-9A-Za-z])(0[0-9a-f]{7})(?![0-9A-Za-z])', col.lower()):
                explicit[a] = (prod, 'plan6/queue/%s %s' % (os.path.basename(qf), u))
            for a in units.get(u, []): own[a] = (prod, 'plan6/queue/%s %s' % (os.path.basename(qf), u))
    own.update(explicit); _c['own'] = own; _c['source'] = 'plan6/queue' if useq else 'plan5/assign'; return own
def owner(a): return owners().get(a.lower().replace('0x', '').zfill(8))
def _load():
    if 'adr' in _c: return _c
    adr = {}; hdr = {}
    for l in open(P + '/RESERVED.tsv', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) < 3 or q[2].upper() in C.MINE5: continue
        if q[0] in ('address', 'row'): adr.setdefault(q[1].lower(), 'plan5/RESERVED.tsv %s %s %s' % (q[0], q[2], q[3] if len(q) > 3 else ''))
        elif q[0] == 'header': hdr[q[1]] = 'plan5/RESERVED.tsv header %s' % q[2]
        else: raise SystemExit('reserved.py: unknown RESERVED kind %r' % q[0])
    own = owners()
    for a, (prod, src) in own.items():
        if prod == 'CODEX': adr.setdefault(a, 'producer %s: %s' % (prod, src))   # LF1 private copy: link_first ownership overrides plan5 a/b/c (main 2026-12-19)
    for a, u, f in []:   # LF1: parked released to link_first
        if a not in own: adr.setdefault(a, 'plan5/assign/parked/%s' % os.path.basename(f))
    sr = P + '/SHARED_ROWS.tsv'
    if os.path.exists(sr):
        for r in csv.DictReader(open(sr, errors='replace'), delimiter='\t'):
            lanes = [x.strip().upper() for x in (r.get('lanes') or '').split(',')]
            if set(lanes) <= {'CODEX'}:   # LF1: only Codex-only shared rows refused
                adr.setdefault((r.get('row') or '').lower(), 'plan5/SHARED_ROWS.tsv row of lanes %s' % ','.join(lanes))
    for f in C.PAUSE_FILES:
        if not os.path.exists(f): raise SystemExit('reserved.py: FABLE_PAUSE_FILES names %s, which is missing' % f)
        for x in re.finditer(r'(?<![0-9A-Za-z_])(?:0x)?(0[01][0-9A-Fa-f]{6})(?![0-9A-Za-z])', open(f, errors='replace').read()):
            adr.setdefault(x.group(1).lower(), 'FABLE_PAUSE_FILES %s (in flight)' % f)
    selfs = {}
    for l in subprocess.run(['git', '-C', W, 'show', 'HEAD:rebuild/oracles/self_symbols.tsv'], capture_output=True, text=True, errors='replace').stdout.splitlines():   # HEAD's, not a gate run's applied copy
        q = l.split('\t')
        if len(q) > 1: selfs[q[0].lower()] = q[1]
    skip = os.environ.get('RESERVED_SKIP_KIT'); kitrows = {}
    # a kit has landed when a `land:` / `fix:` commit message on HEAD names it (the landing queue's subjects end in `(... kit <KIT>)`), or when
    # every owner's self symbol at HEAD is the one the kit lists (OWNERS column 2; some kits list the leaf there instead)
    msgs = subprocess.run(['git', '-C', W, 'log', '--format=%B%x00', 'HEAD'], capture_output=True, text=True, errors='replace').stdout.split('\0')
    landed_subj = set(re.findall(r'[A-Za-z0-9_]+', ' '.join(m for m in msgs if m.strip().startswith(('land:', 'fix:')))))
    def unlanded(f, label):
        kn = os.path.basename(os.path.dirname(f))
        if kn == skip or kn in landed_subj: return
        rows = [l.split('\t') for l in open(f, errors='replace').read().splitlines()[1:]]
        if all(selfs.get(q[0].lower()) == q[1] for q in rows if len(q) > 1): return      # landed
        for q in rows:
            if q and q[0]: adr.setdefault(q[0].lower(), '%s %s (not landed)' % (label, kn)); kitrows.setdefault(q[0].lower(), '%s %s (not landed)' % (label, kn))
    for D in C.PENDING_SCAN:
        for f in subprocess.run(['git', '-C', W, 'ls-files', D], capture_output=True, text=True).stdout.split():
            if f.endswith('/OWNERS.tsv') and os.path.exists(W + '/' + f): unlanded(W + '/' + f, 'pending kit')
    for f in glob.glob(C.KITS_OUT + '/*/OWNERS.tsv'):
        kd = os.path.dirname(f)
        if any('GATES_PASS' in open(g, errors='replace').read()[-300:] for g in glob.glob(kd + '/logs/gate_*.log')): unlanded(f, 'gated kit')
    _c.update(adr=adr, hdr=hdr, kitrows=kitrows); return _c
def why(a): return _load()['adr'].get(a.lower().replace('0x', '').zfill(8))
def why_header(rel):
    h = _load()['hdr']; rel = rel.replace('\\', '/')
    for k, v in h.items():
        if rel == k or rel.endswith('/' + k) or k.endswith('/' + rel): return v
    return None
def _edited(K):
    """(addresses the kit edits, moves, decides, books or retables; whether FILES.tsv replaces a shared header)"""
    ed = set(); hdr = False
    for n, cols in (('EXPECTED_MOVES.tsv', (0,)), ('OPTION_S.tsv', (0, 1)), ('SELF_SYMBOLS.tsv', (0,)), ('TABLE_CHANGES.tsv', (2, 3)), ('DECISIONS.tsv', (0,))):
        p = os.path.join(K, n)
        if os.path.exists(p):
            for l in open(p).read().splitlines():
                q = l.split('\t'); ed.update(q[c].lower() for c in cols if len(q) > c)
    p = os.path.join(K, 'FILES.tsv')
    if os.path.exists(p):
        for l in open(p).read().splitlines()[1:]:
            f = l.split('\t')[0]; m = re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$', f)
            if m: ed.add(m.group(1))
            elif f.startswith('rebuild/include/'): hdr = True
    return ed, hdr
def kit_report(K):
    """(hits, includer_ok). includer_ok (coordinator ruling 2026-12-18, P3_HR2_1 / 0x00402510): an address that is in the kit only as
    an unedited header includer (OWNERS.tsv, and in none of FILES / EXPECTED_MOVES / DECISIONS / TABLE_CHANGES / SELF_SYMBOLS /
    OPTION_S) of a kit that replaces a shared header is not a reservation hit: its source is the HEAD text, the header change is a
    guarded opt-in it does not define, and land_check step 4b measures every such includer equal to HEAD. Rows of another unlanded
    pending or gated kit stay hits (that kit changes the row after this gate measured it)."""
    hits = []; ok = []; seen = set(); ed, hdr = _edited(K); kr = _load()['kitrows']
    def chk(a, src):
        a = a.lower()
        if (a, src) in seen or not re.fullmatch(r'[0-9a-f]{8}', a): return
        seen.add((a, src)); r = why(a)
        if r and src == 'OWNERS.tsv' and hdr and a not in ed and a not in kr: ok.append('%s\t%s\tRESERVED_INCLUDER_OK (unedited includer; %s)' % (a, src, r)); return
        if r: hits.append('%s\t%s\t%s' % (a, src, r))
    for n, cols in (('OWNERS.tsv', (0,)), ('EXPECTED_MOVES.tsv', (0,)), ('OPTION_S.tsv', (0, 1)), ('SELF_SYMBOLS.tsv', (0,)), ('TABLE_CHANGES.tsv', (2, 3)), ('DECISIONS.tsv', (0,))):
        p = os.path.join(K, n)
        if not os.path.exists(p): continue
        for l in open(p).read().splitlines():
            q = l.split('\t')
            for c in cols:
                if len(q) > c: chk(q[c], n)
    p = os.path.join(K, 'FILES.tsv')
    if os.path.exists(p):
        for l in open(p).read().splitlines()[1:]:
            f = l.split('\t')[0]; m = re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$', f)
            if m: chk(m.group(1), 'FILES.tsv')
            elif f.startswith('rebuild/include/'):
                r = why_header(f)
                if r: hits.append('%s\tFILES.tsv\t%s' % (f, r))
    return hits, ok
def kit(K): return kit_report(K)[0]
if __name__ == '__main__':
    if sys.argv[1] == '--kit':
        h, ok = kit_report(sys.argv[2]); print('\n'.join(h + ok)) if h or ok else None; print('RESERVED_HIT %d' % len(h) if h else 'RESERVED_OK'); sys.exit(1 if h else 0)
    for a in sys.argv[1:]: print(a, why(a) or 'free')
