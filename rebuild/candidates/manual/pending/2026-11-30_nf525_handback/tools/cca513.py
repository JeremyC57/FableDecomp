#!/usr/bin/env python3
"""cca513.py <rec.json> <outdir>: NF515 item 1, the static half of the CCreatureAction destructor-family census (no compile, no bytes
written). Per class: vftable (rtti-vtables-full.tsv), every retail function that stores that vftable with `mov [mem], imm32`
(capstone over the functions whose bytes contain the address), reloc_bindings lines whose target is the vftable or a store function,
rows whose text cites the vftable hex, catalog Module rows and text namers. Writes <outdir>/static.json and <outdir>/census_set.txt
(the union of landed rows to compile). Mnemonics and offsets only; no bytes printed."""
import sys, os, re, json, csv, struct, glob, collections
import capstone
ROOT = '/home/user/FableDecomp'
EXE = os.environ['FABLE_EXE']; data = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', data, 0x3C)[0]; nsec = struct.unpack_from('<H', data, pe + 6)[0]
optsz = struct.unpack_from('<H', data, pe + 20)[0]; opt = pe + 24; base = struct.unpack_from('<I', data, opt + 28)[0]
secs = []
for i in range(nsec):
    nm = data[opt + optsz + i * 40: opt + optsz + i * 40 + 8].rstrip(b'\0').decode()
    vsz, va, rsz, raw = struct.unpack_from('<IIII', data, opt + optsz + i * 40 + 8); secs.append((nm, vsz, va, rsz, raw))
text = [s for s in secs if s[0] == '.text'][0]
def off(rva):
    for nm, vsz, va, rsz, raw in secs:
        if va <= rva < va + max(vsz, rsz): return raw + rva - va
CLASSES = ['GiveItemToThing', 'HeroLoadRangedWeapon', 'ShowItemToThing', 'PlayIntoLoopOutOfAnimation', 'LearnExpression', 'Drink',
           'DowseFire', 'SitDown', 'GetInBed']
BINDER = {'GiveItemToThing': '0062da90', 'HeroLoadRangedWeapon': '0078af00', 'ShowItemToThing': '007ed830',
          'PlayIntoLoopOutOfAnimation': '0084aae0', 'LearnExpression': '0084b270', 'Drink': '0084b2b0', 'DowseFire': '0084b3e0',
          'SitDown': '008abaa0', 'GetInBed': '0092e3e0'}
