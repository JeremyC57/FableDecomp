#!/usr/bin/env python3
"""blocks.py [CLASS...]: complete virtual functions for the shared headers of the engine tables, add-only and off by default.
 in-class form   the header has a class with virtual functions: the missing ones go in under `#ifdef FABLE_RETAIL_VT_<CLASS>`; an existing declaration that
                 contradicts retail (wrong signature / order) is hidden under the same switch; the switch also turns on the switches the body needs.
 prepended form  no such class: a complete class (bases, virtual functions, members) above the present text. It defines the header's own include guard, so the
                 present text drops out when the switch is on (`below` is impossible: the present text would define the class first).
Output: blocks/engine/<header>.h = present header + block (an overlay: FABLE_HDR_OVERLAY=blocks), blocks/<Class>.diff, blocks/MACROS.tsv (class, header, switch).
A diff has only `+` lines (checked)."""
import collections, csv, difflib, os, re, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import decl, fix_row as F, rowmodel as RM, slottab as ST, claims
W, T = ST.W, ST.T; B = os.environ['S'] + '/research/C5/blocks'; INC = W + '/rebuild/include/'
H = {r['class']: r for r in csv.DictReader(open(T + '/HEADERS.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
STAT = {l.split('\t')[0]: l.split('\t')[2] for l in open(T + '/hp/done.tsv')}
MODE = json.load(open(T + '/mode.json')) if os.path.exists(T + '/mode.json') else {}
MODE.update({c: 'pre' for c in ('CEngineInternalPrimitiveParticleGroup', 'CNavNavigableLeafNode', 'CKeyboard', 'CContainmentVolume')})
STAT['C3DMesh2'] = 'RIGHT'                                 # right with the present switches (HELPERPOINTS, CANRELOCATEDATA); its inline asserts use __LINE__, so no lines are added
FORCE = json.load(open(T + '/force.json')) if os.path.exists(T + '/force.json') else {}
TABC = {ST.pdbclass(r['table'])[0] for r in ST.TAB}
VA = {}
for x in csv.DictReader(open(T + '/SLOTTAB.tsv'), delimiter='\t'):
    c, b = ST.pdbclass(x['table'])
    if not b: VA[c, int(x['slot'])] = x['fn']
NM = {}                                                      # method -> address, for functions that stand only in the table of a second base
for x in csv.DictReader(open(T + '/SLOTTAB.tsv'), delimiter='\t'):
    c, b = ST.pdbclass(x['table'])
    for y in (x['pdb'] + ' ' + x['landed']).split():
        m = re.match(r'\?(\w+)@%s@@' % re.escape('@'.join(reversed(c.split('::')))), y)
        if b and m: NM[c, m[1]] = (x['slot'], x['fn'], b)
LAY = collections.defaultdict(list)
for l in open(W + '/ghidra_out/struct_layouts_egor.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) == 5: LAY[p[0]].append((int(p[2]), p[3], p[4], int(p[1])))
def sw(c): return 'FABLE_RETAIL_VT_' + re.sub(r'\W+', '_', c.split('<')[0].split('::')[-1] if c.split('::')[0] == 'NParticleEngine' and c.count('::') == 1 else c.split('<')[0]).upper()
EXTRA = {'CEngineInternalPrimitiveParticleGroup', 'CNavNavigableLeafNode', 'CKeyboard'}     # bases without a table in the list whose own header is not complete by itself
def needs(c):
    if c in EXTRA: return True
    if c in H and (STAT.get(c) == 'RIGHT' or (c not in TABC and c in F.hdrs())): return False
    return True
def switches(cond):
    """the macros that make a list of #if conditions true, and those that must stay off"""
    on, off = [], []
    for c in cond:
        neg = c.startswith('!') and not c.startswith('!defined') and '(' not in c[:2]; d = c.lstrip('!')
        if re.match(r'^\w+$', d) and d.startswith('FABLE'): (off if c[0] == '!' else on).append(d); continue
        for part in re.split(r'&&', c):
            alt = [x.strip(' ()') for x in part.split('||')]
            m = re.search(r'(!?)\s*defined\s*\(?\s*(\w+)', alt[0])
            if m and m[2].startswith('FABLE') and not c.startswith('!('): (off if m[1] else on).append(m[2])
    return on, off
import headers as HH
def basehdr(q):
    p, L = basehdr_(q)
    L = L + [x for x in ALSO.get(q, []) if q not in PLAN]
    return p, L + (['FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33'] if q == 'CEngineSimulationBase' else [])
def basehdr_(q):
    if q == 'C3DMesh2': return 'engine/C3DMesh2.h', ['FABLE_RETAIL_C3DMESH2_HELPERPOINTS', 'FABLE_RETAIL_C3DMESH2_CANRELOCATEDATA']
    """(include path, [switches]) that give base q completely"""
    if needs(q) and q in PLAN and q not in COMPLETE: return PLAN[q][0], [sw(q)]
    h = F.hdrs().get(q)
    if h: return h[0], [x for x in h[1].split('\n#define ') if x]
    r = H.get(q); return (r['header'].replace('rebuild/include/', ''), []) if r and r['header'] != '-' else (None, [])
def vlist(c, skip=(), only=None):
    out = []
    for k, ac, txt, nm, new in decl.own(c):
        if nm in skip or (only is not None and F.key(nm) not in only): continue
        if k is None and (c, nm) in NM: out.append((ac, '    %-120s // slot %s of the %s table 0x%s' % (txt, NM[c, nm][0], NM[c, nm][2], NM[c, nm][1].upper()))); continue
        out.append((ac, '    %-120s // slot %s%s' % (txt, k, ' 0x' + VA[c, k].upper() if (c, k) in VA else ' (new)' if new else '')))
    L = []; a = None
    for ac, t in out:
        if ac != a: L.append(ac + ':'); a = ac
        L.append(t)
    return L, a
def short(c): return c.split('::')[-1].split('<')[0]
def forwards(c, text):
    f, nested = decl.forward(decl.deps([c])); L = []; b = RM.blank(text)
    for l in f:
        m = re.match(r'(class|struct|enum|union) (\w+);$', l)
        if m:
            if m[2] == short(c): continue
            if m[1] == 'enum':
                p = 'engine/%s.h' % m[2]; l = '#include "%s"' % p if os.path.exists(INC + p) else l
                if p in text: continue
            else:
                d = re.search(r'\b(class|struct)\s+%s\b' % m[2], b)
                if d: l = '%s %s;' % (d[1], m[2])
        L.append(l)
    for x, k in nested:
        q = x.split('::')
        if len(q) == 2 and re.match(r'N[A-Z]', q[0]): L.append('namespace %s { %s %s; }' % (q[0], k, q[1]))
    return L
def inclass(c, text):
    n = short(c); bs = HH.bodies(text, n); cs = [x for x in RM.classes(text) if x.name.split('::')[-1] == n]
    best = None
    for (cond, base, body), k in zip(bs, cs):
        if len(bs) != len(cs): return None
        if 'virtual' not in RM.blank(body) and not base: continue
        nv = len(re.findall(r'\bvirtual\b', RM.blank(body))); on, off = switches(cond)
        have = [x for x in F.lbases(k) if F.pdbname(x) and not F.plain(F.pdbname(x))]
        if sorted(have) != sorted(F.roots(c)): continue
        # a body whose bases are spelled by a macro or that lacks a secondary base is no candidate
        if best is None or nv > best[0]: best = (nv, k, on, off, cond)
    if not best: return None
    nv, k, on, off, cond = best; ms = RM.members(text, k); own = decl.own(c); names = {F.key(o[3]) for o in own}; force = set(FORCE.get(c, []))
    vs = [m for m in ms if re.match(r'[\w\s]*\bvirtual\b', m[2])]; got = [F.key(RM.method(m[2])) for m in vs]; new = [F.key(o[3]) for o in own if o[4] and F.key(o[3]) != '~']
    gn = [g for g in got if g in set(new)]
    hide = set(force)
    if gn != [x for x in new if x in set(gn)] or (gn and set(new) - set(gn)): hide |= set(new)          # order of the first declarations counts
    cnt = collections.Counter(F.key(o[3]) for o in own); gc = collections.Counter(got)
    for x in names:
        if x != '~' and gc[x] and gc[x] < cnt[x]: hide.add(x)
    todo = {x for x in names if not gc[x] or x in hide}
    nonv = [m for m in ms if '(' in RM.blank(m[2]) and m not in vs and F.key(RM.method(m[2])) in todo | ({'~'} & names) and not re.match(r'(static|friend|typedef|class|struct|enum|union|#)\b', m[2]) and RM.method(m[2]) != n and '(*' not in m[2]]
    if any(F.key(RM.method(m[2])) == '~' for m in nonv): todo |= {'~'} & names if not gc['~'] else set()
    if not todo: return 'complete'
    ins = collections.defaultdict(list); lines = text.split('\n'); start = [0]
    for l in lines: start.append(start[-1] + len(l) + 1)
    def lineof(p):
        import bisect; return bisect.bisect_right(start, p) - 1
    gone = [m for m in vs + nonv if F.key(RM.method(m[2])) in todo]; spans = []
    for m in gone:
        a, z = lineof(m[0]), lineof(m[1] - 1); seg = RM.blank('\n'.join(lines[a:z + 1])).strip(); own_ = RM.blank(m[2]).strip()
        spans.append((a, z, seg.replace(' ', '') == own_.replace(' ', '')))
    if any(not ok for a, z, ok in spans): return 'shared line'
    M = sw(c)
    for a, z, ok in spans: ins[a].append('#ifndef ' + M); ins[z + 1].insert(0, '#endif')
    body, last = vlist(c, only=todo); co = lineof(k.open) + 1
    if lineof(k.open) == lineof(k.close): return 'one-line class'
    # right behind the brace; the access that held there comes back
    acc = 'private' if k.key == 'class' else 'public'
    tail = lines[lineof(k.open)][k.open - start[lineof(k.open)] + 1:]; m = re.search(r'(public|protected|private)\s*:', RM.blank(tail)); acc = m[1] if m else acc
    inner = [x.split('::')[-1] for x in decl.deps([c]) if x.startswith(c + '::') and not re.search(r'\b(class|struct|enum)\s+%s\b' % x.split('::')[-1], RM.blank(text)[k.open:k.close])]
    ins[co] = ['#ifdef ' + M] + (['public:'] + ['    class %s;' % x for x in inner] if inner else []) + body + [acc + ':', '#endif'] + ins[co]
    # forward declarations directly above the class (outside a namespace / template line)
    cl = lineof(k.start); ns = re.search(r'namespace\s+\w+\s*\{[^{}]*$', RM.blank(text)[:k.start]); cl2 = lineof(ns.start()) if ns and '{' in lines[lineof(ns.start())] else cl
    while cl2 and re.match(r'\s*(#\s*pragma pack|template)', lines[cl2 - 1]): cl2 -= 1
    if sum(1 for l in lines[cl2:cl] if re.match(r'\s*#\s*(if|else|endif)', l)): cl2 = cl if not ns else cl2
    ins[cl2] = ['#ifdef ' + M] + forwards(c, text) + ['#endif'] + ins[cl2]
    pre = ['// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.', '#ifdef ' + M]
    for x in dict.fromkeys(basesw(c) + on + ALSO.get(c, [])): pre += ['#ifndef ' + x, '#define ' + x, '#endif']
    for x in off: pre += ['#undef ' + x]
    pre += ['#endif']; ins[0] = pre + ins[0]
    out = []
    for i, l in enumerate(lines + ['']):
        out += ins.get(i, [])
        if i < len(lines): out.append(l)
    return '\n'.join(out)
def basesw(c):
    L = []
    for b, o in decl.V(c).rec(c)[0]: L += basehdr(b)[1]
    return L
def members_of(c, text):
    """member lines behind the base subobjects: from the generated flat class of the header (retail notes included), else from the PDB layout"""
    v = decl.V(c); bs = [(b, o) for b, o in v.rec(c)[0]]; end = max([(o or 0) + max(F.size(b), 0) for b, o in bs] + [4 if v.table(c) and not bs else 0]); n = short(c); L = []; at = end
    if not bs and v.table(c): end = 4
    for k in [x for x in RM.classes(text) if x.name.split('::')[-1] == n]:
        body = text[k.open + 1:k.close].split('\n')
        if '__vftable' not in text[k.open:k.close]: continue
        st_ = []; at = {}
        for l in body:                                       # one member per offset; the text of an opt-in switch is left out
            x = re.match(r'\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b', l)
            if x:
                if x[1] == 'endif': st_ and st_.pop()
                elif x[1] in ('else', 'elif'): st_[-1:] = [not st_[-1]] if st_ else []
                else: st_.append(x[1] == 'ifndef')
                continue
            m = re.search(r'//\s*\+0x([0-9a-fA-F]+)', l)
            if m and all(st_) and int(m[1], 16) >= end and ';' in l.split('//')[0] and 'std::' not in l.split('//')[0] and int(m[1], 16) not in at: at[int(m[1], 16)] = 1; L.append(re.sub(r'\b_func_\w+\s*\*', 'void*', l.rstrip()))
        return L, end, 'flat class of this header'
    rows = LAY.get(n, []); size = F.size(c); by = sorted(rows); i = 0
    SC = {'long': 'long', 'ulong': 'unsigned long', 'int': 'int', 'uint': 'unsigned int', 'float': 'float', 'bool': 'bool', 'uchar': 'unsigned char', 'char': 'char', 'short': 'short', 'ushort': 'unsigned short', 'longlong': '__int64', 'ulonglong': 'unsigned __int64', 'double': 'double'}
    if not rows or rows[0][3] != size: return (['    unsigned char _body[0x%x];' % (size - end)] if size > end else []), end, 'size only'
    seen = set()
    for i, (o, ty, nm, sz) in enumerate(by):
        nx = by[i + 1][0] if i + 1 < len(by) else size
        if o < end or nx == o: continue
        w = nx - o; nm = re.sub(r'\W', '_', nm)
        if nm == '_padding_' or nm in seen or nm == n: nm = '_pad_0x%02x' % o
        seen.add(nm)
        if ty in SC and nm[:4] != '_pad': L.append('    %-24s %s;%s' % (SC[ty], nm, ' ' * 8) + '// +0x%02x' % o)
        else: L.append('    unsigned char            %s[0x%x];        // +0x%02x %s' % (nm, w, o, '' if nm[:4] == '_pad' else ty))
    return L, end, 'PDB layout (debug sizes; check container members against retail)'
def prepended(c, text, path):
    n = short(c); gs = list(dict.fromkeys(re.findall(r'#\s*ifndef\s+(FABLE_ENGINE_\w+_H)', text))); g = '\n#define '.join(gs) if gs else 'FABLE_ENGINE_%s_H' % re.sub(r'\W+', '_', path.split('/')[-1][:-2]).upper(); M = sw(c); v = decl.V(c)
    L = ['// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.', '#ifdef ' + M, '#ifndef ' + g.split('\n')[0], '#define ' + g, '#include "rebuild_abi.h"']
    bs = [(b, o) for b, o in v.rec(c)[0]]; names = []
    for b, o in bs:
        p, s = basehdr(b)
        for x in s: L += ['#ifndef ' + x, '#define ' + x, '#endif']
        if p: L.append('#include "%s"' % p)
        names.append('public ' + (b if b.startswith('NParticleEngine::') and not c.startswith('NParticleEngine::') else decl.fix(b.replace('NParticleEngine::', ''))))
    q = c.split('::'); ix = L.index('#include "rebuild_abi.h"') + 1; L[ix:ix] = forwards(c, '')
    ns = q[0] if len(q) > 1 and re.match(r'N[A-Z]', q[0]) else ''; outer = q[1:-1] if ns else q[:-1]
    if ns: L.append('namespace %s {' % ns)
    tp = '<' in c
    if tp: L.append('template<class TKey, class TParam>')
    if outer: L += ['class %s { public:' % ' { public: class '.join(outer)]
    L.append('class %s%s {' % (n, ' : ' + ', '.join(names) if names else ''))
    inner = [x.split('::')[-1] for x in decl.deps([c]) if x.startswith(c + '::')]
    if inner: L += ['public:'] + ['    class %s;' % x for x in inner]
    own, a = vlist(c); mem, end, src = members_of(c, text)
    for l in mem:                                            # pointer members of the flat class
        m = re.match(r'\s*(?:const )?(C\w+|I[A-Z]\w+)\s*\*', l)
        if m and not re.search(r'\b(class|struct) %s;' % m[1], '\n'.join(L)) and m[1] != n and '%s.h' % m[1] not in '\n'.join(L): L.insert(L.index('#include "rebuild_abi.h"') + 1, 'class %s;' % m[1])
    L += own
    if not any(o[3][0] == '~' for o in decl.own(c)): L.append('    // the destructor is implicit (compiler-made in the PDBs)')
    if mem: L += ['public:   // members: ' + src] + mem
    L.append('};' + ' };' * len(outer))
    if ns: L.append('}')
    return '\n'.join(L + ['#endif', '#endif', text])
import claims
HELD = {}; PLAN = {}; COMPLETE = set()
def switched_off(t, ms):
    """the header as the compiler sees it with every VT switch off (the block's comment line taken away)"""
    out = []; st = []
    for l in t.split('\n'):
        m = re.match(r'#(ifdef|ifndef|if|else|endif)\b\s*(\w*)', l.strip().replace('# ', '#'))
        if m and m[1] in ('ifdef', 'ifndef', 'if'):
            vt = m[2] in ms; st.append((vt, m[1] == 'ifndef'))
            if vt: continue
        elif m and m[1] == 'endif':
            vt, keep = st.pop()
            if vt: continue
        if all(k or not v for v, k in st) and not re.match(r'// (Virtual functions as in both PDBs and in|Complete class \(bases, virtual)', l): out.append(l)
    return '\n'.join(out).strip('\n')
def pin(t):
    """FABLE_STATIC_ASSERT( -> FABLE_STATIC_ASSERT_AT(<its present line>, : the typedef name must not move with the added lines (GOTCHAS, landing fz)"""
    return '\n'.join(re.sub(r'^(\s*)FABLE_STATIC_ASSERT\(', lambda m: '%sFABLE_STATIC_ASSERT_AT(%d, ' % (m[1], i), l) if not re.match(r'\s*#\s*define', l) else l for i, l in enumerate(t.split('\n'), 1))
# switches of the present header that belong to the complete table (found by the probe)
ALSO = {'CEngineInternalPrimitiveOcclusionBase': ['FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO', 'FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT']}
def order():
    seen = []
    def go(c):
        if c in seen or c not in H: return
        for b, o in decl.V(c).rec(c)[0]: go(b)
        seen.append(c)
    for c in H: go(c)
    return seen
def main(A):
    os.makedirs(B + '/engine', exist_ok=True); st = collections.Counter(); mac = []; cur = {}; log = []
    for c in order():
        if not needs(c) or F.plain(c) and c not in TABC or c == 'CShaderBase': continue
        r = H[c]; p = r['header'].replace('rebuild/include/', '') if r['header'] != '-' else 'engine/%s.h' % re.sub(r'\W+', '_', c.split('<')[0].replace('NParticleEngine::', ''))
        if claims.header('rebuild/include/' + p) or 'Chunk' in c or c in ('CASoundBank', 'CEnginePrimitiveRenderer', 'CLandscapeBackgroundTreeNode', 'NGameText::CDataBank', 'CEnginePrimitiveManagerRepeatedStaticMeshes'): HELD[c] = p; continue      # B's: no block
        PLAN[c] = (p, 1)
    for c in order():
        if c not in PLAN: continue
        p = PLAN[c][0]; orig = open(INC + p, encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n') if os.path.exists(INC + p) else ''; old = cur.get(p) or pin(orig); _ = (open(INC + p, encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n') if os.path.exists(INC + p) else '')
        mode = MODE.get(c, ''); new = inclass(c, old) if old and mode != 'pre' else None; form = 'in-class'
        if new == 'complete' and c in F.hdrs(): st['present header complete'] += 1; mac.append((c, p, F.hdrs()[c][1].replace('\n#define ', ' '))); log.append((c, p, F.hdrs()[c][1].replace('\n#define ', ' '), 'present', r['held'])); COMPLETE.add(c); continue
        if new is None or len(new) < 30: why = new or ''; new = prepended(c, old, p); form = 'prepended' + (' (%s)' % why if why else '')
        cur[p] = new; f = B + '/' + p; os.makedirs(os.path.dirname(f), exist_ok=True); open(f, 'w').write(new)
        d = list(difflib.unified_diff(old.split('\n'), new.split('\n'), 'a/rebuild/include/' + p, 'b/rebuild/include/' + p, lineterm='', n=2))
        off = switched_off(new, {sw(k) for k in PLAN})
        if off != pin(orig).strip('\n'): form += ' NOT ADD-ONLY'
        open(B + '/%s.diff' % re.sub(r'\W+', '_', c.split('<')[0]), 'w').write('\n'.join(d) + '\n')
        mac.append((c, p, sw(c))); st[form] += 1; log.append((c, p, sw(c), form, r['held']))
    open(B + '/MACROS.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in mac)); open(T + '/BLOCKS.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in log)); print(st, 'held', len(HELD)); open(T + '/HELDHDR.tsv', 'w').write(''.join('%s\t%s\n' % x for x in sorted(HELD.items())))
if __name__ == '__main__': main(sys.argv[1:])
