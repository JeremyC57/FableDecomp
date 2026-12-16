#!/usr/bin/env python3
"""dn1_note.py [--rec REC.json] [--proven PROVEN.tsv] [--out-dir DIR] [--write] : PLAN4 kit P4B_DN1 (ruling R6).

Appends the short note "no PDB / RTTI name found; insufficient naming evidence" to the rebuild/oracles/descriptive_names.tsv lines that
lack it, after the basis (at the end of the note column, column 4; the basis column 3 is never changed), and lists the lines that must
not be annotated because they are due for retirement instead.

A line is annotated only when all of these hold:
  - it does not already carry "insufficient naming evidence" (case-insensitive);
  - its symbol is in no PDB name set: Ego_r (ghidra_out/egor_pdb_names.tsv), FableWin (fablewin_pdb_names.tsv) or Ego_d
    (egod_carved_names.tsv, demangling lines without std names). This uses naming_status.pdb_sets(), so a `??_E` name stands for its
    `??_G` alias, exactly as the tracker reads it;
  - its address has no RTTI label (ghidra_out/labels_rtti_port.tsv, labels_rtti_port_dtors.tsv: the tracker's `rtti` field);
  - its address is not agree_proc in the tracker dump (--rec, `naming_status.py --dump-rec`), and is not on the R10 proven list
    (--proven: a TSV whose first column is a datum address; agent B's P3_IDENTITY rows with r10_status proven_order_only).
Every other line that lacks the note is an exception (EXCEPTIONS.tsv, with the reason): a name that now has a PDB source, an RTTI-labelled
address, an agree_proc datum or an R10-proven datum. Those lines are retired by the kit that lands their proof, not annotated.
A third class is held (HELD.tsv): the symbol is in no name set, but the line's basis (column 3) cites a PDB source (Ego_r / FableWin /
Ego_d / a PDB local or the Anniversary PDB: the regex PDB_BASIS below), e.g. a PDB name re-mangled for VC7.1's wchar_t or an anonymous-
namespace hash. "No PDB name found" would be false there, and the name is not proven at the address either: neither annotated nor listed.

Without --write nothing in the tree changes: the script writes DIR/descriptive_names.tsv (the changed file), DIR/ANNOTATE.tsv,
DIR/EXCEPTIONS.tsv, DIR/HELD.tsv and DIR/SUMMARY.txt. With --write it also replaces rebuild/oracles/descriptive_names.tsv. The rewrite keeps every
byte of the other lines (EOL, encoding, column count); a second run changes nothing. Run from anywhere; the repo is this file's tree
unless FABLE_ROOT is set."""
import argparse, hashlib, json, os, sys
ROOT = os.environ.get('FABLE_ROOT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), *(['..'] * 6)))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline')); sys.dont_write_bytecode = True
import naming_status as NS
NOTE = 'no PDB / RTTI name found; insufficient naming evidence'
HAS = 'insufficient naming evidence'
import re
PDB_BASIS = re.compile(r'pdb|ego[_ ]?[rd]\b|egor|egod|fablewin|anniversary', re.I)

ap = argparse.ArgumentParser(); ap.add_argument('--rec'); ap.add_argument('--proven'); ap.add_argument('--out-dir', default='.')
ap.add_argument('--write', action='store_true'); a = ap.parse_args()
assert NS.ROOT == os.path.abspath(ROOT), (NS.ROOT, ROOT)
src = os.path.join(ROOT, 'rebuild', 'oracles', 'descriptive_names.tsv')
raw = open(src, 'rb').read(); txt = raw.decode('utf-8')
eol = '\r\n' if '\r\n' in txt else '\n'
lines = txt.split(eol); tail = lines.pop() if lines and lines[-1] == '' else None
sets = NS.pdb_sets()
rtti = {}
for fn in ('labels_rtti_port.tsv', 'labels_rtti_port_dtors.tsv'):
    p = os.path.join(ROOT, 'ghidra_out', fn)
    if os.path.exists(p):
        for r in NS.read_tsv(p):
            if len(r) > 1: rtti.setdefault(r[0].lower(), r[1])
proc = set()
if a.rec:
    rec = json.load(open(a.rec))
    proc = {t for t, r in rec.items() if r.get('status') == 'agree_proc'}
proven = set()
if a.proven:
    for l in open(a.proven).read().splitlines()[1:]:
        q = l.split('\t')
        if q and q[0].strip(): proven.add(q[0].strip().lower())
out, ann, exc, held = [lines[0]], [], [], []
already = 0
for l in lines[1:]:
    q = l.split('\t')
    if len(q) != 4: sys.exit('DN1_STOP: a line has %d columns: %s' % (len(q), l[:120]))
    addr, sym, basis, note = q[0].lower(), q[1], q[2], q[3]
    if HAS in l.lower(): already += 1; out.append(l); continue
    why = []
    ps = sets.get(NS.norm(sym)) or sets.get(sym)
    if ps: why.append('pdb_name:' + ','.join(sorted(ps)))
    if addr in rtti: why.append('rtti_label:' + rtti[addr])
    if addr in proc: why.append('agree_proc')
    if addr in proven: why.append('r10_proven')
    if why: exc.append((q[0], sym, ';'.join(why), basis)); out.append(l); continue
    if PDB_BASIS.search(basis): held.append((q[0], sym, 'basis_cites_pdb', basis)); out.append(l); continue
    q[3] = (note.rstrip() + '; ' + NOTE) if note.strip() else NOTE
    out.append('\t'.join(q)); ann.append((q[0], sym, basis))
new = eol.join(out + ([tail] if tail is not None else [])).encode('utf-8')
os.makedirs(a.out_dir, exist_ok=True)
open(os.path.join(a.out_dir, 'descriptive_names.tsv'), 'wb').write(new)
with open(os.path.join(a.out_dir, 'ANNOTATE.tsv'), 'w') as o:
    o.write('address\tsymbol\tbasis\n' + ''.join('\t'.join(x) + '\n' for x in ann))
with open(os.path.join(a.out_dir, 'HELD.tsv'), 'w') as o:
    o.write('address\tsymbol\treason\tbasis\n' + ''.join('\t'.join(x) + '\n' for x in held))
with open(os.path.join(a.out_dir, 'EXCEPTIONS.tsv'), 'w') as o:
    o.write('address\tsymbol\treason\tbasis\n' + ''.join('\t'.join(x) + '\n' for x in exc))
sha = lambda b: hashlib.sha1(b).hexdigest()
summ = ['input %s (%d lines, sha1 %s)' % (os.path.relpath(src, ROOT), len(lines) - 1, sha(raw)),
        'already noted %d; annotated %d; exceptions %d; held (basis cites a PDB) %d; total %d' % (already, len(ann), len(exc), len(held), already + len(ann) + len(exc) + len(held)),
        'output sha1 %s; rec %s; proven %s (%d addresses); agree_proc addresses in rec %d' % (sha(new), a.rec or '-', a.proven or '-', len(proven), len(proc))]
assert already + len(ann) + len(exc) + len(held) == len(lines) - 1
open(os.path.join(a.out_dir, 'SUMMARY.txt'), 'w').write('\n'.join(summ) + '\n'); print('\n'.join(summ))
if a.write: open(src, 'wb').write(new); print('wrote', src)
