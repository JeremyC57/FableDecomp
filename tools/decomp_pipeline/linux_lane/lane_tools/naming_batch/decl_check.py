#!/usr/bin/env python3
"""decl_check.py: object checks and plan checks for respell_batch `build --decl` / `--gthin` (owner 2026-12-18, EXTRA_RULES "strong local
copies" rules 1 and 4; coordinator ruling 2026-12-18 on the ??_G rows).

Object checks:
  definition(obj, sym)          -> None | dict(sel, comdat, sec): the external definition of sym (sel = COMDAT selection, 0 for non-COMDAT)
  strength(obj, sym)            -> 'strong' (non-COMDAT, or COMDAT selection 1 NODUPLICATES) | 'pickany' | 'undefined'
  copy_policy(head_def, home_strength, pickany) -> '' or the refusal: rule 1 needs a strong HEAD copy; with `pickany` (rule 4, flag-scoped)
                                   a selection-2 copy (in-class / inline, pick-any) is allowed only against a strong home.
  rest_equal(head, new, gone, changed=()) -> (ok, reason): the new object is the HEAD object minus the definitions of `gone`:
      1. the defined external symbols of new == HEAD's minus `gone` minus droppable leaders (below); nothing newly defined (except a
         leader in `changed`);
      2. every section of new pairs with one of HEAD (a COMDAT section by its leader symbol, a non-COMDAT section by name and ordinal) with
         equal size, characteristics, raw bytes and relocations (offset, type, target name; `?A0x` hashes normalised); a COMDAT whose leader
         is in `changed` may differ or appear (the ??_G home: its deleting destructor now calls the base destructor);
      3. HEAD sections without a partner are only: the COMDATs of `gone`, sections associative to them (selection 5), pick-any
         COMDATs (inline functions, literals) that only the deleted body used (the new object no longer names their leader at all), and a
         non-COMDAT section of file-static data only `gone` referenced (a `static const` the deleted body read).
      Debug sections (.debug$*) are ignored. A deleted copy that sat in a non-COMDAT section fails (the section's bytes change).
  parse_link(txt) -> dict(dup, unres, fatal): the MANGLED symbols of the LNK2005 lines (the name in parentheses right before
      `already defined`, or a bare C name), of the LNK2019 / LNK2001 lines (right before `referenced in`, or at the end of the line), all
      N-normalised, and the fatal error codes.
  link_home(out, new, home, syms, head) -> (ok, reason): lnk.py (VC7.1 link.exe /DLL /NOENTRY /FORCE:UNRESOLVED, no /FORCE:MULTIPLE) of
      the new row object with the home object, in a fresh directory: the link must have run (lnk.py exit 0, a link.log written by this
      run, an output image, or LNK1169 as the only fatal error and then with LNK2005 lines); none of `syms` is defined twice or left
      unresolved; and no LNK2005 symbol is gained over the HEAD row object linked with the same home (other symbols' clashes HEAD
      already had stay the baseline: the link is not claimed clean).

Plan checks (pure, no objects):
  read_tsv(path, required)      -> (rows, err): DECL.tsv / GTHIN.tsv read by column name; a short or long row, an empty required
                                   field or a scratch path in any field is an error (checked before any build).
  plan_refusals(rows, self_of)  -> {(copy, symbol): reason}: a home equal to the copy row, a home that is itself a planned copy of the
                                   same symbol (no definer would be left), a home whose census self is not the symbol (unless the
                                   line's `home_not_self` column says why: kept as a note).
  applied(rows, skipped_path)   -> {(copy, symbol)}: the planned lines pl_decledit.py did not skip.
  drop_rows(path, bad, cols)    -> the lines whose `cols` columns name a bad row are removed (pl_decl.sh's retry), by column name.
  cross_check(decl, gthin)      -> '' or the error: a row in both files (a DECL copy that is also a ??_G pair's row, a ??_G row that is a DECL home).

  decl_check.py validate DECL.tsv [GTHIN.tsv] | drop TSV COLS ROW... | strength OBJ SYM | rest HEAD NEW SYM...
"""
import os, sys, struct, re, subprocess, shutil, csv, hashlib
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'coordinator'))
from objeq_rename import N   # noqa: E402

LIT = re.compile(r'^(\?\?_C@|__real@|__xmm@)')

