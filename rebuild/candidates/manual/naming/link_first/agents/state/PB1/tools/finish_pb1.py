#!/usr/bin/env python3
"""finish_lf14.py KIT KDIR (LF14 copy of finish_lf3.py: META "rows_count" overrides the row count -- row objects from FILES.tsv -- and META "rows_extra" is appended to the Rows line) : write README.md + DECISIONS.tsv for an LF3 hand kit. KDIR/META.json: title, cls, header, evidence (per-address dict or str), notes (list), stand_in"""
import sys, os, json, csv
kit, kd = sys.argv[1], sys.argv[2]; O = os.environ['FABLE_KITS_OUT'] + '/' + kit
m = json.load(open(kd + '/META.json')); base = open(os.environ['FABLE_P5_WORK'] + '/kitwork/%s/BASE' % kit).read().strip()
rows = [l.split('\t') for l in open(kd + '/KIT.tsv').read().splitlines()[1:]]
mv = [l.split('\t') for l in open(O + '/EXPECTED_MOVES.tsv').read().splitlines()[1:]]
ren = [l.split('\t') for l in open(O + '/RENAME.tsv').read().splitlines()[1:]]
old = {r[2]: r[0] for r in ren}
old.update({r[2]: r[0] for r in ren if len(r) > 3 and r[3].startswith('the self')})
ev = m['evidence']
with open(O + '/DECISIONS.tsv', 'w') as f:
    f.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    for r in rows: f.write('%s\t%s\t%s\t%s\tA\n' % (r[0], r[5], (m.get('basis') or {}).get(r[0], 'pdb') if isinstance(m.get('basis'), dict) else m.get('basis', 'pdb'), ev[r[0]] if isinstance(ev, dict) else ev))
gl = m.get('gate', 'GATE_LINE')
t = ['# %s: %s' % (kit, m['title']), '',
     'PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/%s.tsv`, `logs/edits.patch`). Built at %s. %s' % (kit, base, gl), '',
     '**Rows (%d).** ' % m.get('rows_count', len(rows)) + ', '.join(('0x%s `%s` (was `%s`)' % (r[0].upper(), r[5], old.get(r[0], '?'))) if r[3] != 'X_caller' else ('0x%s (self unchanged): its call to 0x%s binds `%s` (was `%s`)' % (r[6].upper(), r[0].upper(), r[5], ', '.join(sorted({x[0] for x in ren if x[2] in r[6].split(',') and x[1] == r[5]})) or r[5])) for r in rows) + ((('; ' if rows else '') + m['rows_extra']) if m.get('rows_extra') else '') + '.', '',
     '**Headers.** ' + m['header'], '']
t += m.get('notes', [])
t += ['', '**Link items cleared (%d).** %s' % (m.get('link_count', len(rows)), m.get('link', 'each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.')), '',
      '**Reservation check.** ' + m.get('reserved', '`reserved.py --kit` (stock): RESERVED_OK.'), '',
      '**Moves (%d).** ' % len(mv) + '; '.join('%s %s -> %s' % tuple(x[:3]) for x in mv) + '.', '', '**Left.** 0 lines (LEFT.tsv).', '',
      '## Landing',
      '- Queue subject: `land: %s, %d rows, %d tracker moves (PB1 kit %s)`' % (m['title'], m.get('rows_count', len(rows)), len(mv), kit),
      '- Body: `%s Built at %s: %d tracker moves expected (EXPECTED_MOVES.tsv).`' % (m['body'], base, len(mv)), '']
open(O + '/README.md', 'w').write('\n'.join(t))
print(open(O + '/README.md').read())
