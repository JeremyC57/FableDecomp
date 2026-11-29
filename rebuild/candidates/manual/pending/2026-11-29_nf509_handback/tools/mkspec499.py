#!/usr/bin/env python3
"""mkspec499.py = mkspec491 + change `mixed` (per position ptr2ref / ptr2cref / cv / int; NF499).
mkspec491.py <cand.tsv (pick491)> <REFS.tsv (ref_scan489)> <change> <out spec.tsv> <out units.tsv> [--maxunit N]: NF491 unit builder.
A unit = the self + every landed row whose HEAD object names the old spelling (compiled census), minus the self. Per position of the
row (pick491 `positions`), one spec line per unit row. A unit is HELD (units.tsv verdict + reason, no spec lines) when:
  - the row carries a pick491 flag (T3 / RESERVED / LOCK / NF490 / THIN / INCL / OLDPDB / NEWNOTPDB / HDR other than CLEAN_*);
  - the census status is not REFS / NONE (TOO_MANY / NOT_COMPILED), or a locked candidate was not compiled;
  - a table witness of the old spelling (reloc_bindings) is not among the unit's rows;
  - a caller is locked by another owner, is an NF490 batch row, is in T3 / RESERVED, or is a THIN / Option S row;
  - a caller is already in an earlier unit, or is another unit's self (wave rule: the first unit taken, the rest deferred);
  - the unit has more than --maxunit rows (default 6).
Units are taken smallest census first. <change> `auto` derives cv_add / cv_drop / int per position from pick491's diffs (cv / integer waves)."""
import sys, os, re, csv, glob, collections
R = '/home/user/FableDecomp'; S = os.environ['S']
cf, rf, change, outs, outu = sys.argv[1:6]; maxu = int(sys.argv[sys.argv.index('--maxunit') + 1]) if '--maxunit' in sys.argv else 6
cand = list(csv.DictReader(open(cf), delimiter='\t'))
refs = {}
for f_ in rf.split(','):   # several REFS files: a later file overrides an earlier one (a rerun census)
    refs.update({r['symbol']: r for r in csv.DictReader(open(f_), delimiter='\t')})
cat = {}
t = open(R + '/rebuild/build_candidates.ps1', encoding='utf-8').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'\s+Module = '[^']*'\s+Source = '([^']*)'", t): cat[m.group(1)] = m.group(2)
rb = collections.defaultdict(list)
for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8'):
    f = l.rstrip('\n').split('\t')
    if len(f) >= 3: rb[f[0]].append((f[1], f[2]))