def read(path):
    d = open(path, 'rb').read()
    _, nsec, _, psym, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strtab = psym + 18 * nsym
    def name8(b):
        if b[:4] == b'\0\0\0\0':
            o = struct.unpack_from('<I', b, 4)[0]; e = d.index(b'\0', strtab + o); return d[strtab + o:e].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        o = 20 + opt + 40 * i
        _, _, rsz, rptr, preloc, _, nrel, _, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        secs.append(dict(name=d[o:o + 8].rstrip(b'\0').decode('latin1'), ch=ch, raw=d[rptr:rptr + rsz] if rptr else b'', size=rsz,
                         rel=[struct.unpack_from('<IIH', d, preloc + 10 * k) for k in range(nrel)], sel=0, assoc=0, leader=None))
    syms = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8); nm = name8(d[o:o + 8])
        syms[i] = dict(name=nm, value=val, sec=sec, cls=cls, typ=typ)
        if cls == 3 and naux and sec > 0 and val == 0 and nm == secs[sec - 1]['name'] and secs[sec - 1]['ch'] & 0x1000:
            a = d[o + 18:o + 36]; secs[sec - 1]['sel'] = a[14]; secs[sec - 1]['assoc'] = struct.unpack_from('<H', a, 12)[0]
        elif sec > 0 and secs[sec - 1]['ch'] & 0x1000 and secs[sec - 1]['leader'] is None and cls in (2, 3) and not (cls == 3 and val == 0 and nm == secs[sec - 1]['name']):
            secs[sec - 1]['leader'] = N(nm)
        i += 1 + naux
    return secs, syms

def definition(path, sym):
    secs, syms = read(path); s = N(sym)
    d = [x for x in syms.values() if N(x['name']) == s and x['sec'] > 0 and x['cls'] == 2]
    if not d: return None
    sc = secs[d[0]['sec'] - 1]; cd = bool(sc['ch'] & 0x1000)
    return dict(sel=sc['sel'] if cd else 0, comdat=cd, sec=d[0]['sec'])

def strength(path, sym):
    d = definition(path, sym)
    if d is None: return 'undefined'
    return 'strong' if not d['comdat'] or d['sel'] == 1 else 'pickany'

def same_but_selection(cmp_out):
    """True when comdat_cmp.py output differs only in the COMDAT selection line: every other field line reads 'same' and the selection
    line is the only DIFF (rule 4: a pick-any copy against a strong home)"""
    L = [l for l in cmp_out.splitlines() if l and not l.startswith(' ') and '\t' in l]
    if not L or not any(l.startswith('selection') for l in L): return False
    return all(l.split('\t')[-1] == 'same' for l in L if not l.startswith('selection'))

def copy_policy(head_def, home_strength, pickany=False):
    """'' when the HEAD copy may become a declaration: a strong copy (rule 1), or with `pickany` (rule 4) a selection-2 copy against a strong
    home. A pick-any copy against a pick-any home stays (not a link blocker); any other selection is refused."""
    if head_def is None: return 'HEAD does not define the symbol'
    if not head_def['comdat'] or head_def['sel'] == 1: return ''
    if not pickany: return 'HEAD copy is pick-any (selection %d), not a strong definition (rule 1 needs a strong copy; rule 4 needs --pickany)' % head_def['sel']
    if head_def['sel'] != 2: return 'HEAD copy is COMDAT selection %d (rule 4 takes selection 2 only)' % head_def['sel']
    if home_strength != 'strong': return 'rule 4: the home is %s, not strong (a pick-any copy against a pick-any home stays)' % home_strength
    return ''

def _key(secs):
    out = {}; seen = {}
    for i, s in enumerate(secs):
        if s['name'].startswith('.debug$'): continue
        if s['ch'] & 0x1000: k = ('C', s['name'], s['leader'] or ('#assoc', secs[s['assoc'] - 1]['leader'] if s['assoc'] else None))
        else: seen[s['name']] = seen.get(s['name'], 0) + 1; k = ('S', s['name'], seen[s['name']])
        n = 1
        while k + (n,) in out: n += 1
        out[k + (n,)] = i
    return out

