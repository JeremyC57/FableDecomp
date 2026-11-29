#!/usr/bin/env python3
"""abicut485.py <agent folder> <triage.tsv> <classified.tsv>: NF485 = abicut481 plus: `@x@N` C fastcall names (cleanup N-8, min 0, all
dword arguments), by-value class sizes from ghidra_out/struct_layouts_egor.tsv (@STRUCT lines), a tail `jmp` with no `ret` followed into
its target, and a register check (does the target read ecx / edx before writing them) that splits BOTH lines: a callee that reads ecx
cannot be the __stdcall / __cdecl witness. Original docstring:
abicut481.py <agent folder>: R481-3 first cut by script (identity research, never a table edit). For every TRIAGE line in the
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
tri = [r for r in list(csv.reader(open(sys.argv[2]), delimiter='\t'))[1:] if r[5] == 'residue:identity_or_abi']
full = {(l[0], l[3][:160]): l for l in list(csv.reader(open(sys.argv[3]), delimiter='\t'))[1:]}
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
SZ = {}
for l in open(R + 'ghidra_out/struct_layouts_egor.tsv', encoding='utf-8', errors='replace'):
    x = l.rstrip('\n').split('\t')
    if x[0] == '@STRUCT' and len(x) > 2 and x[2].isdigit(): SZ.setdefault(x[1], int(x[2]))
def size(t):
    t = t.strip()
    m = re.match(r'^(?:const )?(?:class|struct|union) ([\w:]+)(?: const)?$', t)
    if m and m.group(1) in SZ: z = SZ[m.group(1)]; return (z + 3) // 4 * 4
    if t.endswith('*') or t.endswith('&'): return 4
    if re.search(r'\b(double|__int64)\b', t): return 8
    if t.startswith(('class ', 'struct ', 'union ')): return None
    return 4
def cfast(name):
    m = re.match(r'^@\w+@(\d+)$', name or '')
    return max(0, int(m.group(1)) - 8) if m else None
def cleanup(s):
    if not s: return None
    cc, ps = s; sz = [size(x) for x in ps]
    if None in sz: return None
    if cc == '__cdecl': return 0
    if cc == '__fastcall':
        reg = 0; tot = 0
        for z, x in zip(sz, ps):
            byval = bool(re.match(r'^(?:const )?(?:class|struct|union) ', x.strip())) and not x.strip().endswith(('*', '&'))
            if z <= 4 and reg < 2 and not byval and not re.search(r'\b(float|double)\b', x): reg += 1   # VC7.1 __fastcall: only integral / pointer args go in ecx / edx
            else: tot += z
        return tot
    return sum(sz)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def rets(t, depth=0):
    b = cat.get(t)
    if not b: return None
    out = set(); last = None
    for ins in md.disasm(bytes.fromhex(b), int(t, 16)):
        if ins.mnemonic == 'ret': out.add(int(ins.op_str, 16) if ins.op_str else 0)
        last = ins
    if not out and last is not None and last.mnemonic == 'jmp' and last.op_str.startswith('0x') and depth < 3:
        return rets('%08x' % int(last.op_str, 16), depth + 1)
    return out
def regread(t):
    """(reads ecx before writing it, reads edx before writing it) on the straight-line entry block of the target"""
    b = cat.get(t)
    if not b: return (None, None)
    st = {'ecx': None, 'edx': None}
    md.detail = True
    for ins in md.disasm(bytes.fromhex(b), int(t, 16)):
        try: rr, ww = ins.regs_access()
        except Exception: break
        rn = {ins.reg_name(x) for x in rr}; wn = {ins.reg_name(x) for x in ww}
        if ins.mnemonic == 'xor' and len(ins.operands) == 2 and ins.op_str.split(',')[0].strip() == ins.op_str.split(',')[1].strip(): rn = set()
        for r_, sub in (('ecx', {'ecx', 'cx', 'cl', 'ch'}), ('edx', {'edx', 'dx', 'dl', 'dh'})):
            if st[r_] is None:
                if rn & sub: st[r_] = True
                elif wn & sub: st[r_] = False
        if ins.mnemonic in ('call', 'ret', 'jmp') or ins.mnemonic.startswith('j'): break
    md.detail = False
    return (st['ecx'], st['edx'])
rows = []; c = collections.Counter()
D = undname(sorted({x for r in tri for x in (full.get((r[0], r[3]), [None] * 8)[6] or r[3], r[4])}))
for r in tri:
    caller, kind, t, cs, ps = r[:5]
    l = full.get((caller, cs)); csf = l[6] if l else cs; psf = l[7] if l else ps
    rr = rets(t); a, b = cleanup(sig(D.get(csf))), cleanup(sig(D.get(psf)))
    if a is None: a = cfast(csf)
    ecx, edx = regread(t)
    wcc = (sig(D.get(csf)) or ('__fastcall' if csf.startswith('@') else '?', None))[0]; pcc = (sig(D.get(psf)) or ('?', None))[0]
    if not rr or len(rr) != 1 or a is None or b is None: v = 'UNKNOWN'
    else:
        n = next(iter(rr)); v = 'BOTH' if a == n and b == n else 'P_FITS' if b == n else 'WITNESS_ONLY' if a == n else 'NEITHER'
        if v == 'BOTH' and ecx and wcc in ('__stdcall', '__cdecl') and pcc in ('__thiscall', '__fastcall'): v = 'P_FITS_REG'
        if v == 'BOTH' and ecx is False and edx is not True and pcc == '__thiscall' and wcc in ('__stdcall', '__cdecl'): v = 'WITNESS_REG'
    c[v] += 1
    rows.append((caller, t, csf, psf, ','.join(map(str, sorted(rr))) if rr else '-', str(a), str(b), wcc, pcc, str(ecx), str(edx), v))
os.makedirs(A + '/evidence', exist_ok=True)
open(A + '/evidence/abicut485.tsv', 'w').write('caller\ttarget\twitness_spelling\tpdb_spelling\tretail_ret\twitness_cleanup\tpdb_cleanup\twitness_cc\tpdb_cc\ttarget_reads_ecx\ttarget_reads_edx\tverdict\n' + ''.join('\t'.join(x) + '\n' for x in rows))
print(dict(c))
