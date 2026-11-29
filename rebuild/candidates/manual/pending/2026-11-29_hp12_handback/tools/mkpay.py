#!/usr/bin/env python3
"""mkpay.py <pkg> <outdir> <addr...>: one vland payload + oracle per row in <outdir>/<addr>/ (payload.json, oracle.tsv).
Source / test = <pkg>/rows/<a>/<a>.cpp / _test.cpp; leaf = its `// Leaf:`; flags = its `// Flags:` (none / default / (none) -> []);
module / name from rebuild/manifest/functions.tsv; length = STATUS retail_bytes (BOUNDS_FIX corrected_bytes already there);
oracle bytes read from FABLE_EXE (scratch only, never handed back). Pass pattern: the test's string literal ending in `PASS`
(prefers `<a>_TEST PASS`). Prints one summary line per row. Run from the repo root with python3 -I."""
import sys, os, re, json, csv, struct
csv.field_size_limit(10**9)
pkg, out = sys.argv[1], sys.argv[2]; addrs = sys.argv[3:]
exe = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i; vs, va, rs, ro = struct.unpack_from('<IIII', exe, o + 8); secs.append((va, rs, ro))
def rd(va, n):
    for sva, rs, ro in secs:
        if sva <= va - 0x400000 < sva + rs: off = va - 0x400000 - sva + ro; return exe[off:off + n]
st = {r['address']: r for r in csv.DictReader(open(pkg + '/STATUS.tsv'), delimiter='\t')}
man = {}
for l in open('rebuild/manifest/functions.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t'); man.setdefault(q[0].lower().replace('0x', ''), q)
for a in addrs:
    d = f'{out}/{a}'; os.makedirs(d, exist_ok=True)
    src = open(f'{pkg}/rows/{a}/{a}.cpp', encoding='utf-8').read()
    tp = f'{pkg}/rows/{a}/{a}_test.cpp'; tst = open(tp, encoding='utf-8').read() if os.path.exists(tp) else ''
    lf = re.search(r'^//\s*Leaf:\s*(\S+)', src, re.M); leaf = lf.group(1) if lf else ''
    fm = re.search(r'^//\s*Flags:[ \t]*(.*)$', src, re.M); ft = (fm.group(1).strip() if fm else '')
    flags = [] if ft.lower() in ('', 'none', '(none)', 'default') else ft.split()
    lab = {r['address']: r['display_label'] for r in csv.DictReader(open(pkg + '/LABELS.tsv'), delimiter='	')}
    dl = lab[a]; depth = 0; cut = len(dl)
    for i, ch in enumerate(dl):                     # strip the argument list: the first '(' outside template brackets
        if ch == '<': depth += 1
        elif ch == '>': depth -= 1
        elif ch == '(' and depth == 0 and not dl[:i].endswith('operator'): cut = i; break
    q = dl[:cut].replace("`scalar deleting dtor'", "`scalar_deleting_destructor'")
    parts = []; depth = 0; cur = ''
    i = 0
    while i < len(q):
        if q[i] == '<': depth += 1
        if q[i] == '>': depth -= 1
        if q[i:i+2] == '::' and depth == 0: parts.append(cur); cur = ''; i += 2; continue
        cur += q[i]; i += 1
    parts.append(cur)
    mod, name = ('::'.join(parts[:-1]), parts[-1]) if len(parts) > 1 else ('_global', parts[0])
    pats = re.findall(r'"([^"\n]*PASS)\\?n?"', tst)
    pref = [p for p in pats if p == f'{a}_TEST PASS']
    patt = pref[0] if pref else (pats[-1] if pats else f'{a}_TEST PASS')
    n = int(st[a]['retail_bytes']); b = rd(int(a, 16), n)
    e = dict(address=a, module=mod, name=name, source_cpp=src, test_cpp=tst, pass_pattern=patt, leaf=leaf)
    if flags: e['flags'] = flags
    json.dump({'result': {'authored': [e]}}, open(f'{d}/payload.json', 'w'))
    open(f'{d}/oracle.tsv', 'w').write('address\tname\tlength\tbytes\n' + f'{a}\t{mod + "::" + name if mod != "_global" else name}\t{n}\t{b.hex()}\n')
    print(a, n, mod, name, leaf, flags, repr(patt), len(pats))