def _static_only_for(hs, hy, i, gone, nref):
    """HEAD's non-COMDAT section i holds only file-static symbols (a `static const` table, say) that the new object never names, and every
    HEAD relocation into it comes from a COMDAT of `gone`: it went with the deleted copies"""
    own = [y for y in hy.values() if y['sec'] == i + 1 and y['name'] != hs[i]['name']]
    if not own or any(y['cls'] != 3 or N(y['name']) in nref for y in own): return False
    refs = [s for s in hs if any(hy[x]['sec'] == i + 1 for _, x, _ in s['rel'])]
    return all(s['ch'] & 0x1000 and s['leader'] in gone for s in refs) and bool(refs)

def rest_equal(head, new, gone, changed=()):
    gone = {N(x) for x in gone}; chg = {N(x) for x in changed}
    hs, hy = read(head); ns, ny = read(new)
    dfn = lambda sy: {N(x['name']) for x in sy.values() if x['sec'] > 0 and x['cls'] == 2}
    hd, nd = dfn(hy), dfn(ny)
    if nd - hd - chg: return False, 'newly defined: %s' % sorted(nd - hd - chg)[0][:90]
    hk, nk = _key(hs), _key(ns); nref = {N(x['name']) for x in ny.values()}
    for k, i in hk.items():
        if k not in nk:
            s = hs[i]; ld = s['leader'] if isinstance(s['leader'], str) else None
            al = s['leader'] if ld is None and s['assoc'] else None
            if ld in gone or (isinstance(k[2], tuple) and k[2][1] in gone): continue
            if ld and s['sel'] not in (0, 1) and ld not in nref: continue   # a pick-any COMDAT only the deleted body used (the new object no longer names it)
            if s['assoc'] and isinstance(k[2], tuple) and hs[s['assoc'] - 1]['sel'] not in (0, 1) and k[2][1] not in nref: continue
            if k[0] == 'S' and _static_only_for(hs, hy, i, gone, nref): continue   # file-static data only the deleted bodies used
            return False, 'HEAD section %s (%s) is gone' % (s['name'], (ld or str(al))[:80])
    lost = hd - nd - gone
    pick = {hs[x['sec'] - 1]['leader'] for x in hy.values() if x['sec'] > 0 and hs[x['sec'] - 1]['ch'] & 0x1000 and hs[x['sec'] - 1]['sel'] not in (0, 1)}
    lost = {x for x in lost if not (x in pick and x not in nref)}
    if lost: return False, 'no longer defined: %s' % sorted(lost)[0][:90]
    lead = lambda k: k[2] if isinstance(k[2], str) else (k[2][1] if isinstance(k[2], tuple) else None)
    for k, j in nk.items():
        if lead(k) in chg: continue   # the allowed-to-differ COMDAT (and its associative sections)
        if k not in hk: return False, 'new section %s %s' % (k[1], str(k[2])[:80])
        a, b = hs[hk[k]], ns[j]
        if (a['size'], a['ch'], a['raw']) != (b['size'], b['ch'], b['raw']): return False, 'section %s %s differs (size/characteristics/bytes)' % (k[1], str(k[2])[:70])
        ra = [(o, t, N(hy[x]['name'])) for o, x, t in a['rel']]; rb = [(o, t, N(ny[x]['name'])) for o, x, t in b['rel']]
        if ra != rb: return False, 'section %s %s relocations differ' % (k[1], str(k[2])[:70])
    return True, ''

# ---------- link
_DUP = (re.compile(r'LNK2005: .*?\(([^()\s]+)\) already defined'), re.compile(r'LNK2005: (\S+) already defined'))
_UNR = (re.compile(r'unresolved external symbol .*?\(([^()\s]+)\) referenced in'), re.compile(r'unresolved external symbol (\S+) referenced in'),
        re.compile(r'unresolved external symbol .*?\(([^()\s]+)\)\s*$'), re.compile(r'unresolved external symbol ([^\s"]+)\s*$'))

def _first(pats, line):
    for p in pats:
        m = p.search(line)
        if m: return m.group(1)
    return None

def parse_link(txt):
    dup, unres, fatal = set(), set(), []
    for l in (txt or '').splitlines():
        if 'LNK2005' in l:
            x = _first(_DUP, l)
            if x: dup.add(N(x))
        elif 'LNK2019' in l or 'LNK2001' in l:
            x = _first(_UNR, l)
            if x: unres.add(N(x))
        m = re.search(r'fatal error (LNK\d+)', l)
        if m: fatal.append(m.group(1))
    return dict(dup=dup, unres=unres, fatal=fatal)

