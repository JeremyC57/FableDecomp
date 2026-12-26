#!/usr/bin/env python3
"""harmless_copy.py : may this gained pick-any copy stay, because it was shown to do the same as the landed function? (owner, 2026-12-23, "harmless copies may stay";
EXTRA_RULES, section of that date). ONE rule for the builder (respell_batch.py --harmless) and gate step 5 (land_check.sh): both call check().

  harmless_copy.py hash SYMBOL OBJ                                                 the hash for the proof line
  harmless_copy.py named KIT ROW HOME SYMBOL                                       exit 0 when DIFFCOPY_REF.tsv of the kit names the copy (nothing is proven by that)
  harmless_copy.py check KIT ROW HOME SYMBOL OBJ PK_TSV HOME_OBJ                   exit 0 and one line when every condition holds, else exit 1 and the reason
Run in the tree that has the kit applied (FABLE_ROOT). OBJ: the row's new object. PK_TSV: pk_all.py --tsv of that object. HOME_OBJ: the home row compiled from the same tree.

What a "gained" copy is stays as it was: a pick-any copy that differs from retail's function and that HEAD's object does not have, or has with other bytes. This file
only answers for a copy that is gained already. Every condition is measured on the objects; the kit's files alone never let a copy pass:
 a) DIFFCOPY_REF.tsv has exactly one line home, row, symbol, reason, and DIFFCOPY_OK.txt exactly one proof line for the same three:
      - home 0x<HOME> <symbol> ...; copy in 0x<ROW> ... Same behaviour: <n> runs, blocks run in home and copy <a>/<a> <b>/<b>, mistakes found <x> / <y>. Copy sha1 <40 hex>.
        Not found, and why it changes nothing: +<offset> <instruction>: <reason>; +<offset> <instruction>: <reason>.            (all in one line)
    Every block ran in both; each mistake that was not found has its own offset inside the copy and its own reason.
 b) the row's own function has retail's bytes and call targets in this object, and vtgate2 reads GATE2 OK when the object stores a class table.
    One exception (owner, 2026-12-26, "Allow both if retail supports them"): the only thing wrong in all tables of the object is one slot that holds this very copy, and HEAD's
    rebuild/oracles/slot_copy.tsv lists it: table, slot, home, symbol, the source file (its row) and the hash of the copy. Only the coordinator writes that file; it is read
    from HEAD, never from the kit. Everything else (a), c), d), e)) holds as for any other copy, and step 6 still wants the VT_ACCEPT record of the row.
 c) the copy is pick-any, and the home stands on an earlier line of rebuild/oracles/link_order.txt than the row. A row whose source only includes another row's source
    (Option S thin row, funclet row) has no object of its own in the link; the line of the row whose source it includes counts (order_link.py, owner()).
 d) the hash is that of the copy in OBJ: its bytes, the names its address fields hold, and everything it reaches inside the object (helpers, texts, unwind data).
 e) refused as before: a strong definition on either side; a copy pk_all does not read as NEQ at this home and no other address; a home that is no catalog row or whose
    object does not define the name with retail's bytes; a README without a line "Cures tried for 0x<ROW> 0x<HOME>: ...".
    A copy that nothing in its object refers to needs the same proof (2026-12-23, editor ED1; the owner allows unused copies). PK_DEBT.tsv stays the shorter way where a
    landed row already emits the identical copy.
What it cannot check: whether the numbers of the proof are true (the emulator is not part of the gate; the reviewer runs emu_valid.py again), and whether the kit could
have declared the function instead (it reads only that the README names what was tried)."""
import glob, hashlib, os, re, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(os.path.dirname(HERE))
ANON = re.compile(r'\?A0x[0-9a-f]{8}')

