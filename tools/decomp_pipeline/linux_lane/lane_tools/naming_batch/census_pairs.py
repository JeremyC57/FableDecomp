#!/usr/bin/env python3
"""census_pairs.py (tools02): object-truth binding pairs of the landed rows of a tree, read from the residual-binder census cache
($S/census/cache/<addr>.<sha1 of the row source>.tsv, written by $S/census/drv.py: first line `#\\t<status>\\t<kind>\\t<note>\\t<self>`, then
`symbol\\ttarget` lines). The general form of the naming agent's pairs.py (it hard-coded one worktree); used by respell_batch.py and
identity_screen.py.

  catalog(root)                     {addr: catalog block fields} of rebuild/build_candidates.ps1
  pairs(root, cache, addrs=None)    ({addr: [(symbol, target)], addr+'#self': self}, [addrs whose current source has no cache entry])
  pairs_of_text(cache, addr, text)  the cached pairs of one source text (any version: the cache keeps every sha1 it compiled), or None
  binders(P)                        {(symbol, target): {binder rows}}
  retail_bytes(root)                {addr: bytes} from rebuild/oracles/auto-re-candidates.tsv (the retail bytes of each catalog row)
  retail_refs(addr, code, target)   (calls, absolutes): rel32 call / jmp / jcc instructions and absolute dwords in a row's retail bytes that
                                    reach `target` (the retail evidence that the row references that address)"""
import hashlib, os, re, struct

def catalog(root):
    ps = open(os.path.join(root, 'rebuild', 'build_candidates.ps1'), encoding='utf-8-sig').read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if 'Address' in kv: ent[kv['Address'].lower()] = kv
    return ent

def _index(cache):
    idx = {}
    for f in os.listdir(cache):
        q = f.split('.')
        if len(q) >= 3: idx.setdefault(q[0], set()).add(q[1])
    return idx

def _read(cache, a, h):
    try: L = open(os.path.join(cache, '%s.%s.tsv' % (a, h))).read().splitlines()
    except FileNotFoundError: return None
    pr = [tuple(l.split('\t')[:2]) for l in L[1:] if l and not l.startswith('#')]
    return pr, (L[0].split('\t')[-1] if L else '')

def pairs(root, cache, addrs=None, ent=None):
    ent = ent or catalog(root); out = {}; miss = []; idx = _index(cache)
    for a, kv in ent.items():
        if addrs is not None and a not in addrs: continue
        p = os.path.join(root, 'rebuild', 'src', 'compiled', kv['Source'])
        try: h = hashlib.sha1(open(p, 'rb').read()).hexdigest()
        except FileNotFoundError: miss.append(a); continue
        r = _read(cache, a, h) if h in idx.get(a, ()) else None
        if r is None: miss.append(a); continue
        out[a], out[a + '#self'] = r
    return out, miss

def pairs_of_text(cache, a, data):
    h = hashlib.sha1(data if isinstance(data, bytes) else data.encode('utf-8')).hexdigest()
    return _read(cache, a, h)

def binders(P):
    b = {}
    for a, v in P.items():
        if '#' in a: continue
        for s, t in v: b.setdefault((s, t), set()).add(a)
    return b

def retail_bytes(root):
    d = {}
    for l in open(os.path.join(root, 'rebuild', 'oracles', 'auto-re-candidates.tsv'), encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 3 and re.fullmatch(r'[0-9a-fA-F]*', q[3] or 'x'):
            try: d[q[0].lower()] = bytes.fromhex(q[3])
            except ValueError: pass
    return d

def retail_refs(addr, code, target):
    base = int(addr, 16); tg = int(target, 16); calls = absn = 0
    for i in range(len(code) - 3):
        v = struct.unpack_from('<I', code, i)[0]
        if v == tg: absn += 1
        if i >= 1 and code[i - 1] in (0xE8, 0xE9) and (base + i + 4 + struct.unpack_from('<i', code, i)[0]) & 0xFFFFFFFF == tg: calls += 1
        elif i >= 2 and code[i - 2] == 0x0F and 0x80 <= code[i - 1] <= 0x8F and (base + i + 4 + struct.unpack_from('<i', code, i)[0]) & 0xFFFFFFFF == tg: calls += 1
    return calls, absn
