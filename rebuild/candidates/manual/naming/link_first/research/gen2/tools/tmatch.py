#!/usr/bin/env python3
"""tmatch.py OUT_DIR : GEN2 step 1, template-member check for every generated-name candidate.

For each candidate (gen1 CANDIDATES.tsv) the retail body is masked (symbol_map/match_bytes.mask: in-image disp/imm32 and E8/E9
rel32 zeroed) at its padding-stripped size (and up to +3 bytes, a stripped real 0x90/0xCC operand), then compared, many-to-many, with
  D  every Ego_r function (egor_obj_functions.tsv extents; names: PDB publics + decorated_public),
  W  every FableWin function (fablewin_obj_functions.tsv),
  R  every retail address whose census tracker status is proven (agree_pdb / agree_std / rtti_identified), its landed self
     (STLport shapes: the donors use Dinkumware, so the landed agree_std rows are the oracle).
The symbol map's bytes_pairs.tsv.gz rows for the address are added (tier / names).
Writes OUT/TMATCH.tsv (one line per candidate: hits by source, member keys) and OUT/HITS.tsv (every hit).
env: S, W (worktree), FABLE_EXE, EGO_R_EXE, FABLEWIN_EXE, CACHE (symbol map pickle dir: pub_EGO_R / pub_FABLEWIN), IDX, CAND, SYMMAP.
"""
import os, sys, csv, gzip, json, pickle, collections, re, struct
S = os.environ['S']; W = os.environ['W']
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map')
import match_bytes as mb
OUT = sys.argv[1]; os.makedirs(OUT, exist_ok=True)
idx = pickle.load(open(os.environ.get('IDX', S + '/gen1/idx_new/idx.pkl'), 'rb'))
xcall = idx['xcall']; ss = idx['ss']
trk = json.load(open(S + '/census/out/trk/real.json'))
cands = list(csv.DictReader(open(os.environ.get('CAND', S + '/gen1/CANDIDATES.tsv')), delimiter='\t'))
R = mb.Img(os.environ['FABLE_EXE'])
size0 = idx['size']

def extent(a):
    """linear body extent: up to the first ret / unconditional jmp that no earlier forward branch jumps past (capped by the
    padding-stripped size; a tail jmp to another function ends the body too)"""
    n0 = size0.get(a)
    if not n0: return None
    far = a; end = None
    for ins in mb.MD.disasm(R.code(a, n0 + 3), a):
        e = ins.address + ins.size
        if e - a > n0 + 3: break
        b0 = ins.bytes[0]
        if ins.mnemonic.startswith('j') or ins.mnemonic.startswith('loop'):
            op = ins.op_str
            try: tg = int(op, 16)
            except ValueError: tg = None
            if tg is not None and a <= tg < a + n0 + 3: far = max(far, tg)
            if ins.mnemonic == 'jmp' and e > far: end = e - a; break
        elif ins.mnemonic in ('ret', 'retf') and e > far: end = e - a; break
    return min(end, n0) if end else n0