class Obj:
    """what the checks need of a COFF object"""
    def __init__(s, path):
        d = s.d = open(path, 'rb').read(); _, ns, _, sp, n, op, _ = struct.unpack_from('<HHIIIHH', d, 0); st = sp + 18 * n
        def nm(o): r = d[o:o + 8]; return (d[st + struct.unpack_from('<I', r, 4)[0]:].split(b'\0', 1)[0] if r[:4] == b'\0\0\0\0' else r.rstrip(b'\0')).decode('latin1')
        s.sec = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + op + 40 * k) for k in range(ns)]; s.sym = {}; s.sel = {}; s.asc = {}; i = 0
        while i < n:
            o = sp + 18 * i; v, sc, ty, cl, na = struct.unpack_from('<IhHBB', d, o + 8); name = nm(o); s.sym[i] = (name, v, sc, ty, cl)
            if cl == 3 and na and v == 0 and sc > 0 and name.startswith('.') and sc not in s.sel:
                num, sel = struct.unpack_from('<HB', d, o + 18 + 12); s.sel[sc] = sel
                if sel == 5: s.asc[sc] = num
            i += 1 + na
    def name(s, k): return s.sec[k - 1][0].rstrip(b'\0').decode('latin1')
    def raw(s, k): h = s.sec[k - 1]; return s.d[h[4]:h[4] + h[3]] if h[4] else b''
    def rel(s, k):
        h = s.sec[k - 1]
        if h[7] == 0xffff: raise ValueError('a section with more than 65534 relocations')
        return [struct.unpack_from('<IIH', s.d, h[5] + 10 * j) for j in range(h[7])]
    def find(s, sym):
        """(section, None) of the one external COMDAT function sym that is pick-any, or (None, why not)"""
        e = [x for x in s.sym.values() if x[0] == sym and x[2] > 0]
        if len(e) != 1: return None, '%d definitions of the symbol' % len(e)
        _, v, sc, _, cl = e[0]
        if cl != 2: return None, 'the definition is not external'
        if not s.sec[sc - 1][9] & 0x1000 or s.sel.get(sc) != 2: return None, 'the definition is not pick-any (strong or another selection)'
        if v or not s.sec[sc - 1][9] & 0x20: return None, 'the symbol does not stand at the start of its own code section'
        return sc, None

def copy_hash(o, k):
    """sha1 over the copy's section and every section of the object it reaches, in the order they are reached: bytes, flags, selection, and for each address field its
    place, type and target. A target inside the object counts by its number in that order and its offset, an external one also by its name; names private to the file
    ($SG1234, $L123, _$E1) are numbered by the compiler and say nothing. The hash of an anonymous namespace follows the compile path and is taken out."""
    seq = [k]; num = {k: 0}; h = hashlib.sha1(); i = 0
    def add(x):
        if x not in num: num[x] = len(seq); seq.append(x)
    while i < len(seq):
        c = seq[i]; i += 1; s = o.sec[c - 1]; h.update(repr((s[3], s[9], o.sel.get(c))).encode() + o.raw(c))
        for va, si, ty in o.rel(c):
            name, v, sc, _, cl = o.sym[si]; priv = cl in (3, 6)
            if sc > 0: add(sc)
            h.update(repr((va, ty, '' if priv and sc > 0 else ANON.sub('?A0x', name), num[sc] if sc > 0 else sc, v)).encode())
        for a in sorted(a for a, b in o.asc.items() if b == c and not o.name(a).startswith('.debug')): add(a)
    return h.hexdigest()

def low(a): return a.lower().replace('0x', '')
def refs(kit):
    p = os.path.join(kit, 'DIFFCOPY_REF.tsv')
    L = open(p, encoding='utf-8').read().splitlines() if os.path.isfile(p) else []
    return [(l.split('\t') + [''] * 3)[:4] for l in L[1:] if l.strip()] if L and L[0].split('\t')[:4] == ['home', 'row', 'symbol', 'reason'] else []
def named(kit, row, home, sym): return [q for q in refs(kit) if (low(q[0]), low(q[1]), q[2]) == (low(home), low(row), sym)]

