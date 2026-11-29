#!/usr/bin/env python3
"""apply_patches.py <patches.json> <hashes.tsv> <tree> <report.tsv>: apply the package's header patch records in sequence to <tree>
(a COPY of rebuild/include). Strict: an existing file must match its base SHA-256 before its first record; every old_text must occur
exactly once in the current text; a record for a new file (no base) creates it. Final hashes are checked against result_sha256.
Stops at the first failure (exit 1). Writes only inside <tree> and <report.tsv>."""
import sys, json, hashlib, os, csv
pj, hj, tree, rep = sys.argv[1:5]
tree = os.path.realpath(tree)
P = json.load(open(pj))
H = {r['path']: r for r in csv.DictReader(open(hj), delimiter='\t')}
out = open(rep, 'w'); out.write('seq\tpath\tkind\tresult\n')
sha = lambda b: hashlib.sha256(b).hexdigest()
seen = set(); bad = 0
keys = set()
for i, r in enumerate(P):
    keys |= set(r.keys())
    p = r['path']
    assert not p.startswith('/') and '..' not in p.split('/'), p
    f = os.path.join(tree, p)
    assert os.path.realpath(f).startswith(tree + '/'), p
    h = H.get(p)
    if p not in seen:
        seen.add(p)
        base = (h or {}).get('base_sha256', '')
        if os.path.exists(f):
            cur = sha(open(f, 'rb').read())
            if not base or base in ('-', 'NEW', 'new', ''):
                out.write(f'{i}\t{p}\tbase\tEXISTS_BUT_NEW_IN_TABLE {cur}\n'); bad = 1; break
            if cur != base:
                out.write(f'{i}\t{p}\tbase\tBASE_MISMATCH have {cur} want {base}\n'); bad = 1; break
            out.write(f'{i}\t{p}\tbase\tBASE_OK\n')
        else:
            if base and base not in ('-', 'NEW', 'new'):
                out.write(f'{i}\t{p}\tbase\tMISSING_FILE want {base}\n'); bad = 1; break
            out.write(f'{i}\t{p}\tbase\tNEW_FILE\n')
    old = r.get('old_text'); new = r.get('new_text')
    if os.environ.get('FIX_MOJIBAKE') and any(0x80 <= ord(c) <= 0xff for c in (new or '')):
        try:
            new2 = new.encode('latin-1').decode('utf-8'); out.write(f'{i}\t{p}\tmojibake\tNEW_TEXT_REDECODED latin1->utf8\n'); new = new2
        except (UnicodeEncodeError, UnicodeDecodeError): out.write(f'{i}\t{p}\tmojibake\tNOT_REDECODABLE\n')
    if not os.path.exists(f):
        if old not in (None, ''):
            out.write(f'{i}\t{p}\tedit\tOLD_TEXT_ON_MISSING_FILE\n'); bad = 1; break
        os.makedirs(os.path.dirname(f), exist_ok=True)
        open(f, 'w', encoding='utf-8', newline='').write(new if new is not None else r.get('content', ''))
        out.write(f'{i}\t{p}\tcreate\tOK\n'); continue
    t = open(f, encoding='utf-8', newline='').read()
    if old in (None, ''):
        out.write(f'{i}\t{p}\tedit\tEMPTY_OLD_TEXT_ON_EXISTING\n'); bad = 1; break
    n = t.count(old)
    if n != 1:
        out.write(f'{i}\t{p}\tedit\tOLD_TEXT_HITS {n}\n'); bad = 1; break
    t = t.replace(old, new, 1)
    open(f, 'w', encoding='utf-8', newline='').write(t)
    out.write(f'{i}\t{p}\tedit\tOK\n')
if not bad:
    for p, h in H.items():
        f = os.path.join(tree, p)
        if not os.path.exists(f): out.write(f'-\t{p}\tfinal\tMISSING\n'); bad = 1; continue
        cur = sha(open(f, 'rb').read())
        out.write(f'-\t{p}\tfinal\t{"RESULT_OK" if cur == h["result_sha256"] else "RESULT_MISMATCH " + cur}\n')
        if cur != h['result_sha256']: bad = 1
    for p in seen - set(H): out.write(f'-\t{p}\tfinal\tNOT_IN_HASH_TABLE\n')
print('records', len(P), 'files', len(seen), 'keys', sorted(keys), 'status', 'FAIL' if bad else 'OK')
sys.exit(bad)