rec = json.load(open(sys.argv[1])); out = sys.argv[2]; os.makedirs(out, exist_ok=True)
vt = collections.defaultdict(list)    # class -> [(va, slot, func)]
for r in csv.DictReader(open(ROOT + '/rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    vt[r['class']].append((r['vtable_va'], int(r['slot']), r['func_va'], r['col_offset']))
starts = sorted({int(r['address'], 16) for r in csv.DictReader(open(ROOT + '/rebuild/manifest/functions.tsv', encoding='utf-8-sig'), delimiter='\t') if r.get('address')})
import bisect
def fstart(a):
    i = bisect.bisect_right(starts, a) - 1; return starts[i] if i >= 0 else None
nxt = {starts[i]: starts[i + 1] for i in range(len(starts) - 1)}
cat = {}; src_of = {}
txt = open(ROOT + '/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'\s*\n\s*Module = '([^']*)'\s*\n\s*Source = '([^']*)'", txt):
    cat[m.group(1)] = m.group(2); src_of[m.group(1)] = m.group(3)
bind = collections.defaultdict(list)
for r in csv.DictReader(open(ROOT + '/rebuild/oracles/reloc_bindings.tsv'), delimiter='\t'):
    bind[r['target']].append((r['symbol'], r['address']))
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
tbytes = data[text[4]: text[4] + text[3]]
def stores(vava):
    pat = struct.pack('<I', vava); fns = set(); p = 0
    while True:
        p = tbytes.find(pat, p)
        if p < 0: break
        fns.add(fstart(base + text[2] + p)); p += 1
    res = {}
    for f in sorted(x for x in fns if x):
        o = off(f - base); hits = []
        for ins in md.disasm(data[o:o + nxt[f] - f], f):
            if ins.mnemonic == 'mov' and len(ins.operands) == 2 and ins.operands[0].type == capstone.x86.X86_OP_MEM \
               and ins.operands[1].type == capstone.x86.X86_OP_IMM and (ins.operands[1].imm & 0xFFFFFFFF) == vava:
                hits.append(f'+0x{ins.address - f:x}:[{ins.reg_name(ins.operands[0].mem.base)}+0x{ins.operands[0].mem.disp:x}]')
        if hits: res[f'{f:08x}'] = hits
    return res
def r(a):
    x = rec.get(a, {}); return {k: x.get(k, '') for k in ('status', 'self_leaf', 'pdb_spelling', 'catalog', 'spellings', 'landed')}
srcfiles = {}
for a, s in src_of.items(): srcfiles[a] = s
alltext = {}
def rowtext(a):
    if a not in alltext:
        p = ROOT + '/rebuild/src/compiled/' + src_of[a]
        alltext[a] = open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''
    return alltext[a]
# text namers / hex citers by grep over the whole row tree once
rowtexts = {a: rowtext(a) for a in src_of}
res = {}; census = set()
for c in CLASSES:
    X = 'CCreatureAction_' + c; tabs = sorted({v for v, s, f, co in vt[X]})
    d = {'class': X, 'binder': BINDER[c], 'binder_rec': r(BINDER[c]), 'vftables': {}}
    for v in tabs:
        slots = sorted((s, f) for vv, s, f, co in vt[X] if vv == v)
        st = stores(int(v, 16))
        d['vftables'][v] = {'n_slots': len(slots), 'slot0': slots[0][1] if slots else '',
                            'slots': [(s, f, r(f)['status'], r(f)['self_leaf'], r(f)['pdb_spelling'], cat.get(f, '')) for s, f in slots],
                            'stores': {f: {'at': h, 'rec': r(f), 'module': cat.get(f, '-'), 'is_slot0': f == slots[0][1]} for f, h in st.items()},
                            'bindings': bind.get(v, [])}
        hexre = re.compile(r'0x0*' + v.lstrip('0'), re.I)
        d['vftables'][v]['hex_citers'] = sorted(a for a, t in rowtexts.items() if hexre.search(t))
        for f in st:
            if f in cat: census.add(f)
            for sym, w in bind.get(f, []): census.add(w)
        for sym, w in bind.get(v, []): census.add(w)
        census.update(d['vftables'][v]['hex_citers'])
    d['module_rows'] = sorted(a for a, m in cat.items() if m == X)
    wre = re.compile(r'\b' + X + r'\b')
    d['text_namers'] = sorted(a for a, t in rowtexts.items() if wre.search(t))
    census.update(d['module_rows']); census.update(d['text_namers']); census.add(BINDER[c])
    res[c] = d
# SitDown extras: 0x008AC330 (slot 0) and 0x008ABAA0's callers
res['_extra'] = {'008ac330': r('008ac330'), '008abaa0_bindings': bind.get('008abaa0', []), '00693ef0_bindings': bind.get('00693ef0', [])}
census.add('008ac330')
json.dump(res, open(out + '/static.json', 'w'), indent=1)
open(out + '/census_set.txt', 'w').write('\n'.join(sorted(a for a in census if a in cat)) + '\n')
print('census rows', len([a for a in census if a in cat]), 'not landed', sorted(a for a in census if a not in cat))
for c in CLASSES:
    d = res[c]
    for v, t in d['vftables'].items():
        print(c, v, 'slots', t['n_slots'], 'stores', {f: (s['module'], s['rec']['status'], s['is_slot0']) for f, s in t['stores'].items()},
              'bind', len(t['bindings']), 'hex', len(t['hex_citers']))
    print('   module', len(d['module_rows']), 'namers', len(d['text_namers']))