t3 = open(R + '/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8').read().lower()
res = set()
for f in glob.glob(R + '/rebuild/candidates/manual/pending/*/RESERVED.tsv'):
    res |= set(re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', open(f).read().lower()))
nf490 = {os.path.basename(p)[:8] for p in glob.glob(S + '/w22/agentHP7/batches/*/rows/*.cpp')}
def lock(a):
    p = S + '/w22/nflocks/%s/owner' % a
    o = open(p).read().strip() if os.path.exists(p) else 'released'
    return '' if o in ('released', 'NF509') else o
def thin(a):
    try: s = open(R + '/rebuild/src/compiled/' + cat[a], encoding='utf-8', errors='replace').read()
    except (OSError, KeyError): return True
    return bool(re.search(r'#include\s+"[^"]*\.cpp"', s))
def autochange(diffs, pos):
    # change 'auto' (cv / integer waves): cv_add / cv_drop when only const differs (pointee or referee const), int with the PDB scalar
    # type when a by-value integer differs; anything else -> None (the unit is held by the caller of this function)
    for d in diffs.split(' ; '):
        p_, ab = d.split(': ', 1)
        if p_ != pos: continue
        A, B = [re.sub(r'\b(class|struct|union|enum) ', '', x).strip() for x in ab.split(' -> ')]
        if re.search(r'[*&]\s*const\b', A + ' ' + B): return (None, None)
        ca, cb = A.replace('const ', '').replace(' const', ''), B.replace('const ', '').replace(' const', '')
        if ca == cb:
            na, nb = A.count('const'), B.count('const')
            return ('cv_add', '') if nb > na else ('cv_drop', '') if na > nb else (None, None)
        ints = ('char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned int', 'long', 'unsigned long', 'bool', 'signed char')
        if A in ints and B in ints: return ('int', B)
        return (None, None)
    return (None, None)
def ptrkind(diffs, pos):
    # pointer -> reference: ptr2cref when the PDB reference adds the referee const (`T *` -> `T const &`), ptr2ref when const is kept
    # (`T *` -> `T &`, `T const *` -> `T const &`), None when the PDB drops a const (held)
    for d in diffs.split(' ; '):
        p_, ab = d.split(': ', 1)
        if p_ != pos: continue
        A, B = ab.split(' -> '); ca, cb = A.count('const'), B.count('const')
        return 'ptr2ref' if ca == cb else 'ptr2cref' if cb == ca + 1 else None
    return None
def mixed(diffs, pos):
    # NF499: per position, pointer -> reference (ptr2ref / ptr2cref, None on a dropped const) else cv / integer (autochange)
    for d in diffs.split(' ; '):
        p_, ab = d.split(': ', 1)
        if p_ != pos: continue
        A_, B_ = ab.split(' -> ')
        if A_.strip().endswith('*') and B_.strip().endswith('&'): return (ptrkind(diffs, pos), '')
        return autochange(diffs, pos)
    return (None, None)
selves = {c['address'] for c in cand}
used = set(); units = []
def ksize(c):
    r = refs.get(c['old']); return len(r['addresses'].split(',')) if r and r['addresses'] else 0
for c in sorted(cand, key=lambda c: (ksize(c), c['address'])):
    a = c['address']; old, new = c['old'], c['new']; why = []
    fl = [x for x in c['flags'].split(',') if x]
    if fl: why.append('flags ' + ','.join(fl))
    r = refs.get(old)
    if not r: why.append('no census line')
    elif r['status'] not in ('REFS', 'NONE'): why.append('census ' + r['status'])
    elif r.get('locked_not_compiled'): why.append('census locked, not compiled: ' + r['locked_not_compiled'])
    callers = [x for x in (r['addresses'].split(',') if r and r['addresses'] else []) if x and x != a]
    for tg, wt in rb.get(old, []):
        if wt.lower() != a and wt.lower() not in callers: why.append('table witness %s of the old spelling not in the unit' % wt)
    for b in callers:
        if lock(b): why.append('caller %s locked by %s' % (b, lock(b)))
        if b in nf490: why.append('caller %s is an NF490 row' % b)
        if b in t3 or b in res: why.append('caller %s in T3 / RESERVED' % b)
        if thin(b): why.append('caller %s is THIN / Option S' % b)
        if b in selves: why.append('caller %s is another unit\'s self (deferred)' % b)
    if any(x in used for x in [a] + callers): why.append('a row is in an earlier unit (deferred)')
    if 1 + len(callers) > maxu: why.append('unit of %d rows (max %d)' % (1 + len(callers), maxu))
    if change == 'ptr2ref' and any(ptrkind(c['diffs'], p_) is None for p_ in c['positions'].split(',')): why.append('a position drops a const (pointer -> reference)')
    if change == 'auto' and any(autochange(c['diffs'], p_)[0] is None for p_ in c['positions'].split(',')): why.append('a position is not a cv / scalar-integer change')
    if change == 'mixed' and any(mixed(c['diffs'], p_)[0] is None for p_ in c['positions'].split(',')): why.append('a position is not a ptr2ref / ptr2cref / cv / scalar-integer change')
    units.append((a, 'HOLD' if why else 'TAKE', ','.join(callers), '; '.join(why)))
    if why: continue
    used.update([a] + callers)
with open(outs, 'w') as o:
    for a, v, cs, _ in units:
        if v != 'TAKE': continue
        c = [x for x in cand if x['address'] == a][0]
        for pos in c['positions'].split(','):
            ch, nt = (change, '') if change not in ('auto', 'mixed') else autochange(c['diffs'], pos) if change == 'auto' else mixed(c['diffs'], pos)
            if change == 'ptr2ref': ch = ptrkind(c['diffs'], pos)
            for b, role in [(a, 'self')] + [(x, 'caller') for x in cs.split(',') if x]:
                o.write('\t'.join([a, b, role, c['old'], c['new'], ch, pos, nt, R + '/rebuild/src/compiled/' + cat[b]]) + '\n')
with open(outu, 'w') as o:
    o.write('unit\tverdict\tcallers\treason\n' + ''.join('\t'.join(u) + '\n' for u in units))
print('units', len(units), 'take', sum(u[1] == 'TAKE' for u in units), 'hold', sum(u[1] == 'HOLD' for u in units))
