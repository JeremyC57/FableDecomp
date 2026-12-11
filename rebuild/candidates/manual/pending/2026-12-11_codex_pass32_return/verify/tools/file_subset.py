"""Copy a screened text subset of the Codex pass 32 return into the repo (argv: SRC pass32 dir, DST dir). Reads untrusted files as text only."""
import os, re, sys, shutil, csv
SRC, DST = sys.argv[1], sys.argv[2]
OK = ('.cpp', '.h', '.hpp', '.inl', '.inc', '.md', '.tsv', '.txt', '.json')
HEX_SPACED = re.compile(r'(?:\b[0-9a-fA-F]{2} ){15}[0-9a-fA-F]{2}\b'); HEX_RUN = re.compile(r'\b[0-9a-fA-F]{64,}\b')
picked, skipped = set(), []
def want(rel):
    p = os.path.join(SRC, rel)
    if not os.path.isfile(p) or not rel.endswith(OK): return
    if os.path.getsize(p) > 400_000: skipped.append(('big', rel)); return
    t = open(p, encoding='utf-8', errors='replace').read()
    if HEX_SPACED.search(t) or any(not re.fullmatch(r'[0-9a-f]{40}|[0-9a-f]{64}', m.group(0)) for m in HEX_RUN.finditer(t)):
        skipped.append(('hex', rel)); return
    picked.add(rel)
for f in os.listdir(SRC):
    if os.path.isfile(os.path.join(SRC, f)) and f.endswith(('.tsv', '.md')): want(f)
want('hdr/PATCHES.json')
idx = list(csv.DictReader(open(os.path.join(SRC, 'ROW_INDEX.tsv')), delimiter='\t'))
for r in idx:
    for col in ('source', 'other_address_named_sources', 'address_named_fixtures'):
        for x in re.split(r'[;,\s]+', r[col] or ''):
            if x: want(x)
    for d in re.split(r'[;,\s]+', r['evidence_directories'] or ''):
        if not d or not os.path.isdir(os.path.join(SRC, d)): continue
        for root, _, fs in os.walk(os.path.join(SRC, d)):
            for f in fs:
                rel = os.path.relpath(os.path.join(root, f), SRC)
                if f.endswith(('.md', '.tsv')) and os.path.getsize(os.path.join(root, f)) < 100_000: want(rel)
for base in ('respell', 't1b/respell'):
    for root, _, fs in os.walk(os.path.join(SRC, base)):
        for f in fs: want(os.path.relpath(os.path.join(root, f), SRC))
for rel in sorted(picked):
    d = os.path.join(DST, rel); os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copyfile(os.path.join(SRC, rel), d)
with open(os.path.join(DST, 'FILED_SKIPPED.tsv'), 'w') as o:
    o.write('reason\tpath\n')
    for k, r in skipped: o.write(f'{k}\t{r}\n')
print('filed', len(picked), 'skipped', len(skipped), sum(os.path.getsize(os.path.join(SRC, r)) for r in picked))
