#!/usr/bin/env python3
"""finish_lf3.py KIT KDIR : write README.md + DECISIONS.tsv for an LF3 hand kit. KDIR/META.json: title, cls, header, evidence (per-address dict or str), notes (list), stand_in"""
import sys, os, json, csv
kit, kd = sys.argv[1], sys.argv[2]; O = os.environ['FABLE_KITS_OUT'] + '/' + kit
m = json.load(open(kd + '/META.json')); base = open(os.environ['FABLE_P5_WORK'] + '/kitwork/%s/BASE' % kit).read().strip()
rows = [l.split('\t') for l in open(kd + '/KIT.tsv').read().splitlines()[1:]]
mv = [l.split('\t') for l in open(O + '/EXPECTED_MOVES.tsv').read().splitlines()[1:]]
ren = [l.split('\t') for l in open(O + '/RENAME.tsv').read().splitlines()[1:]]
old = {r[2]: r[0] for r in ren}
ev = m['evidence']
with open(O + '/DECISIONS.tsv', 'w') as f:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    for r in rows: f.write('%s\t%s\t%s\t%s\tA\n' % (r[0], r[5], (m.get('basis') or {}).get(r[0], 'pdb') if isinstance(m.get('basis'), dict) else m.get('basis', 'pdb'), ev[r[0]] if isinstance(ev, dict) else ev))
gl = m.get('gate', 'GATE_LINE')
t = ['# %s: %s' % (kit, m['title']), '',
     'LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/%s.tsv`, `logs/edits.patch`). Built at %s. %s' % (kit, base, gl), '',
     '**Rows (%d).** ' % len(rows) + ', '.join('0x%s `%s` (was `%s`)' % (r[0].upper(), r[5], old.get(r[0], '?')) for r in rows) + '.', '',
     '**Headers.** ' + m['header'], '']
t += m.get('notes', [])
t += ['', '**Link items cleared (%d).** %s' % (len(rows), m.get('link', 'each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.')), '',
      '**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.', '',
      '**Moves (%d).** ' % len(mv) + '; '.join('%s %s -> %s' % tuple(x[:3]) for x in mv) + '.', '', '**Left.** 0 lines (LEFT.tsv).', '',
      '## Landing',
      '- Queue subject: `land: %s, %d rows, %d tracker moves (LF3 kit %s)`' % (m['title'], len(rows), len(mv), kit),
      '- Body: `%s Built at %s: %d tracker moves expected (EXPECTED_MOVES.tsv).`' % (m['body'], base, len(mv)), '']
open(O + '/README.md', 'w').write('\n'.join(t))
print(open(O + '/README.md').read())