def link_ran(txt, rc, image):
    """(ok, reason): the link ran to an end the checks can read. lnk.py exits 0 (a crash or timeout is not a link), a fatal error other than
    LNK1169 fails (missing or corrupt input, LNK1181 / LNK1107 ...), and without LNK1169 the output image must exist (an empty log with no
    image, e.g. a linker that never ran, fails); LNK1169 needs at least one LNK2005 line."""
    if rc != 0: return False, 'lnk.py exit %s' % rc
    if txt is None: return False, 'no link.log from this run'
    pl = parse_link(txt); other = [f for f in pl['fatal'] if f != 'LNK1169']
    if other: return False, 'link failed: fatal error %s' % other[0]
    if 'LNK1169' in pl['fatal']: return (True, '') if pl['dup'] else (False, 'LNK1169 with no readable LNK2005 line')
    if not image: return False, 'link wrote no output image (%s)' % ((txt.strip().splitlines() or ['empty log'])[-1][:100])
    return True, ''

def lnk_dir(base, tag, sym):
    """one fresh directory per (row, home, symbol): `<base>/lnk_<tag>_<sha1(sym)[:10]>` (pl_decl.sh copies lnk_*/link.log)"""
    return os.path.join(base, 'lnk_%s_%s' % (tag, hashlib.sha1(sym.encode('latin1', 'replace')).hexdigest()[:10]))

def _lnk(out, objs):
    lt = os.path.dirname(HERE)
    shutil.rmtree(out, ignore_errors=True); os.makedirs(out)   # never read a link.log or image of an earlier run
    try: r = subprocess.run(['python3', '-I', os.path.join(lt, 'c32x/work/lnk.py'), out] + list(objs), capture_output=True, text=True, timeout=600)
    except subprocess.TimeoutExpired: return None, 'lnk.py timed out'
    p = os.path.join(out, 'link.log')
    txt = open(p, errors='replace').read() if os.path.exists(p) else None
    ok, why = link_ran(txt, r.returncode, os.path.exists(os.path.join(out, 'lnk.dll')))
    if not ok: return None, why + ('; ' + (r.stdout + r.stderr).strip()[-120:] if r.returncode else '')
    return txt, ''

def link_home(out, new, home, syms, head=None):
    """the new row object linked with the home object: none of `syms` is defined twice (LNK2005) or left unresolved (LNK2001 / LNK2019),
    and (with `head`) the link gains no LNK2005 symbol over the HEAD row object linked with the same home."""
    want = {N(x) for x in syms}
    txt, why = _lnk(out, [new, home])
    if txt is None: return False, 'row + home link: ' + why
    pl = parse_link(txt)
    d = sorted(pl['dup'] & want)
    if d: return False, 'row + home link: LNK2005 on %s' % d[0][:120]
    u = sorted(pl['unres'] & want)
    if u: return False, 'row + home link leaves %s unresolved' % u[0][:120]
    if head:
        ht, why = _lnk(out + '_head', [head, home])
        if ht is None: return False, 'HEAD row + home link: ' + why
        g = sorted(pl['dup'] - parse_link(ht)['dup'])
        if g: return False, 'row + home link gains LNK2005 %s over HEAD' % g[0][:120]
    elif pl['dup']: return False, 'row + home link: LNK2005 %s' % sorted(pl['dup'])[0][:120]
    return True, ''

# ---------- plan checks
SCRATCH = re.compile(r'(/tmp/|/home/|/root/|scratchpad|[A-Za-z]:\\(?:tmp|Users)\\)', re.I)

