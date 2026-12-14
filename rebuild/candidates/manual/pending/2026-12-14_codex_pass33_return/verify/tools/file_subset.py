"""Copy a screened text subset of the Codex pass 33 return into the repo (argv: SRC extracted root, DST dir).
Reads the untrusted files as text only; runs nothing from the package. Picks: top-level .tsv/.md, hdr/ tables and PATCHES.json,
every path SELECTION.tsv / SCRIPT_SELECTION.tsv name (source, driver, test, guide), the .md/.tsv notes directly in each rows/<addr>/,
the README/DECISION/SUMMARY notes under owner-checks/, and the respell units (sources, tests, BINDINGS.tsv, README.md)."""
import os, re, sys, shutil, csv
SRC, DST = sys.argv[1], sys.argv[2]
OK = ('.cpp', '.h', '.hpp', '.inl', '.inc', '.md', '.tsv', '.txt', '.json')
HEX_SPACED = re.compile(r'(?:\b[0-9a-fA-F]{2} ){15}[0-9a-fA-F]{2}\b'); HEX_RUN = re.compile(r'\b[0-9a-fA-F]{64,}\b')
picked, skipped = set(), []
def want(rel, cap=400_000):
    rel = os.path.normpath(rel)
    if rel.startswith('..') or os.path.isabs(rel): skipped.append(('outside', rel)); return
    p = os.path.join(SRC, rel)
    if not os.path.isfile(p) or os.path.islink(p) or not rel.endswith(OK): return
    if os.path.getsize(p) > cap: skipped.append(('big', rel)); return
    t = open(p, encoding='utf-8', errors='replace').read()
    if HEX_SPACED.search(t) or any(not re.fullmatch(r'[0-9a-f]{40}|[0-9a-f]{64}', m.group(0)) for m in HEX_RUN.finditer(t)):
        skipped.append(('hex', rel)); return
    picked.add(rel)
def walk(base, pred, cap=400_000):
    for root, _, fs in os.walk(os.path.join(SRC, base)):
        for f in fs:
            if pred(root, f): want(os.path.relpath(os.path.join(root, f), SRC), cap)
for f in os.listdir(SRC):
    if os.path.isfile(os.path.join(SRC, f)) and f.endswith(('.tsv', '.md')): want(f)
walk('hdr', lambda r, f: f.endswith(('.tsv', '.md', '.json')), 2_000_000)
for sel, cols in (('SELECTION.tsv', ('source', 'driver', 'test')), ('SCRIPT_SELECTION.tsv', ('source', 'test', 'guide'))):
    for r in csv.DictReader(open(os.path.join(SRC, sel), encoding='utf-8'), delimiter='\t'):
        for c in cols:
            for x in re.split(r'[;,\s]+', r.get(c) or ''):
                if x: want(x)
for a in os.listdir(os.path.join(SRC, 'rows')):
    d = os.path.join(SRC, 'rows', a)
    for f in os.listdir(d):
        if f.endswith(('.md', '.tsv')): want(os.path.join('rows', a, f), 100_000)
NOTE = re.compile(r'^(README|DECISION|SUMMARY|CLEAN_REVIEW|CLEANUP|REPLACEMENTS|EDIT_SCOPE|BINDINGS|FILES|TEST_EDITS)\b.*\.(md|tsv)$')
walk('owner-checks', lambda r, f: bool(NOTE.match(f)), 100_000)
for f in os.listdir(os.path.join(SRC, 'owner-checks')):  # the top-level ledgers README_CLAUDE.md asks to review
    if f.endswith(('.tsv', '.md')) and f not in ('CALLER_ALIGNMENT.tsv', 'MATCHED_SECTIONS.tsv'): want(os.path.join('owner-checks', f), 400_000)
UNIT = lambda r, f: f.endswith(('.cpp', '.h', '.inl')) or f in ('BINDINGS.tsv', 'README.md')
walk('respell', UNIT)
for a in os.listdir(os.path.join(SRC, 'rows')):
    if os.path.isdir(os.path.join(SRC, 'rows', a, 'respell')): walk(os.path.join('rows', a, 'respell'), UNIT)
for rel in sorted(picked):
    d = os.path.join(DST, rel); os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copyfile(os.path.join(SRC, rel), d)
with open(os.path.join(DST, 'FILED_SKIPPED.tsv'), 'w') as o:
    o.write('reason\tpath\n')
    for k, r in sorted(skipped): o.write(f'{k}\t{r}\n')
print('filed', len(picked), 'skipped', len(skipped), 'bytes', sum(os.path.getsize(os.path.join(SRC, r)) for r in picked))