CAT = {}
for l in gzip.open(os.environ.get('STARTS_GZ', S + '/symmap_in/starts.tsv.gz'), 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function':
        try: CAT[int(p[0], 16)] = int(p[1])
        except ValueError: pass
class _Size(dict):
    def __missing__(self, a):
        v = CAT.get(a) or extent(a); self[a] = v; return v
size = _Size()
PROVEN = ('agree_pdb', 'agree_std', 'rtti_identified', 'agree_descriptive')

def rmask(a, n):
    m, refs, off = mb.mask(R, a, n)
    return m if off == n else None

def cmasks(a):
    """masked prefixes of the candidate at every instruction boundary up to its stripped size + 3: {length: masked bytes}"""
    n0 = size[a]
    if not n0: return {}
    m, refs, off = mb.mask(R, a, n0 + 3)
    out = {}; pos = 0
    for ins in mb.MD.disasm(R.code(a, n0 + 3), a):
        pos += ins.size
        if pos > n0 + 3: break
        if pos >= 6 or pos == n0: out[pos] = m[:pos]
    return out

C = {}
for r in cands:
    a = int(r['address'], 16); C[a] = cmasks(a)
want = collections.defaultdict(set)          # size -> masked bodies wanted
for a, d in C.items():
    for n, m in d.items(): want[n].add(m)
hits = collections.defaultdict(list)         # cand addr -> [(src, va, name, exact)]
bymask = collections.defaultdict(list)
for a, d in C.items():
    for n, m in d.items(): bymask[(n, m)].append(a)
def exact(a, n): return n == size[a] or (a not in CAT and size[a] == size0[a] and size[a] <= n <= size[a] + 3)

KEYRE0 = re.compile(r'^\?(?:(\?_?[0-9A-Z])|([^@?]+)@)(?:\?\$([^@]+)@|([^@?]+)@)')
def keys0(names):
    out = set()
    for nm in names:
        m = KEYRE0.match(nm or '')
        if m: out.add((m.group(1) or m.group(2), m.group(3) or m.group(4)))
        elif nm: out.add((nm, ''))
    return out
def calls_of(img, va, n):
    out = []
    for ins in mb.MD.disasm(img.code(va, n), va):
        if ins.address + ins.size > va + n: break
        if ins.bytes[0] in (0xE8, 0xE9) and ins.size == 5: out.append(ins.operands[0].imm & 0xffffffff)
    return out
def rnames(x):
    v = trk.get('%08x' % x) or {}
    return [v.get('self_leaf', ''), v.get('pdb_spelling', '')] + list(v.get('names', []))
def callee_ok(rc, oimg, oc, onames, osize):
    """the candidate's callee rc and the oracle's callee oc at the same call position are the same function, or the same member
    (name keys), or byte-identical masked bodies (two instances of one template member)"""
    if oimg is R and rc == oc: return True
    if oimg is not R:
        b = oimg.code(oc, 5)
        if b[:1] == b'\xE9': oc = (oc + 5 + struct.unpack('<i', b[1:5])[0]) & 0xffffffff
    if keys0(rnames(rc)) & keys0(onames(oc)): return True
    rn, on = size[rc], osize(oc)
    if rn and on and rn == on:
        try:
            if mb.mask(R, rc, rn)[0] == mb.mask(oimg, oc, on)[0]: return True
        except struct.error: pass
    return False
CCALLS = {}
def cand_calls(a):
    if a not in CCALLS: CCALLS[a] = calls_of(R, a, size[a])
    return CCALLS[a]
def consistent(a, oimg, ova, n, onames, osize):
    oc = calls_of(oimg, ova, n); cc = cand_calls(a)
    if len(oc) != len(cc): return False
    return all(callee_ok(x, oimg, y, onames, osize) for x, y in zip(cc, oc))
NCONF = collections.Counter()

def donor(tag, exe, env, objtsv, pkl):
    I = mb.Img(exe)
    pub = pickle.load(open(os.path.join(os.environ['CACHE'], pkl), 'rb'))[0]
    names = collections.defaultdict(set); fun = {}
    for va, l in pub.items():
        for nm, _ in l: names[va].add(nm)
    for l in open(W + '/ghidra_out/' + objtsv, encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        p = l.rstrip('\n').split('\t')
        try: va, sz = int(p[2], 16), int(p[3])
        except Exception: continue
        if sz > 0 and I.tlo <= va < I.thi: fun[va] = max(fun.get(va, 0), sz)
        if len(p) > 6 and p[6]: names[va].add(p[6])
        elif len(p) > 5 and p[5] and not names.get(va): names[va].add('proc:' + p[5])
    nh = 0
    for va, sz in fun.items():
        if sz not in want: continue
        try: m, refs, off = mb.mask(I, va, sz)
        except struct.error: continue
        if off != sz or m not in want[sz]: continue
        nm = ' '.join(sorted(names.get(va, ()))) or '?'
        for a in bymask[(sz, m)]:
            ex = exact(a, sz)
            if ex and not consistent(a, I, va, sz, lambda x: names.get(x, ()), lambda x: fun.get(x, 0)): ex = 'conflict'; NCONF[tag] += 1
            hits[a].append((tag, '%08x' % va, nm, ex)); nh += 1
    print(tag, 'functions', len(fun), 'hits', nh, flush=True)

donor('D', os.environ['EGO_R_EXE'], 'EGO_R', 'egor_obj_functions.tsv', 'pub_EGO_R.pkl')
donor('W', os.environ['FABLEWIN_EXE'], 'FABLEWIN', 'fablewin_obj_functions.tsv', 'pub_FABLEWIN.pkl')
# retail proven rows (their own extent; prefix hits on the candidate side kept only with TM_PREFIX)
def exact_r(a, n): return n == size[a] or (a not in CAT and size[a] == size0[a] and size[a] <= n <= size[a] + 3)
nh = 0
for t_, v in trk.items():
    if v.get('status') not in PROVEN: continue
    try: a = int(t_, 16)
    except Exception: continue
    n0 = size[a]
    if not n0 or a in C: continue
    m, refs, off = mb.mask(R, a, n0 + 3)
    pos = 0; seen = set()
    for ins in mb.MD.disasm(R.code(a, n0 + 3), a):
        pos += ins.size
        if pos > n0 + 3: break
        if not exact_r(a, pos) or pos not in want or m[:pos] not in want[pos]: continue
        for c in bymask[(pos, m[:pos])]:
            if c in seen: continue
            if not exact(c, pos) and not os.environ.get('TM_PREFIX'): continue
            ex = exact(c, pos)
            if ex and not consistent(c, R, a, pos, rnames, lambda x: size[x]): ex = 'conflict'; NCONF['R'] += 1
            seen.add(c); hits[c].append(('R:' + v['status'], t_, v.get('self_leaf') or ' '.join(v.get('names', [])), ex)); nh += 1
print('R hits', nh, flush=True)
# symbol map bytes pairs
bp = collections.defaultdict(list)
for r in csv.DictReader(gzip.open(os.environ.get('SYMMAP', S + '/codex_review/symbol_map/out_d1bddab846') + '/bytes_pairs.tsv.gz', 'rt'), delimiter='\t'):
    bp[r['retail']].append(r['tier'] + ':' + r['names'])

KEYRE = re.compile(r'^\?(?:(\?_?[0-9A-Z])|([^@?]+)@)(?:\?\$([^@]+)@|([^@?]+)@)')
def memkey(nm):
    """(member, scope, is_template) of a decorated name; None when it is not a member."""
    m = KEYRE.match(nm)
    if not m: return None
    return (m.group(1) or m.group(2), m.group(3) or m.group(4), bool(m.group(3)))

with open(OUT + '/HITS.tsv', 'w') as f:
    f.write('address\tsrc\tva\tmatch\tnames\n')
    for a in sorted(hits):
        for s_, va, nm, ex in hits[a]: f.write('%08x\t%s\t%s\t%s\t%s\n' % (a, s_, va, ex if ex == 'conflict' else ('exact' if ex else 'prefix'), nm))
with open(OUT + '/TMATCH.tsv', 'w') as f:
    f.write('address\tself\tsize\tstatus_now\tnD\tnW\tnR\tkeys\ttemplate_keys\tbytes_pairs\n')
    for r in cands:
        a = int(r['address'], 16); h = hits.get(a, [])
        keys = collections.Counter(); tk = collections.Counter()
        for s_, va, nm, ex in h:
            ks = set()
            for x in nm.split(' '):
                k = memkey(x)
                if k: ks.add(k)
            for k in ks:
                keys['%s::%s%s' % (k[1], k[0], '<T>' if k[2] else '')] += 1
                if k[2]: tk['%s::%s' % (k[1], k[0])] += 1
        f.write('\t'.join([r['address'], r['self'], str(size[a]), trk.get(r['address'], {}).get('status', ''),
                           str(sum(1 for x in h if x[0] == 'D')) + '/' + str(sum(1 for x in h if x[0] == 'D' and x[3] is True)), str(sum(1 for x in h if x[0] == 'W')), str(sum(1 for x in h if x[0].startswith('R'))) + '/' + str(sum(1 for x in h if x[0].startswith('R') and x[3] is True)),
                           ' | '.join('%s x%d' % kv for kv in keys.most_common(8)), ' | '.join('%s x%d' % kv for kv in tk.most_common(8)),
                           ' ; '.join(bp.get(r['address'], []))[:300]]) + '\n')
with open(OUT + '/SIZES.tsv', 'w') as f:
    f.write('address\tcatalog_size\textent\tstripped\n')
    for r in cands:
        a = int(r['address'], 16); f.write('%s\t%s\t%s\t%s\n' % (r['address'], CAT.get(a, ''), extent(a), size0.get(a, '')))
print('callee conflicts (hits dropped)', dict(NCONF))
print('done')
