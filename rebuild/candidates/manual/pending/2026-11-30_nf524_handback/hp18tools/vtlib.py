"""vtlib.py: HP10 shared reading of the retail vftables (rtti-vtables-full.tsv), the RTTI base lists (ghidra_out/rtti_bases.tsv)
and the PDB-checked names at retail addresses (the same name sources as vtcheck9.py: self_symbols.tsv, OPEN.tsv pdb_spelling and
`emit` fix, reloc_bindings.tsv, NF498 SCREEN_BE; a name counts only when it is in a PDB name set: Ego_r, FableWin, Ego_d carved).
Also descriptive_names.tsv (registered best-evidence names) as a second, separately flagged source. Repo root."""
import csv, re, subprocess, functools
PDBN = set()
for n in ('egor', 'fablewin'):
    for l in open(f'ghidra_out/{n}_pdb_names.tsv', encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1: PDBN.add(q[1])
for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 2 and q[2] == '1': PDBN.add(q[0])
def in_pdb(s): return bool(s) and (s in PDBN or s.replace('??_E', '??_G', 1) in PDBN or s.replace('??_G', '??_E', 1) in PDBN)
NAME = {}; SRC = {}
def put(a, s, src):
    a = a.lower().replace('0x', '')
    if in_pdb(s) and a not in NAME: NAME[a] = s; SRC[a] = src
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): put(r['address'], r['symbol'], 'self_symbols')
for r in csv.DictReader(open('rebuild/candidates/manual/naming/status/OPEN.tsv'), delimiter='\t'):
    put(r['target'], r['pdb_spelling'], 'OPEN.pdb_spelling')
    m = re.match(r'emit (\S+)', r.get('fix') or '')
    if m: put(r['target'], m.group(1), 'OPEN.emit')
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: put(q[1], q[0], 'reloc_bindings')
for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t'): put(r['target'], r['target_symbol'], 'SCREEN_BE')
DESC = {}
try:
    for l in open('rebuild/oracles/descriptive_names.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1: DESC.setdefault(q[0].lower().replace('0x', ''), q[1])
except OSError: pass
STATUS = {}
for r in csv.DictReader(open('rebuild/candidates/manual/naming/status/OPEN.tsv'), delimiter='\t'): STATUS[r['target']] = r['status']
VT = {}; COL = {}
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    VT.setdefault((r['class'], r['vtable_va']), {})[int(r['slot'])] = r['func_va'].lower(); COL[(r['class'], r['vtable_va'])] = r['col_offset']
BASE = {}; ALLB = {}
for l in open('ghidra_out/rtti_bases.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 4:
        BASE[q[1]] = [d.split('@')[0] for d in q[3].split(';') if d.endswith('@0')]
        ALLB[q[1]] = [d.split('@')[0] for d in q[4].split(';') if d]
def primary(c):
    """the class's primary vftable {slot: func_va} (col_offset 0; the longest if several)"""
    v = [(len(sl), va, sl) for (k, va), sl in VT.items() if k == c and COL.get((k, va)) == '0']
    if not v: return None, {}
    v.sort(reverse=True); return v[0][1], v[0][2]
def base0(c):
    b = BASE.get(c, []); return b[0] if b else None
@functools.lru_cache(maxsize=None)
def undname(s):
    r = subprocess.run(['llvm-undname', s], capture_output=True, text=True); o = r.stdout.strip().split('\n')
    return o[-1] if o else ''
PURECALL = None
for (k, va), sl in VT.items():
    pass
def slot_rows(c):
    """[(slot, func_va, kind, name, src)] kind: inherited (= base's slot func), override, new; name '' when none"""
    va, sl = primary(c); b = base0(c); bva, bsl = primary(b) if b else (None, {})
    res = []
    for j in sorted(sl):
        f = sl[j]
        kind = 'inherited' if (j in bsl and bsl[j] == f) else ('override' if j in bsl else 'new')
        res.append((j, f, kind, NAME.get(f, ''), SRC.get(f, '')))
    return res
