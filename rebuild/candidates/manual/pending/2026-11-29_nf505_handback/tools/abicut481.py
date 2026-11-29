#!/usr/bin/env python3
"""abicut481.py <agent folder>: R481-3 first cut by script (identity research, never a table edit). For every TRIAGE line in the
identity_or_abi family (calling convention / parameter count / static-ness cannot be the PDB function's), disassemble the TARGET's own
retail body (catalog bytes, capstone) and read its stack cleanup (`ret N`; plain `ret` = 0). Compare with the cleanup each spelling
implies:
  __cdecl 0; __stdcall all stack bytes; __thiscall all stack bytes (this in ecx); __fastcall the bytes after the first two dword-or-
  smaller arguments (ecx, edx). Pointers, references, integers, enums, bool and float take 4 bytes; double / __int64 8; a class by value
  is `?` (unknown). A class returned by value adds its hidden result pointer (4 bytes, popped by the callee unless __cdecl).
Verdict per line: P_FITS (the PDB spelling's cleanup equals retail; the stand-in is simply wrong), WITNESS_ONLY (the witness / stand-in
spelling fits and P does not: the target's "proven" name is SUSPECT), BOTH, NEITHER, UNKNOWN (class by value, several different rets, no
body). Writes <folder>/evidence/abicut.tsv and prints the verdict counts. Reads the repo read-only."""
import sys, os, re, csv, subprocess, collections
import capstone
A = sys.argv[1]; R = '/home/user/FableDecomp/'
csv.field_size_limit(10**9)
cat = {}
for r in csv.DictReader(open(R + 'rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8-sig'), delimiter='\t'):
    cat[r['address'].lower().replace('0x', '')] = r['bytes']
tri = [r for r in list(csv.reader(open(A + '/TRIAGE.tsv'), delimiter='\t'))[1:] if r[5] == 'residue:identity_or_abi']
full = {(l[0], l[3][:160]): l for l in list(csv.reader(open(A + '/work/classified.tsv'), delimiter='\t'))[1:]}
def undname(xs):
    o = subprocess.run(['llvm-undname'], input='\n'.join(xs) + '\n', capture_output=True, text=True).stdout; d = {}
    for b in o.strip().split('\n\n'):
        x = b.split('\n')
        if len(x) >= 2: d[x[0]] = x[1]
    return d
def split_top(s):
    o, dep, cur = [], 0, ''
    for ch in s:
        if ch in '<(': dep += 1
        elif ch in '>)': dep -= 1
        if ch == ',' and dep == 0: o.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): o.append(cur.strip())
    return o
def sig(d):
    m = re.search(r'\b(__thiscall|__fastcall|__cdecl|__stdcall)\b', d or '')
    if not m: return None
    p = d[d.index('(', m.end()):]; dep = 0
    for i, ch in enumerate(p):
        dep += ch == '('; dep -= ch == ')'
        if dep == 0: p = p[1:i]; break
    ps = [] if p in ('', 'void') else split_top(p)
    ret = re.sub(r'^(public|protected|private): |^(virtual|static) ', '', d[:m.start()]).strip()
    hidden = bool(re.match(r'^(class|struct|union) ', ret)) and not ret.endswith(('*', '&'))
    return m.group(1), (['void *'] + ps) if hidden and m.group(1) != '__cdecl' else ps
def size(t):
    t = t.strip()
    if t.endswith('*') or t.endswith('&'): return 4
    if re.search(r'\b(double|__int64)\b', t): return 8
    if t.startswith(('class ', 'struct ', 'union ')): return None
    return 4
def cleanup(s):
    if not s: return None
    cc, ps = s; sz = [size(x) for x in ps]
    if None in sz: return None
    if cc == '__cdecl': return 0
    if cc == '__fastcall':
        reg = 0; tot = 0
        for z in sz:
            if z <= 4 and reg < 2: reg += 1
            else: tot += z
        return tot
    return sum(sz)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def rets(t):
    b = cat.get(t)
    if not b: return None
    out = set()
    for ins in md.disasm(bytes.fromhex(b), 0):
        if ins.mnemonic == 'ret': out.add(int(ins.op_str, 16) if ins.op_str else 0)
    return out
rows = []; c = collections.Counter()
D = undname(sorted({x for r in tri for x in (full.get((r[0], r[3]), [None] * 8)[6] or r[3], r[4])}))
for r in tri:
    caller, kind, t, cs, ps = r[:5]
    l = full.get((caller, cs)); csf = l[6] if l else cs; psf = l[7] if l else ps
    rr = rets(t); a, b = cleanup(sig(D.get(csf))), cleanup(sig(D.get(psf)))
    if not rr or len(rr) != 1 or a is None or b is None: v = 'UNKNOWN'
    else:
        n = next(iter(rr)); v = 'BOTH' if a == n and b == n else 'P_FITS' if b == n else 'WITNESS_ONLY' if a == n else 'NEITHER'
    c[v] += 1
    rows.append((caller, t, csf, psf, ','.join(map(str, sorted(rr))) if rr else '-', str(a), str(b), v))
os.makedirs(A + '/evidence', exist_ok=True)
open(A + '/evidence/abicut.tsv', 'w').write('caller\ttarget\twitness_spelling\tpdb_spelling\tretail_ret\twitness_cleanup\tpdb_cleanup\tverdict\n' + ''.join('\t'.join(x) + '\n' for x in rows))
print(dict(c))
