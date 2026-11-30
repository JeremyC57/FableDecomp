#!/usr/bin/env python3
"""vtcheck.py <inc_tree> <rows.tsv> <out.tsv> [<extra macro>...]: HP8 item 2, with HP9 fixes (primary vftable only; BODY_BASE_SHORT when a body has fewer slots than its retail base; APPEND only at k >= the base count). For each held virtual (rows.tsv: address, class,
symbol, as virt77_slots.tsv), is the class's vftable fully named up to the target slot in the shared header?
  - retail: the target's slot k in the class's own vftable (rebuild/manifest/rtti-vtables-full.tsv, the full slot list), and the
    PDB name of every slot j <= k (self_symbols.tsv / naming OPEN.tsv pdb_spelling / NF498 SCREEN_BE target_symbol, kept only when
    the symbol is in a PDB name set; llvm-undname);
  - header: every `class|struct <Class> {` body of engine/<Class>.h, with the #if branch that encloses it (defined-only conditions;
    else COMPLEX_CONDITION), is probed alone (base opt-ins + that branch's macros + the extra macros) with clang
    (i686-pc-windows-msvc, -fno-rtti, -fdump-vtable-layouts) through a derived probe class whose own virtual call forces the layout
    (`struct FableVtProbe : Class { virtual ~FableVtProbe(); virtual void fable_vt_probe_slot(); }`), giving Class's slots in order;
  - verdict per body: OVERRIDE (header slot k exists and is the target's method: an override declaration moves nothing), APPEND
    (the header has exactly k slots: a new virtual lands at k), else NOT_NAMED_GAP (fewer than k), SLOT_MISMATCH(j) (header slot
    j <= k is not the retail slot j's method), NO_VFPTR (Class has no slots), UNNAMED(j) (no PDB name for retail slot j), PROBE_FAIL.
Method match: the demangled method name, the parameter types (elaborated keywords dropped, `const T` == `T const`) and the trailing
const; a deleting destructor matches `~`. Writes one line per (address, body). Repo root, python3 -I -B, lane env (S)."""
import sys, os, re, csv, subprocess
inc, outp = sys.argv[1:3]; classes = [c for c in sys.argv[3:] if not c.startswith("FABLE_") and not c[0] in "+@"]; PRE = [c[1:] for c in sys.argv[3:] if c[0] == "+"]; POST = [c[1:] for c in sys.argv[3:] if c[0] == "@"]; extra = [c for c in sys.argv[3:] if c.startswith("FABLE_")]
S = os.environ['S']; W = S + '/w22/agentNF524'; os.makedirs(W + '/work/vt', exist_ok=True)
PDBN = set()
for n in ('egor', 'fablewin'):
    for l in open(f'ghidra_out/{n}_pdb_names.tsv', encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1: PDBN.add(q[1])
for l in open('ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 2 and q[2] == '1': PDBN.add(q[0])
NAME = {}
def put(a, s):
    a = a.lower().replace('0x', '')
    if s and (s in PDBN or s.replace('??_E', '??_G', 1) in PDBN or s.replace('??_G', '??_E', 1) in PDBN): NAME.setdefault(a, s)
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): put(r['address'], r['symbol'])
for r in csv.DictReader(open('rebuild/candidates/manual/naming/status/OPEN.tsv'), delimiter='\t'):
    put(r['target'], r['pdb_spelling'])
    m = re.match(r'emit (\S+)', r.get('fix') or '')   # rtti_identified rows: the name sits in the fix column (`emit ?X`)
    if m: put(r['target'], m.group(1))
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1: put(q[1], q[0])   # a binding counts only when its symbol is a PDB name (put() checks)
for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t'): put(r['target'], r['target_symbol'])
VT = {}; COL = {}
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    VT.setdefault((r['class'], r['vtable_va']), {})[int(r['slot'])] = r['func_va']; COL[(r['class'], r['vtable_va'])] = r['col_offset']
# HP9 fix: the class's direct base at offset 0 (ghidra_out/rtti_bases.tsv) and that base's primary-vftable slot count. A header body
# with fewer slots than that does not model the base's vftable (CGameScriptThing's flattened default body: 1 slot v CScriptThing's 79),
# so neither APPEND nor OVERRIDE can be read from it; and a target slot below the base's count is never an APPEND.
BASE = {}
for l in open('ghidra_out/rtti_bases.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 3: BASE[q[1]] = [d.split('@')[0] for d in q[3].split(';') if d.endswith('@0')]
def primary_count(c):
    v = [len(sl) for (k, va), sl in VT.items() if k == c and COL.get((k, va)) == '0']
    return max(v) if v else 0
def base_count(c):
    return max([primary_count(b) for b in BASE.get(c, [])] or [0])
def undname(s):
    r = subprocess.run(['llvm-undname', s], capture_output=True, text=True); o = r.stdout.strip().split('\n')
    return o[-1] if o else ''
def norm_params(p):
    p = re.sub(r'\b(class|struct|enum|union)\s+', '', p).strip()
    if p in ('', 'void'): return ()
    res, depth, cur = [], 0, ''
    for ch in p:
        if ch in '<(': depth += 1
        if ch in '>)': depth -= 1
        if ch == ',' and depth == 0: res.append(cur); cur = ''; continue
        cur += ch
    res.append(cur); out = []
    for q in res:
        toks = re.findall(r'\w+|[*&<>:,()\[\]]', q)
        if toks and toks[0] == 'const':   # `const T &` -> `T const &`
            i = 1
            while i < len(toks) and toks[i] not in ('*', '&'): i += 1
            toks = toks[1:i] + ['const'] + toks[i:]
        out.append(' '.join(toks).replace('__ptr64', '').strip())
    return tuple(out)
def key_of_demangled(d):
    """(method, params, const) from an undname / clang string."""
    if '[scalar deleting]' in d or '[vector deleting]' in d or "`scalar deleting destructor'" in d or "`vector deleting destructor'" in d \
       or '~' in d.split('(')[0]:
        return ('~', (), False)
    m = re.search(r'(?:::)?(~?\w+|operator\s*\S+?)\s*\((.*)\)\s*(const)?\s*(?:\[.*\])?\s*$', d)
    if not m: return (d, (), False)
    return (m.group(1), norm_params(m.group(2)), bool(m.group(3)))
def retail_key(a):
    s = NAME.get(a)
    if not s: return None
    if s.startswith('??_G') or s.startswith('??_E'): return ('~', (), False)
    return key_of_demangled(undname(s))
def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)
    return re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)