HEAD = re.compile(r'^- home 0x([0-9A-Fa-f]{8}) (\S+) .*?; copy in 0x([0-9A-Fa-f]{8})\b(.*)$')
NUMS = re.compile(r'\bSame behaviour: (\d+) runs, blocks run in home and copy (\d+)/(\d+) (\d+)/(\d+), mistakes found (\d+) / (\d+)\. Copy sha1 ([0-9a-f]{40})\.(?: Not found, and why it changes nothing: (.*)\.)?\s*$')
def proof(kit, row, home, sym, size):
    """(hash, '') or (None, why): the one proof line of the copy"""
    p = os.path.join(kit, 'DIFFCOPY_OK.txt')
    if not os.path.isfile(p): return None, 'no DIFFCOPY_OK.txt'
    L = [m for m in map(HEAD.match, open(p, encoding='utf-8').read().splitlines()) if m and (m[1].lower(), m[3].lower(), m[2]) == (home, row, sym)]
    if len(L) != 1: return None, 'DIFFCOPY_OK.txt has %d lines for this home, row and symbol, not 1' % len(L)
    m = NUMS.search(L[0][4])
    if not m: return None, 'the proof line does not give runs, blocks, mistakes and the hash of the copy in the fixed form (or does not say "Same behaviour")'
    runs, a, an, b, bn, x, y = map(int, m.groups()[:7])
    if not runs or not an or not bn: return None, 'the proof has no runs or no blocks'
    if a != an or b != bn: return None, 'not every block ran: home %d/%d, copy %d/%d' % (a, an, b, bn)
    if not y or x > y: return None, 'the control tried no mistake, or found more than it tried: %d / %d' % (x, y)
    items = [t for t in re.split(r'; (?=\+)', m[9])] if m[9] else []; R = [re.fullmatch(r'\+([0-9a-f]+) ([^:]+): (\S.{7,})', t) for t in items]; at = {r[1] for r in R if r}
    if len(items) != y - x or len(at) != y - x: return None, '%d mistakes were not found, but %d places have a reason' % (y - x, len(at))
    if any(int(r, 16) >= size for r in at): return None, 'a place without effect lies outside the copy'
    return m[8], ''

def order_link():
    sys.path.insert(0, os.path.join(LT, 'coordinator')); import order_link; return order_link
class Order:
    """rebuild/oracles/link_order.txt, one row address per line: the order of the objects in the link (EXTRA_RULES 2026-12-23; the catalog's order means nothing).
    order_link.py resolves thin rows, says whether a pair stands wrong and whether an order exists"""
    def __init__(s, root):
        s.root = root; p = os.path.join(root, 'rebuild/oracles/link_order.txt'); s.pos = {}
        if os.path.isfile(p):
            for i, l in enumerate(open(p, encoding='utf-8').read().split('\n'), 1):
                if l.strip(): s.pos.setdefault(low(l.split()[0]), i)
        ps = open(os.path.join(root, 'rebuild/build_candidates.ps1'), encoding='utf-8-sig').read(); s.src = {}
        for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
            kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
            if 'Address' in kv: s.src[kv['Address'].lower()] = kv.get('Source', '-')
    def read(s, a):
        """the source of row a for order_link.owner(); '' when it has code besides the one #include: such a row is no thin row, it has an object of its own"""
        try: t = open(os.path.join(s.root, 'rebuild/src/compiled', s.src[a]), encoding='utf-8', errors='replace').read()
        except (KeyError, OSError): return ''
        code = [l for l in re.sub(r'/\*.*?\*/', '', t, flags=re.S).splitlines() if l.strip() and not l.strip().startswith('//')]; return code[0] if len(code) == 1 else ''
    def why(s, home, row, sym):
        """'' when the linker meets the home's object first"""
        if not s.pos: return 'no rebuild/oracles/link_order.txt (missing or empty)'
        if home not in s.src: return 'the home 0x%s is no catalog row' % home.upper()
        OL = order_link(); hu, ru = (OL.owner(a, s.pos, s.read) for a in (home, row))
        for a, u in ((home, hu), (row, ru)):
            if not u: return '0x%s has no line in link_order.txt and is no thin row of a row that has one' % a.upper()
        t = lambda a, u: '0x%s' % a.upper() + ('' if a == u else ' (thin row of 0x%s)' % u.upper()); h, r = s.pos[hu], s.pos[ru]
        if hu == ru: return 'home %s and row %s are one object in the link' % (t(home, hu), t(row, ru))
        if not OL.wrong(sorted((hu, ru), key=s.pos.get), [(hu, ru)]): return ''
        m = 'home %s stands on line %d of link_order.txt, behind the copy in %s on line %d: the linker would keep the copy. ' % (t(home, hu), h, t(row, ru), r)
        out, msg = s.solve(hu, ru)
        if out is None: return m + 'No order can be made (coordinator/order_link.py): %s. The copy has to be cured' % '; '.join(msg)
        return m + ('An order exists: add this line to rebuild/oracles/link_order_first.tsv (nobody edits link_order.txt; the coordinator orders the file again with order_link.py): '
                    '%s\t%s\t%s\tsame\tTrue' % (hu, ru, sym))
    def solve(s, home, row):
        """order_link.solve() with the new pair: (new order, []) or (None, messages)"""
        OL = order_link(); rd = lambda f: [l.rstrip('\n').split('\t') for l in open(os.path.join(s.root, 'rebuild/oracles/link_order' + f), encoding='utf-8') if l.strip()]
        rings = {(q[0], q[1]) for q in rd('_rings.tsv')[1:]}
        if (home, row) in rings: return None, ['the pair is in link_order_rings.tsv']
        return OL.solve([low(q[0]) for q in rd('.txt')], [(q[0], q[1]) for q in rd('_first.tsv')[1:]], [q[0] for q in rd('_startup.txt')], rings, [(home, row)])

