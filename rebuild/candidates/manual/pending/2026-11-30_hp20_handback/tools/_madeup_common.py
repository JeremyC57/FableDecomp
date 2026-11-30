import sys, os, re, csv
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
addrs = open(argv[0]).read().split(); out = argv[1]; vout = argv[2]; os.makedirs(out, exist_ok=True)
# Retry pass (optional 4th argument, a precheck log of an earlier run): a row whose compile stopped on a shared header's own
# `#error ... define FABLE_RETAIL_X before including it` gets X defined too (the header's stated prerequisite; nothing else changes).
PREREQ = {}
if len(argv) > 3:
    for l in open(argv[3]):
        m = re.match(r'FAIL \S*/([0-9a-f]{8})\.cpp .*define (FABLE_\w+) before including it', l)
        if m: PREREQ.setdefault(m.group(1), []).append(m.group(2))
ent = ns.landed_rows()
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
T3 = set()
for l in open('rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    for col in f[1:3]:
        T3 |= {x.lower() for x in re.findall(r'(?:0x)?([0-9A-Fa-f]{8})\b', col)}
LOCKS = os.environ['S'] + '/w22/nflocks'
def lock_owner(a):
    try: return open(f'{LOCKS}/{a}/owner').read().strip()
    except OSError: return 'released'
PDBN = [set(l.rstrip('\n').split('\t')[1] for l in open(f'ghidra_out/{n}_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
        for n in ('egor', 'fablewin')]
RTTI = {}
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    RTTI.setdefault(r['func_va'].lower(), []).append(r)
def access_letter(sym):
    m = re.search(r'@@([A-Z])[A-Z]{1,2}', sym) if not sym.startswith('??') else re.search(r'@@([A-Z])', sym)
    return m.group(1) if m else ''
BUILTIN = {'int', 'long', 'char', 'short', 'unsigned', 'signed', 'float', 'double', 'bool', 'void', '__int64', 'const', 'volatile', 'wchar_t'}

def parse_pdb(sym):
    if sym.startswith('??0') or sym.startswith('??1'):
        m = re.match(r'\?\?[01](\w+?)@(\w*?)@?@', sym); c = m.group(1) if m else None
        return (c, (c if sym[2] == '0' else '~' + c), m.group(2) if m else '') if c else (None, None, None)
    if sym.startswith('??'): return (None, None, None)
    m = re.match(r'\?(\w+)@(\w+?)@(?:(\w+?)@)?@', sym)
    return (m.group(2), m.group(1), m.group(3) or '') if m else (None, None, None)

def parse_self(sym):
    if sym.startswith('??'): return (None, None)
    m = re.match(r'\?(\w+)@(\w+?)@@', sym)
    return (m.group(2), m.group(1)) if m else (None, None)

def body_of(t, start):
    i = t.index('{', start) + 1; d = 1
    while i < len(t) and d:
        if t[i] == '{': d += 1
        elif t[i] == '}': d -= 1
        i += 1
    return i

def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t, flags=re.S)
    return re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)

def norm_params(p):
    p = re.sub(r'\b(class|struct|enum)\s+', '', p).strip()
    if p in ('', 'void'): return []
    res = []; depth = 0; cur = ''
    for ch in p:
        if ch in '<(': depth += 1
        if ch in '>)': depth -= 1
        if ch == ',' and depth == 0: res.append(cur); cur = ''; continue
        cur += ch
    res.append(cur); outp = []
    for q in res:
        q = q.split('=')[0].strip()
        toks = re.findall(r'\w+|[*&<>:,()\[\]]', q)
        if len(toks) > 1 and re.match(r'^[A-Za-z_]\w*$', toks[-1]) and toks[-1] not in BUILTIN and toks[-2] not in ('::',):
            toks = toks[:-1]
        outp.append(' '.join(toks))
    return outp

def norm_ret(r):
    r = re.sub(r'\b(class|struct|enum|virtual|static|inline|FABLE_\w+|__declspec\(\w+\))\s*', '', r)
    return ' '.join(re.findall(r'\w+|[*&<>:,]', r))

HDR = {}
def header_decls(path, cls, mem):
    """[(line_no, ret, params, const, cond)] for each declaration of mem inside a `class|struct cls {` body of header path."""
    if path not in HDR: HDR[path] = open(path, encoding='utf-8', errors='replace').read()
    t = HDR[path]; tc = strip_comments(t); lines = tc.split('\n')
    # condition stack per line
    conds = []; stack = []; guard = None
    for i, l in enumerate(lines):
        s = l.strip()
        m = re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', s)
        if m:
            k, rest = m.group(1), m.group(2).strip()
            if k == 'ifndef' and guard is None and i + 1 < len(lines) and re.match(r'#\s*define\s+' + re.escape(rest) + r'\b', lines[i + 1].strip()):
                guard = rest; stack.append(('guard', None)); conds.append(list(stack)); continue
            if k == 'ifdef': stack.append(('def', [rest]))
            elif k == 'ifndef': stack.append(('ndef', [rest]))
            elif k == 'if':
                ms = re.findall(r'defined\s*\(?\s*(\w+)\s*\)?', rest)
                stack.append(('def', ms) if ms and '!' not in rest and '&&' not in rest else ('complex', [rest]))
            elif k in ('elif', 'else'):
                if stack:
                    kind, ms = stack.pop()
                    stack.append(('ndef', ms) if (k == 'else' and kind == 'def' and len(ms) == 1) else ('def', ms) if (k == 'else' and kind == 'ndef') else ('complex', ms))
            elif k == 'endif':
                if stack: stack.pop()
        conds.append(list(stack))
    res = []
    for m in re.finditer(r'^\s*(?:class|struct)\s+(?:FABLE_\w+\s+)?' + re.escape(cls) + r'\s*(?::[^;{]*)?\{', tc, re.M):
        end = body_of(tc, m.start()); b0 = m.end()
        for d in re.finditer(r'(?:^|[;{}:\n])\s*((?:virtual\s+|static\s+|inline\s+|FABLE_\w+\s+)*[\w:<>,\s\*&]*?)\b' + re.escape(mem.lstrip('~')) + r'\s*\(([^;{)]*(?:\([^)]*\)[^;{)]*)*)\)\s*(const)?\s*(?:=\s*0\s*)?[;{]', tc[b0:end]):
            ln = tc[:b0 + d.start(1)].count('\n')
            ret = d.group(1)
            if mem.startswith('~'):
                if not ret.rstrip().endswith('~'): continue
                ret = ''
            res.append((ln, norm_ret(ret), norm_params(d.group(2)), bool(d.group(3)), conds[ln] if ln < len(conds) else [], 'virtual' in d.group(1)))
    return res

def find_header(cls):
    hs = []
    for dp, dn, fn in os.walk('rebuild/include'):
        if '_quarantine' in dp: continue
        for f in fn:
            if f.endswith('.h'):
                p = os.path.join(dp, f)
                if f == cls + '.h': hs.insert(0, p)
    return hs

vrows = []