def bodies(path, cls):
    """[(line, [macros] or None if complex)] for each `class|struct cls ... {` body."""
    L = strip_comments(open(path, encoding='utf-8', errors='replace').read()).split('\n'); stack = []; guard = None; res = []
    for i, l in enumerate(L):
        s = l.strip(); m = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', s)
        if m:
            k, rest = m.group(1), m.group(2).strip()
            if k == 'ifndef' and guard is None and i + 1 < len(L) and re.match(r'#\s*define\s+' + re.escape(rest) + r'\b', L[i + 1].strip()):
                guard = rest; stack.append(('guard', [])); continue
            if k == 'ifdef': stack.append(('def', [rest]))
            elif k == 'ifndef': stack.append(('ndef', [rest]))
            elif k == 'if':
                ms = re.findall(r'defined\s*\(?\s*(\w+)\s*\)?', rest)
                stack.append(('def', ms) if ms and '!' not in rest and '||' not in rest else ('complex', [rest]))
            elif k in ('elif', 'else') and stack:
                kind, ms = stack.pop()
                stack.append(('ndef', ms) if (k == 'else' and kind == 'def' and len(ms) == 1) else ('def', []) if (k == 'else' and kind == 'ndef') else ('complex', ms))
            elif k == 'endif' and stack: stack.pop()
            continue
        if re.match(r'^\s*(class|struct)\s+(?:FABLE_\w+\s+)?' + re.escape(cls) + r'\b[^;]*$', l) and ('{' in l or (i + 1 < len(L) and L[i + 1].strip().startswith('{')) or ':' in l):
            need = []
            for kind, ms in stack:
                if kind == 'guard' or kind == 'ndef': continue
                if kind == 'def': need += ms
                else: need = None; break
            res.append((i + 1, need))
    return res
def base_optins(path):
    L = open(path, encoding='utf-8', errors='replace').read().split('\n'); res = []
    for i, l in enumerate(L):
        m = re.match(r'\s*#\s*ifndef\s+(FABLE_\w+)\s*$', l)
        if m and any('#error' in x and 'before including' in x for x in L[i + 1:i + 4]): res.append(m.group(1))
    return res
def probe(cls, hdr, macros, tag):
    # a header's stated contract (`#error ... define FABLE_X ...`) adds FABLE_X, up to 6 rounds (as alone.py ALONE_ITER)
    macros = list(macros)
    for _ in range(6):
        H, err = probe1(cls, hdr, macros, tag)
        add = [x for x in re.findall(r'\b(FABLE_RETAIL_\w+)\b', err or '') if x not in macros] if err and 'define' in err else []
        if H is not None or not add: return H, err
        macros += add
    return H, err