_PK = None
def pkmod(root):
    """pk_all.py as a module: its reading of Fable.exe, of the object and of the catalog length. It keeps one tree per process."""
    global _PK
    if _PK is None:
        os.environ['FABLE_ROOT'] = root; sys.path.insert(0, os.path.join(LT, 'pk_all')); import pk_all; _PK = pk_all
    if os.path.realpath(_PK.ROOT) != os.path.realpath(root): raise RuntimeError('pk_all reads %s, not %s' % (_PK.ROOT, root))
    return _PK
def leaf_ok(root, obj, row, pktext, sym=None):
    """the row's own function has retail's bytes and call targets in obj. pk_all's leaf line names the function; `source_a=yes` alone says only that its length fits, so
    the bytes are compared here (address fields left out) and the line may not report a wrong target."""
    m = re.search(r'^# leaf (\S+)  source_a=(yes|no)  (.*)$', pktext, re.M)
    if not m or m[2] != 'yes' or 'RELOC hard' in m[3] or sym not in (None, m[1]): return False
    K = pkmod(root); n = K.tables()[2].get(row)
    if not n: return False
    if 'EH funclet slice' in m[3]:               # an EH funclet row is a slice of its parent's object
        off = K.funclet_offset(int(row, 16)); r = K.rd(int(row, 16), n)
        try: b = K.V.funclet_extractor(off, n, r, m[1])(obj, '')[0]; at = [q[0] for q in K.V.funclet_pairs(obj, row, r, off, None, m[1])]
        except Exception: return False
        return len(b) == n and K.V.mask(r, at) == K.V.mask(b, at)
    syms, secs, raw, rel = K.coff(obj); f = K.functions(syms, secs).get(m[1])
    if not f: return False
    sec, a, b, _ = f; body = raw(sec)[a:b]; r = K.rd(int(row, 16), n); at = [o - a for o, _, _ in rel(sec) if a <= o < b]
    return len(body) >= n and not body[n:].strip(b'\x90\xcc') and r is not None and K.V.mask(r, at) == K.V.mask(body[:n], at)
def pk_all(root, obj, row, leaf):
    return subprocess.run(['python3', '-I', '-B', os.path.join(LT, 'pk_all', 'pk_all.py'), obj, row, '--leaf=' + leaf, '--tsv'], capture_output=True, text=True, env=dict(os.environ, FABLE_ROOT=root), cwd=root).stdout
def tables(root, obj):
    r = subprocess.run(['python3', os.path.join(LT, 'coordinator', 'vtgate2.py'), obj], capture_output=True, text=True, env=dict(os.environ, FABLE_ROOT=root), cwd=root)
    return r.stdout.strip() or 'no output'
def slot_list(root):
    """the lines of HEAD's rebuild/oracles/slot_copy.tsv"""
    r = subprocess.run(['git', 'show', 'HEAD:rebuild/oracles/slot_copy.tsv'], capture_output=True, text=True, cwd=root); L = [l.split('\t') for l in r.stdout.splitlines() if l.strip()]
    return L[1:] if not r.returncode and L and L[0][:6] == ['table', 'slot', 'home', 'symbol', 'unit', 'copy_sha1'] else []
def slot_why(root, out, home, sym, unit, sha):
    """'' when the one wrong line in vtgate2's output is a listed slot that holds this copy, else the reason"""
    L = out.splitlines(); state = tab = None; wrong = []; bad = []
    if L[-1] != 'GATE2 BAD': return 'no verdict'
    for l in L[:-1]:
        if not l.startswith('  '):
            m = re.fullmatch(r'\S+\.obj (\?\?_7\S+) retail ([0-9a-f]{8}) slots \d+ (OK|BAD) notes \d+', l)
            if not m: return 'a table that was not read: ' + l[:80]
            tab, state = m[2], m[3]
            if state == 'BAD': bad.append(tab)
        elif state == 'BAD' and not re.match(r'  \d+ OK |  END ', l): wrong.append((tab, l))
    if len(bad) != 1: return '%d wrong tables, not 1' % len(bad)
    if len(wrong) != 1: return '%d wrong lines, not 1' % len(wrong)
    m = re.match(r"  (\d+) BAD ([0-9a-f]{8}) (\?\?_[EG]\S+) NOTE \?\?_G bytes NEQ vs the retail slot \(", wrong[0][1])
    if not m or m[2] != home or m[3].replace('??_E', '??_G', 1) != sym: return 'the wrong line is not a slot with this copy: ' + wrong[0][1].strip()[:80]
    if [wrong[0][0], m[1], home, sym, unit, sha] not in [q[:6] for q in slot_list(root)]: return 'slot %s of %s with this copy is not in rebuild/oracles/slot_copy.tsv at HEAD' % (m[1], wrong[0][0])
    return ''

