"""gen_lib.py: shared pieces of GEN1's probe and generator. Identifier-only renames of a row source, compile at the row's own path,
symbol diff -> rename map, objeq_rename proof plus a .text / relocation reading of any failure. Run under gen1/env.sh (FABLE_ROOT = worktree)."""
import os, re, sys, subprocess, struct, json
W = os.environ['FABLE_ROOT']
LT = os.path.join(W, 'tools/decomp_pipeline/linux_lane/lane_tools')
sys.path.insert(0, os.path.join(LT, 'coordinator')); sys.path.insert(0, os.path.join(LT, 'naming_batch'))
from objeq_rename import coff   # noqa: E402

TOK = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_]\w*|.', re.S)

def rename_tokens(txt, mp):
    """replace whole identifier tokens of code (never inside comments, strings or char literals). mp: {old: new}. Returns (text, count)."""
    out = []; n = 0
    for m in TOK.finditer(txt):
        t = m.group(0)
        if t in mp: out.append(mp[t]); n += 1
        else: out.append(t)
    return ''.join(out), n

def code_tokens(txt):
    return [m.group(0) for m in TOK.finditer(txt) if re.fullmatch(r'[A-Za-z_]\w*', m.group(0))]

def set_leaf(txt, new_sym):
    m = re.search(r'^// Leaf:[ \t]*(\S*)[^\n]*$', txt, re.M)
    if m: return txt[:m.start(1)] + new_sym + txt[m.end(1):]
    return '// Leaf: %s\n' % new_sym + txt

def flags_of(kv):
    return [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3', 'none', '(none)')]

def cc(src, obj, kv):
    r = subprocess.run(['nice', '-n', '10', 'python3', '-I', os.path.join(LT, 'c32x/fx/cc.py'), src, obj] + flags_of(kv), capture_output=True, text=True)
    return (r.returncode == 0 and os.path.exists(obj)), (r.stdout + r.stderr)[-1500:]

def symbols(obj):
    secs, syms = coff(obj)
    return secs, syms

def def_names(obj):
    secs, syms = coff(obj)
    return {s['name'] for s in syms.values() if s['sec'] > 0}

def name_set(obj):
    secs, syms = coff(obj)
    keep = lambda s: not s['name'].startswith('.') and s['cls'] != 103 and s['name'] not in ('@comp.id', '@feat.00')
    return {s['name'] for s in syms.values() if keep(s)}

def mangled_sub(sym, old, new):
    """replace the identifier `old` in a decorated name where it stands as a whole name fragment (preceded by ? @ or a U/V/W class key
    after a type code, followed by @). Used to predict and to pair; the symbol diff is the truth."""
    if sym == '_' + old or sym.startswith('_' + old + '@') or sym.startswith('@' + old + '@'):
        return sym[0] + new + sym[1 + len(old):]
    s2 = re.sub(r'^(\?\?(?:_[0-9A-Z]|[0-9A-Z]))' + re.escape(old) + r'(?=@)', lambda m: m.group(1) + new, sym)   # ??0 / ??1 / ??4 / ??_7 / ??_G<class>@
    return re.sub(r'(?:(?<=[?@$])|(?<=[UVW]))' + re.escape(old) + r'(?=@)', new, s2)

def symbol_map(head_obj, new_obj, old, new):
    """pair HEAD-only and new-only external names; returns (map list, unpaired_head, unpaired_new)"""
    a, b = name_set(head_obj), name_set(new_obj)
    ra, rb = sorted(a - b), set(b - a); mp = []; un = []
    for x in ra:
        y = mangled_sub(x, old, new)
        if y in rb: mp.append((x, y)); rb.discard(y)
        else: un.append(x)
    if len(un) == 1 and len(rb) == 1: mp.append((un[0], rb.pop())); un = []
    return mp, un, sorted(rb)

def objeq(head_obj, new_obj, mp, mapfile):
    open(mapfile, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % xy for xy in mp))
    r = subprocess.run(['python3', os.path.join(LT, 'coordinator/objeq_rename.py'), head_obj, new_obj, mapfile], capture_output=True, text=True)
    return r.returncode == 0, r.stdout.strip().splitlines()