def read_tsv(path, required):
    """(rows, err) by column name; every row has exactly the header's fields, the required ones non-empty, and no field names a scratch path"""
    try: f = open(path, newline='')
    except OSError as e: return [], 'cannot read %s: %s' % (path, e)
    with f:
        rd = csv.reader(f, delimiter='\t', quoting=csv.QUOTE_NONE); rows = []
        hdr = next(rd, None)
        if not hdr: return [], '%s: empty (no header line)' % path
        miss = [c for c in required if c not in hdr]
        if miss: return [], '%s: header lacks column %s' % (path, ', '.join(miss))
        for n, q in enumerate(rd, 2):
            if not q or not ''.join(q).strip(): continue
            if len(q) != len(hdr): return [], '%s line %d: %d fields, the header has %d' % (path, n, len(q), len(hdr))
            r = dict(zip(hdr, q))
            e = [c for c in required if not r[c].strip()]
            if e: return [], '%s line %d: empty %s' % (path, n, e[0])
            s = [v for v in q if SCRATCH.search(v)]
            if s: return [], '%s line %d: a scratch path in the text (%s)' % (path, n, s[0][:60])
            for c in ('copy', 'home', 'grow'):
                if c in r and not re.fullmatch(r'[0-9a-fA-F]{8}', r[c].strip()): return [], '%s line %d: %s %r is not an address' % (path, n, c, r[c][:20])
            rows.append({k: v.strip() for k, v in r.items()})
        return rows, ''

def plan_refusals(rows, self_of):
    """{(copy, symbol): reason} for DECL lines that would leave no definer or name the wrong home; notes {(copy, symbol): text} for a home
    whose census self is not the symbol but whose line says why (column home_not_self)."""
    copies = {(r['copy'].lower(), N(r['symbol'])) for r in rows}; bad = {}; notes = {}
    for r in rows:
        c, x, h = r['copy'].lower(), r['symbol'], r['home'].lower(); k = (c, x)
        if h == c: bad[k] = 'the home is the copy row itself'; continue
        if (h, N(x)) in copies: bad[k] = 'the home %s is itself a planned copy of the symbol (no definer would be left)' % h; continue
        hs = self_of(h) or ''
        if N(hs) != N(x):
            why = (r.get('home_not_self') or '').strip()
            if why: notes[k] = why
            else: bad[k] = 'the home %s census self is %s, not the symbol (give home_not_self to say why)' % (h, (hs or 'none')[:60])
    return bad, notes

def applied(rows, skipped_path):
    sk = set()
    if skipped_path and os.path.exists(skipped_path):
        for l in open(skipped_path).read().splitlines():
            q = l.split('\t')
            if len(q) >= 2: sk.add((q[0].lower(), q[1]))
    return {(r['copy'].lower(), r['symbol']) for r in rows} - sk

def drop_rows(path, bad, cols):
    """remove the data lines whose `cols` columns name a row of `bad` (by column name); returns the number removed"""
    bad = {b.lower() for b in bad}; L = open(path).read().splitlines()
    if not L: return 0
    hdr = L[0].split('\t'); ix = [hdr.index(c) for c in cols if c in hdr]
    if not ix: raise SystemExit('drop_rows: %s has none of the columns %s' % (path, ','.join(cols)))
    keep = [l for l in L[1:] if not any(i < len(l.split('\t')) and l.split('\t')[i].strip().lower() in bad for i in ix)]
    open(path, 'w').write('\n'.join([L[0]] + keep) + '\n')
    return len(L) - 1 - len(keep)

def decl_summary(rows, proven):
    """(cleared, partial): symbols whose every planned copy proved, and symbols with a proven and an unproven copy"""
    allc, gotc = {}, {}
    for r in rows: allc.setdefault(r['symbol'], set()).add(r['copy'].lower())
    for c, x in proven: gotc.setdefault(x, set()).add(c)
    return sorted(x for x in gotc if gotc[x] == allc.get(x)), sorted(x for x in gotc if gotc[x] != allc.get(x))

def cross_check(decl_rows, gthin_rows):
    """'' or the error: a DECL copy row may not also be a ??_G pair's row (its source is edited by both steps), and a ??_G row may not be a
    DECL home (it becomes a thin row of another unit)"""
    copies = {r['copy'].lower() for r in decl_rows}; homes = {r['home'].lower() for r in decl_rows}
    for r in gthin_rows:
        g, h = r['grow'].lower(), r['home'].lower()
        if g in copies or h in copies: return 'row %s is in both DECL.tsv (copy) and GTHIN.tsv' % (g if g in copies else h)
        if g in homes: return 'the ??_G row %s is a DECL home (it becomes a thin row)' % g
    return ''

HTHIN_COLS = ('home', 'parent', 'copy', 'symbol', 'edit')