def probe1(cls, hdr, macros, tag):
    p = f'{W}/work/vt/{tag}.cpp'
    open(p, 'w').write(''.join(f'#define {m}\n' for m in dict.fromkeys(macros)) + ''.join(f'#include "{x}"\n' for x in PRE) + f'#include "{hdr}"\n' + ''.join(f'#include "{x}"\n' for x in POST) +
                       f'struct FableVtProbe : {cls} {{ FableVtProbe(); virtual ~FableVtProbe(); virtual void fable_vt_probe_slot(); }};\n'
                       'void fable_vt_probe_use(FableVtProbe* p) { p->fable_vt_probe_slot(); }\n')
    r = subprocess.run(['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility',
                        '-fms-compatibility-version=13.10', '-w', '-fno-rtti', '-Xclang', '-fno-wchar', '-I' + inc, '-isystem', S + '/wine/vc71/include',
                        '-Xclang', '-fdump-vtable-layouts', '-emit-llvm', '-S', '-o', os.devnull, p], capture_output=True, text=True, errors='replace')
    err = [l for l in r.stderr.split('\n') if ' error: ' in l]
    if err: return None, err[0].replace(inc + '/', '')[:220]
    # the primary vftable of FableVtProbe: "VFTable for 'X' in 'FableVtProbe'" whose entries end with the probe slot
    blocks = re.split(r'\n(?=VFTable for )', r.stdout)
    for b in blocks:
        h = b.split('\n', 1)[0]
        if not re.match(r"VFTable for '.*' in 'FableVtProbe'", h) and h != "VFTable for 'FableVtProbe' (2 entries)." and not h.startswith("VFTable for 'FableVtProbe'"): continue
        ents = [re.sub(r'^\s*\d+ \| ', '', l) for l in b.split('\n')[1:] if re.match(r'^\s*\d+ \| ', l)]
        if not any('fable_vt_probe_slot' in e for e in ents): continue
        # the probe's own destructor overrides the class's destructor slot: keep it there as `~`. When it is the last entry it was
        # appended (the class has no virtual destructor) and is dropped; the probe's extra slot is always dropped.
        own = [e for e in ents if 'fable_vt_probe_slot' not in e]
        if own and 'FableVtProbe::~' in own[-1]: own = own[:-1]
        own = [('~FableVtProbe() [scalar deleting]' if 'FableVtProbe::~' in e else e) for e in own]
        return own, None
    return None, 'NO_PRIMARY_VFTABLE'
# ---- HP10 baseprobe: for each base class, every body of engine/<Class>.h probed alone (its branch's macros + the header's stated
# contracts + DEF_CLASS_BASE / CCHARSTRING / CTCBASE + extra macros). Per body: the header slot count v the retail primary count,
# and the first slot where the header and retail disagree. Retail slot j: destructor -> '~'; 0x00BFEA08 (_purecall, self_symbols
# LIBRARY_MATCH) -> the header slot must be pure ([pure] in clang's dump); else the PDB-checked name at the address (NAME), and
# when there is none the header's own declaration at j is reported (NAMED_BY_HEADER) for the two-set mangling check.
PURE = '00bfea08'
out = open(outp, 'w'); out.write('class\tn_retail\tbody_line\tmacros\tn_header\tverdict\tfirst_bad\tby_header\n')
for cls in classes:
    vts = [(k, v) for k, v in VT.items() if k[0] == cls and COL.get(k) == '0']
    if not vts: out.write(f'{cls}\t-\t-\t-\t-\tNO_RTTI\t-\t-\n'); continue
    (c, vt), sl = max(vts, key=lambda x: len(x[1])); n = len(sl); hdr = f'engine/{cls}.h'
    if not os.path.exists(f'{inc}/{hdr}'): out.write(f'{cls}\t{n}\t-\t-\t-\tNO_HEADER\t-\t-\n'); continue
    for bl, need in bodies(f'{inc}/{hdr}', cls):
        if need is None: out.write(f'{cls}\t{n}\t{bl}\t-\t-\tCOMPLEX_CONDITION\t-\t-\n'); continue
        macros = base_optins(f'{inc}/{hdr}') + need + extra
        H, err = probe(cls, hdr, macros, f'base_{cls}_{bl}')
        mtxt = '+'.join(dict.fromkeys(macros)) or '-'
        if H is None: out.write(f'{cls}\t{n}\t{bl}\t{mtxt}\t-\tPROBE_FAIL\t{err}\t-\n'); continue
        bad = '-'; byh = []
        for j in range(min(n, len(H))):
            f = sl.get(j, ''); hk = key_of_demangled(H[j])
            if j == 0 and hk[0] == '~':
                if f in NAME and not (NAME[f].startswith('??_G') or NAME[f].startswith('??_E')): bad = f'{j}:dtor_v_{NAME[f][:40]}'; break
                continue
            if f == PURE:
                if '[pure]' not in H[j]: bad = f'{j}:retail_pure_header_not({H[j][:50]})'; break
                continue
            if '[pure]' in H[j]: bad = f'{j}:header_pure_retail_{f}'; break
            rk = retail_key(f)
            if rk is None: byh.append(f'{j}={H[j][:60]}'); continue
            if hk != rk and not (rk[0] == hk[0] == '~'): bad = f'{j}:header {H[j][:50]} | retail {NAME.get(f, "?")[:50]}'; break
        v = 'MISMATCH' if bad != '-' else ('FULL' if len(H) >= n else 'SHORT')
        out.write(f'{cls}\t{n}\t{bl}\t{mtxt}\t{len(H)}\t{v}\t{bad}\t{";".join(byh) or "-"}\n')
print('done')