def text_reloc_check(head_obj, new_obj, mp):
    """the probe's own reading: every code section (IMAGE_SCN_CNT_CODE) byte-identical and its relocations equal under the map;
    returns (code_ok, list of non-code sections that differ in raw bytes)"""
    m = dict(mp)
    hs, hy = coff(head_obj); ns, ny = coff(new_obj)
    def rel(s, syms, mapped):
        out = []
        for off, si, ty in s['rel']:
            nm = syms[si]['name'] if si in syms else '#%d' % si
            out.append((off, ty, m.get(nm, nm) if mapped else nm))
        return out
    code_ok = True; data_diff = []
    hc = [s for s in hs if not s['name'].startswith('.debug')]; nc = [s for s in ns if not s['name'].startswith('.debug')]
    if len(hc) != len(nc): return False, ['section count %d v %d' % (len(hc), len(nc))]
    for x, y in zip(hc, nc):
        if x['ch'] & 0x20:
            if x['raw'] != y['raw'] or rel(x, hy, True) != rel(y, ny, False) or x['ch'] != y['ch']: code_ok = False
        elif x['raw'] != y['raw'] or rel(x, hy, True) != rel(y, ny, False):
            data_diff.append('%s(%d v %d bytes)' % (x['name'], x['size'], y['size']))
    return code_ok, data_diff

def rename_member(txt, cls, ident, new):
    """rename the member `ident` of class `cls` only: inside the body of `struct|class cls {...}` and after `cls ::`. Returns (text, count)."""
    ms = list(TOK.finditer(txt)); code = [(i, m) for i, m in enumerate(ms) if not m.group(0).startswith(('//', '/*')) and not m.group(0).isspace()]
    toks = [m.group(0) for _, m in code]; hit = set()
    for j in range(len(toks) - 1):
        if toks[j] in ('struct', 'class') and toks[j + 1] == cls:
            k = j + 2
            while k < len(toks) and toks[k] not in ('{', ';'): k += 1
            if k < len(toks) and toks[k] == '{':
                d = 0
                for q in range(k, len(toks)):
                    d += {'{': 1, '}': -1}.get(toks[q], 0)
                    if toks[q] == ident and d >= 1: hit.add(q)
                    if d == 0: break
        if toks[j] == cls and j + 3 < len(toks) and toks[j + 1] == ':' and toks[j + 2] == ':' and toks[j + 3] == ident: hit.add(j + 3)
    out = []; pos = 0
    hitpos = {code[q][1].start(): code[q][1].end() for q in hit}
    for s in sorted(hitpos):
        out.append(txt[pos:s]); out.append(new); pos = hitpos[s]
    out.append(txt[pos:])
    return ''.join(out), len(hit)

def rename_member_uses(txt, cls, ident, new):
    """rename_member, plus member-access uses `.ident` / `->ident` when no other class of the text declares a member `ident`
    (tests call the member through an object)."""
    t2, n = rename_member(txt, cls, ident, new)
    others = [m.group(1) for m in re.finditer(r'\b(?:struct|class)\s+(\w+)[^;{]*\{', t2) if m.group(1) != cls]
    for o in others:
        _, k = rename_member(t2, o, ident, ident + '__probe')
        if k: return t2, n
    ms = list(TOK.finditer(t2)); code = [m for m in ms if not m.group(0).startswith(('//', '/*')) and not m.group(0).isspace()]
    hits = []
    for i in range(1, len(code)):
        if code[i].group(0) == ident and (code[i - 1].group(0) == '.' or (code[i - 1].group(0) == '>' and i > 1 and code[i - 2].group(0) == '-')):
            hits.append(code[i])
    out = []; pos = 0
    for m in hits: out.append(t2[pos:m.start()]); out.append(new); pos = m.end()
    out.append(t2[pos:])
    return ''.join(out), n + len(hits)
