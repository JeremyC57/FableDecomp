#!/usr/bin/env python3
"""decl.py: C++ declarations of the virtual functions of a class from the FableWin.pdb type records (Ego_r where FableWin has none), in slot order.
own(c) -> [(slot in c's first table or None, access, text, method)], overloads of one name in reverse slot order (VC7.1 lays them out backwards).
deps(c) -> forward declarations the texts need. main(): writes one probe unit with every PDB class of the engine tables (bases and virtual functions only)
and the list of tables it must emit: tmp/probe_all.cpp."""
import collections, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pdbvirt
P = pdbvirt.load()
def V(c):
    for n in ('FableWin', 'Ego_r'):
        if P[n].rec(c): return P[n]
def key(v, i):
    return 'struct' if v.t[i][0] == 0x1505 else 'union' if v.t[i][0] == 0x1506 else 'class'
def named(v, i, out):
    """collects the class / enum type indexes a type mentions"""
    if i < 0x1000: return
    k, r = v.t[i]
    if k in (0x1001, 0x1002, 0x1503):
        m = struct.unpack_from('<I', r, 0)[0]; named(v, m, out)
    elif k in (0x1504, 0x1505, 0x1506): out[v.cls(i)] = key(v, i)
    elif k == 0x1507: out[r[12:].split(b'\0')[0].decode('latin1')] = 'enum'
    elif k in (0x1008, 0x1009):
        named(v, struct.unpack_from('<I', r, 0)[0], out)
        al = v.t[struct.unpack_from('<I', r, 8 if k == 0x1008 else 16)[0]][1]; n, = struct.unpack_from('<I', al, 0)
        for x in struct.unpack_from('<%dI' % n, al, 4): named(v, x, out)
def fix(s): return re.sub(r'>(?=>)', '> ', s.replace('> >', '> >'))
# methods of the debug builds' class that retail's table (10 slots, both PDBs 13) does not have
DROP = {c: ('Save', 'GetMemoryStats', 'BuildFromSourceMeshes') for c in ('CLocalDetailPrimitiveBase', 'CLocalDetailPrimitiveMesh')}
DROP['CShaderDataBank'] = ('AddEntryMultipleFiles', 'GetEnumerationType')      # retail's slots 6 and 19 hold CBankFile's own functions (no folding in retail: 72 equal ??_G copies stand side by side)
def own(c, second=False):
    v = V(c); r = v.rec(c); t = v.table(c) or []; out = []
    for nm, acc, p, vo, const, ty, cg in r[1]:
        if nm.startswith('__') or cg or nm in DROP.get(c, ()): continue            # cg: made by the compiler (no declaration in the source)
        k = next((i for i, x in enumerate(t) if x and x[1] == c and x[4] == ty and x[3] == const and (x[0] == nm or x[0] == '~' and nm[0] == '~')), None)
        if nm[0] == '~': txt = 'virtual %s();' % nm
        else:
            a = v.args(ty)
            txt = 'virtual %s %s(%s)%s%s;' % (fix(v.ret(ty)), nm, ', '.join(map(fix, a)), ' const' if const else '', ' = 0' if p in (5, 6) else '')
        out.append([k, acc, txt, nm, vo is not None])
    order = sorted(range(len(out)), key=lambda i: (out[i][0] is None, out[i][0] if out[i][0] is not None else i))
    out = [out[i] for i in order]; i = 0; res = []
    while i < len(out):                                      # overload groups backwards
        g = [x for x in out if x[3] == out[i][3]]
        if out[i] not in res: res += g[::-1]
        i += 1
    return res
def deps(cs):
    d = {}
    for c in cs:
        v = V(c)
        for m in v.rec(c)[1]: named(v, m[5], d) if m[2] in (1, 4, 5, 6) and not m[0].startswith('__') else None
    return d
def forward(d, defined=()):
    """forward declarations; templates are declared by their number of arguments, nested names are returned in the second list"""
    ns = collections.defaultdict(set); nested = []
    def split(a):
        o, n, cur = [], 0, ''
        for ch in a:
            n += ch == '<'; n -= ch == '>'
            if ch == ',' and n == 0: o.append(cur); cur = ''
            else: cur += ch
        return o + [cur]
    def tmpl(nm, k):
        m = re.match(r'((?:\w+::)*)(\w+)<(.*)>$', nm.strip())
        if not m: return
        a = split(m[3]); ns[m[1]].add('template<%s> %s %s;' % (', '.join('class' if not re.match(r'^\d+$', x.strip()) else 'int' for x in a), k, m[2]))
        for x in a:
            x = re.sub(r'^const | const$|[*& ]+$', '', x.strip()).strip(); x = re.sub(r'\bconst$|[*&]+$', '', x).strip()
            if '<' in x: tmpl(x, 'struct' if x.split('<')[0] in ('std::pair', 'std::less') else 'class')
            elif re.match(r'^[A-Za-z_]\w*$', x) and x not in ('unsigned', 'long', 'int', 'float', 'char', 'bool', 'short'): ns[''].add(('enum ' if re.match('E[A-Z]', x) else 'class ') + x + ';')
    for nm, k in sorted(d.items()):
        if '<' in nm: tmpl(nm, k)
        elif '::' in nm: nested.append((nm, k))
        elif nm not in defined: ns[''].add('%s %s;' % (k, nm))
    out = []
    for q in sorted(ns):
        L = sorted(ns[q]); n = [x for x in q.split('::') if x]
        out += [''.join('namespace %s { ' % x for x in n) + ' '.join(L) + ' }' * len(n)] if n else L
    return out, nested
def text(c, name=None, ind='    '):
    o = own(c); acc = None; L = []
    for k, a, t, nm, new in o:
        if a != acc: L.append(a + ':'); acc = a
        L.append(ind + t)
    return L
