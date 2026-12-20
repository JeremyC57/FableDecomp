#!/usr/bin/env python3
"""finish_cx1.py KIT KDIR : write README.md + DECISIONS.tsv for an CX1 hand kit. KDIR/META.json: title, cls, header, evidence (per-address dict or str), notes (list), stand_in"""
import sys, os, json, csv
kit, kd = sys.argv[1], sys.argv[2]; O = os.environ['FABLE_KITS_OUT'] + '/' + kit
m = json.load(open(kd + '/META.json')); base = open(os.environ['FABLE_P5_WORK'] + '/kitwork/%s/BASE' % kit).read().strip()
rows = [l.split('\t') for l in open(kd + '/KIT.tsv').read().splitlines()[1:]]
mv = [l.split('\t') for l in open(O + '/EXPECTED_MOVES.tsv').read().splitlines()[1:]]
ren = [l.split('\t') for l in open(O + '/RENAME.tsv').read().splitlines()[1:]]
old = {r[2]: r[0] for r in ren if len(r) > 3 and 'the self' in r[3]}   # CX1k: the self line names the old spelling (a row's last RENAME line may be a callee)
for r in ren: old.setdefault(r[2], r[0])
import re as _re0   # CX1d: binder rows (kit address = the call target) take the old binder spelling from the RENAME note
for r in ren:
    _t = _re0.search(r'reference to 0x([0-9A-Fa-f]{8})', r[3] if len(r) > 3 else '')
    if _t: old.setdefault(_t.group(1).lower(), r[0])
ev = m['evidence']

# oracle names (rebuild/oracles/auto-re-candidates.tsv column name): the row's qualified PDB name where HEAD's differs (tracker reads it)
import subprocess, re as _re
W = os.environ['FABLE_ROOT']; orc = {}
for l in open(W + '/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: orc[q[0].lower()] = q[1]
oe = []
for r in rows:
    dm = subprocess.run(['llvm-undname', r[5]], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    mt = _re.search(r'([A-Za-z_][\w:]*::~?\w+)\(', dm) or _re.search(r'(?:__\w+ )([A-Za-z_]\w*)\(', dm)
    if not mt: continue
    new = mt.group(1); oname = orc.get(r[0])
    if oname is not None and oname != new and '::Unwind@' not in oname: oe.append((r[0], 'name', oname, new))   # CX1f: an EH funclet row keeps its Unwind@ oracle name (vland grades it as a funclet slice by that name)
# anonymous-namespace targets: respell_batch writes one table add per caller (one path hash each); apply_table keys them without the hash and
# stops on the second ("MISS dup add"). Keep the first add per (hash-free symbol, target).
_tc = O + '/TABLE_CHANGES.tsv'
if os.path.exists(_tc):
    _L = open(_tc).read().splitlines(); _seen = set(); _out = []; _drop = []
    for _l in _L:
        _q = _l.split('\t')
        if _q[0] == 'add' and '@?A0x' in _q[1]:
            _k = (_re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', _q[1]), _q[2])
            if _k in _seen: _drop.append(_q[1]); continue
            _seen.add(_k)
        _out.append(_l)
    if _drop:
        open(_tc, 'w').write('\n'.join(_out) + '\n'); print('TABLE_DEDUP', _drop)
if os.environ.get('CX1_POST'):
    oe = [tuple(l.split('\t')) for l in open(O + '/ORACLE_EDITS.tsv').read().splitlines()[1:] if l]
else:
  _hin = os.path.join(sys.argv[2], 'ORACLE_EDITS.in')   # hand lines (template names the demangle regex skips)
  if os.path.exists(_hin):
    _have = {x[0] for x in oe}
    oe += [tuple(l.split('\t')) for l in open(_hin).read().splitlines() if l and l.split('\t')[0] not in _have]
  with open(O + '/ORACLE_EDITS.tsv', 'w') as f:
    f.write('address\tfield\told\tnew\n' + ''.join('\t'.join(x) + '\n' for x in oe))
with open(O + '/DECISIONS.tsv', 'w') as f:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    bs = m.get('basis', {})
    for r in rows: f.write('%s\t%s\t%s\t%s\tCODEX\n' % (r[0], r[5], bs.get(r[0], 'pdb') if isinstance(bs, dict) else bs, ev[r[0]] if isinstance(ev, dict) else ev))
nrows = len([l for l in open(O + '/rows.txt').read().split() if l])   # staged rows (the kit's rows.txt), not KIT.tsv targets
gl = m.get('gate', 'GATE_LINE')
def _left_txt():   # CX1d: count LEFT.tsv data lines instead of a fixed '0 lines'
    L = [l.split('\t') for l in open(O + '/LEFT.tsv').read().splitlines()[1:] if l.strip()]
    if not L: return '**Left.** 0 lines (LEFT.tsv).'
    return '**Left.** %d line%s (LEFT.tsv): ' % (len(L), '' if len(L) == 1 else 's') + '; '.join('owner 0x%s, target 0x%s (%s)' % (q[0].upper(), q[1].upper(), (q[-1] if len(q) > 2 else '')[:160]) for q in L) + '.'
t = ['# %s: %s' % (kit, m['title']), '',
     'CX1 link-first hand kit (%s)' % m.get('group','group 1, collisions') + '. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/%s.tsv`, `logs/edits.patch`). Built at %s. %s' % (kit, base, gl), '',
     '**Rows (%d).** ' % len(rows) + ', '.join('0x%s `%s` (was `%s`)' % (r[0].upper(), r[5], old.get(r[0], '?')) for r in rows) + '.', '',
     '**Headers.** ' + m['header'], '']
for _n in m.get('notes', []): t += [_n, '']   # CX1k: one paragraph per note
if oe: t += ['', '**Oracle names (%d).** ORACLE_EDITS.tsv sets the auto-re-candidates name of ' % len(oe) + ', '.join('0x%s (`%s` -> `%s`)' % (x[0].upper(), x[2], x[3]) for x in oe) + '.']
t += (['', '**Link items renamed (%d).** %s' % (len(m['renamed']), ' '.join(m['renamed']))] if m.get('renamed') else [])   # CX1c: ruled alias-group items
t += ['', '**Link items cleared (%d).** %s' % (m.get('cleared_n', len(rows)), m.get('link', 'the target row now defines the caller spelling, so its callers bind the retail target row (group-2 wrong binding).')), '',
      '**Reservation check.** ' + m.get('reservation', '`reserved.py --kit` (stock): RESERVED_OK.'), '',
      '**Moves (%d).** ' % len(mv) + '; '.join('%s %s -> %s' % tuple(x[:3]) for x in mv) + '.', '', _left_txt(), '',
      '## Landing',
      '- Queue subject: `land: %s, %d rows, %d tracker moves (CX1 kit %s)`' % (m['title'], nrows, len(mv), kit),
      '- Body: `%s Built at %s: %d moves expected (%s).`' % (m['body'], base, len(mv), ', '.join(sorted(set('%s -> %s' % tuple(x[1:3]) for x in mv))) or 'none'), '']
open(O + '/README.md', 'w').write('\n'.join(t))
print(open(O + '/README.md').read())