def hthin_check(hrows, decl_rows=(), gthin_rows=()):
    """'' or the error for HTHIN.tsv (owner rule 3, in-place form): edit is inline / decl / none; every line of a home names one parent, one of
    its own copy rows; the parent copy is not edit decl; a home is never a copy row (of itself or another home); no row of HTHIN.tsv is also a
    DECL.tsv or GTHIN.tsv row (each source is edited by one step)"""
    par = {}; copies = {r['copy'].lower() for r in hrows}; homes = {r['home'].lower() for r in hrows}
    for r in hrows:
        h, p_, c, k = r['home'].lower(), r['parent'].lower(), r['copy'].lower(), r['edit'].strip().lower()
        if k not in ('inline', 'decl', 'none'): return 'home %s copy %s: edit %r is not inline / decl / none' % (h, c, k)
        if par.setdefault(h, p_) != p_: return 'home %s names two parents (%s, %s)' % (h, par[h], p_)
        if c == p_ and k == 'decl': return 'home %s: the parent %s cannot be edit decl (it must emit the symbol)' % (h, c)
    for h, p_ in par.items():
        if not any(r['home'].lower() == h and r['copy'].lower() == p_ for r in hrows): return 'home %s: parent %s is not one of its copy rows' % (h, p_)
    if homes & copies: return 'row %s is both a home and a copy row' % sorted(homes & copies)[0]
    other = {r['copy'].lower() for r in decl_rows} | {r['home'].lower() for r in decl_rows} | {r['grow'].lower() for r in gthin_rows} | {r['home'].lower() for r in gthin_rows}
    if (homes | copies) & other: return 'row %s is in HTHIN.tsv and in DECL.tsv / GTHIN.tsv' % sorted((homes | copies) & other)[0]
    return ''

def drop_hthin(path, bad):
    """remove every line of each home one of whose rows (home or copy) is in `bad`, and every line of each other home sharing a copy row with it"""
    bad = {b.lower() for b in bad}; L = open(path).read().splitlines()
    if not L: return 0
    hdr = L[0].split('\t'); ih, ic = hdr.index('home'), hdr.index('copy'); rows = [l.split('\t') for l in L[1:] if l.strip()]
    drop = {q[ih].lower() for q in rows if q[ih].lower() in bad or q[ic].lower() in bad}
    while True:
        dc = {q[ic].lower() for q in rows if q[ih].lower() in drop}; more = {q[ih].lower() for q in rows if q[ic].lower() in dc} - drop
        if not more: break
        drop |= more
    keep = ['\t'.join(q) for q in rows if q[ih].lower() not in drop]
    open(path, 'w').write('\n'.join([L[0]] + keep) + '\n')
    return len(rows) - len(keep)

if __name__ == '__main__':
    if sys.argv[1] == 'strength': print(strength(sys.argv[2], sys.argv[3]))
    elif sys.argv[1] == 'rest': print(rest_equal(sys.argv[2], sys.argv[3], sys.argv[4:]))
    elif sys.argv[1] == 'validate':
        dr, e = read_tsv(sys.argv[2], ('copy', 'symbol', 'home'))
        if not e and len(sys.argv) > 3 and sys.argv[3]:
            gr, e = read_tsv(sys.argv[3], ('grow', 'home'))
            e = e or cross_check(dr, gr)
        if e: sys.exit('decl_check validate: ' + e)
        print('valid')
    elif sys.argv[1] == 'validate_hthin':
        hr, e = read_tsv(sys.argv[2], HTHIN_COLS)
        dr = read_tsv(sys.argv[3], ('copy', 'symbol', 'home'))[0] if not e and len(sys.argv) > 3 and sys.argv[3] else []
        gr = read_tsv(sys.argv[4], ('grow', 'home'))[0] if not e and len(sys.argv) > 4 and sys.argv[4] else []
        e = e or hthin_check(hr, dr, gr)
        if e: sys.exit('decl_check validate_hthin: ' + e)
        print('valid')
    elif sys.argv[1] == 'drop_hthin': print('dropped %d' % drop_hthin(sys.argv[2], sys.argv[3:]))
    elif sys.argv[1] == 'drop': print('dropped %d' % drop_rows(sys.argv[2], sys.argv[4:], sys.argv[3].split(',')))
    else: sys.exit(__doc__)