def check(kit, row, home, sym, obj, pktext, home_obj, root, order=None):
    """'' when every condition a) to e) holds, else the first one that does not"""
    row, home = low(row), low(home); R = named(kit, row, home, sym)
    if len(R) != 1: return 'a) DIFFCOPY_REF.tsv has %d lines for this home, row and symbol, not 1' % len(R)
    if not R[0][3].strip(): return 'a) DIFFCOPY_REF.tsv gives no reason'
    if not obj or not os.path.isfile(obj): return 'no object of the row'
    o = Obj(obj); k, why = o.find(sym)
    if k is None: return 'c) the copy: ' + why
    want, why = proof(kit, row, home, sym, o.sec[k - 1][3])
    if want is None: return 'a) ' + why
    P = [q for q in (l.split('\t') for l in pktext.splitlines()) if len(q) > 8 and q[-1] == sym]
    if len(P) != 1 or P[0][0] != 'NEQ' or low(P[0][2]) != home: return 'e) pk_all does not read the copy as NEQ at this home alone: ' + ('; '.join(' '.join(q[:3]) for q in P) or 'no line')
    if P[0][4] != 'pickany': return 'c) pk_all reads the copy as %s, not pick-any' % P[0][4]
    if not leaf_ok(root, obj, row, pktext): return "b) the row's own function does not match in this object"
    if any(x[0].startswith('??_7') and x[2] > 0 for x in o.sym.values()):
        out = tables(root, obj); v = out.splitlines()[-1]
        if v != 'GATE2 OK':
            order = order or Order(root); why = slot_why(root, out, home, sym, order_link().owner(row, order.pos, order.read), want)
            if why: return 'b) class tables: %s: %s' % (v[:60], why)
    why = (order or Order(root)).why(home, row, sym)
    if why: return 'c) ' + why
    got = copy_hash(o, k)
    if got != want: return 'd) the copy is not the reviewed one: sha1 %s, the proof has %s' % (got, want)
    if not home_obj or not os.path.isfile(home_obj): return 'e) no object of the home row'
    hk, why = Obj(home_obj).find(sym)
    if hk is None: return 'e) the home: ' + why
    if not leaf_ok(root, home_obj, home, pk_all(root, home_obj, home, sym), sym): return "e) the home row's object does not define the name with retail's bytes"
    t = '\n'.join(open(p, encoding='utf-8', errors='replace').read() for p in sorted(glob.glob(os.path.join(kit, 'README*'))))
    if not re.search(r'^.{0,4}Cures tried for 0x%s 0x%s: \S.{10,}' % (row, home), t, re.M | re.I): return 'e) the README has no line "Cures tried for 0x%s 0x%s: ..."' % (row.upper(), home.upper())
    return ''

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['hash'] and len(a) == 3:
        o = Obj(a[2]); k, why = o.find(a[1]); print(copy_hash(o, k) if k else why); sys.exit(k is None)
    if a[:1] == ['named'] and len(a) == 5: sys.exit(not named(a[1], a[2], a[3], a[4]))
    if a[:1] == ['check'] and len(a) == 8:
        why = check(a[1], a[2], a[3], a[4], a[5], open(a[6], encoding='utf-8', errors='replace').read(), a[7], os.environ.get('FABLE_ROOT') or os.getcwd())
        print('%s REFUSED as a harmless copy: %s @ %s: %s' % (low(a[2]), a[4], low(a[3]), why) if why else '%s harmless copy (EXTRA_RULES 2026-12-23): %s @ %s' % (low(a[2]), a[4], low(a[3]))); sys.exit(bool(why))
    sys.exit(__doc__)
