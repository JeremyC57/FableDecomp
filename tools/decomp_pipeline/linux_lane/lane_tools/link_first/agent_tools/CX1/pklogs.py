#!/usr/bin/env python3
"""pklogs.py KIT (CX1d): the vftable evidence logs of a PKCTRList kit, as mkpk.py wrote them (lost in the hand-back): logs/vtnortti_<a>.txt,
logs/vt_<a>.expected (vtgate2) for each ??_G row and new ctor object (tryc/<a>/<a>.obj, from kitwork/pk2/tryc_all.sh), and the hand slot check
logs/vt_<vftable>_hand.txt. The evidence tree w/vtroot2 = proot_c with reloc_bindings / self_symbols plus the kit's vftable bindings and selves.
Prints a VT summary per object so VT_ACCEPT.tsv can be checked against it."""
import sys, os, struct, subprocess, re, shutil
S = os.environ['S']; P = S + '/p9_cx1'; PC = P + '/proot_c'; LT = PC + '/tools/decomp_pipeline/linux_lane/lane_tools'
src = open(P + '/kitwork/pk2/gen.py').read(); INST = eval(src[src.index('INST = [') + 7: src.index(']\nFWD') + 1])
INST = [('CListItem', 'U', 0x012B1BC0, 0x00C098B0, 0x00C09E00, 0x00C09BC0, 0x00C09DE0, 0x00C09C40)] + INST
kit = sys.argv[1]; KD = P + '/kits/' + kit; os.makedirs(KD + '/logs', exist_ok=True)
EXE = os.environ['FABLE_EXE']; E = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', E, 0x3c)[0]; ns = struct.unpack_from('<H', E, pe + 6)[0]; so = pe + 24 + struct.unpack_from('<H', E, pe + 20)[0]
def rd(va, k):
    for i in range(ns):
        o = so + 40 * i; vs, v, rs, rp = struct.unpack_from('<IIII', E, o + 8)
        if v <= va - 0x400000 < v + rs: return E[rp + va - 0x400000 - v: rp + va - 0x400000 - v + k]
news = sorted(f[:8] for f in os.listdir(KD + '/new') if re.fullmatch(r'[0-9a-f]{8}\.cpp', f))
insts = [x for x in INST if '%08x' % x[6] in news]
kitl = [l.rstrip('\n').split('\t') for l in open(KD + '/KIT.tsv') if l.strip()][1:]
leafof = lambda f: re.search(r'// Leaf: (\S+)', open(f).read()).group(1)
VR = P + '/w/vtroot2'
if os.path.exists(VR): shutil.rmtree(VR)
os.makedirs(VR + '/rebuild/oracles')
for b in os.listdir(PC):
    if b != 'rebuild': os.symlink(os.path.join(PC, b), os.path.join(VR, b))
for b in os.listdir(PC + '/rebuild'):
    if b != 'oracles': os.symlink(os.path.join(PC, 'rebuild', b), os.path.join(VR, 'rebuild', b))
for b in os.listdir(PC + '/rebuild/oracles'):
    if b not in ('reloc_bindings.tsv', 'self_symbols.tsv'): os.symlink(os.path.join(PC, 'rebuild/oracles', b), os.path.join(VR, 'rebuild/oracles', b))
    else: shutil.copy(os.path.join(PC, 'rebuild/oracles', b), os.path.join(VR, 'rebuild/oracles', b))
bind = ['??_7?$PKCTRList@%s%s@@@@6B@\t%08x\t%08x' % (t, T, vt, ct) for T, t, vt, dt, g, fb, ct, gf in insts]
selfl = ['%s\t%s\tMATCH\t%s' % (q[0], q[5], q[5]) for q in kitl] + ['%08x\t%s\tRELOCATION_MATCH\t%s' % (x[6], leafof(KD + '/new/%08x.cpp' % x[6]), leafof(KD + '/new/%08x.cpp' % x[6])) for x in insts]
open(VR + '/rebuild/oracles/reloc_bindings.tsv', 'a').write('\n'.join(bind) + '\n')
open(VR + '/rebuild/oracles/self_symbols.tsv', 'a').write('\n'.join(selfl) + '\n')
env = dict(os.environ, W=VR, FABLE_ROOT=VR)
TXT = [(v, rs, rp) for nm, v, rs, rp in [(E[so+40*i:so+40*i+8].rstrip(b'\0'),)+tuple(struct.unpack_from('<I', E, so+40*i+12))+tuple(struct.unpack_from('<II', E, so+40*i+16)) for i in range(ns)] if nm == b'.text'][0]
TB = E[TXT[2]:TXT[2]+TXT[1]]
def nexttab(vt):
    nx = vt + 64; first = struct.unpack('<I', rd(nx, 4))[0]
    refs = [TXT[0] + 0x400000 + m.start() for m in re.finditer(re.escape(struct.pack('<I', nx)), TB)]
    fe = struct.unpack('<I', rd(vt + 40, 4))[0]; inside = [r for r in refs if fe <= r < fe + 0x80]
    fn = ('%08x' % fe) if inside else ''
    if inside: refs = inside + [r for r in refs if r not in inside]
    if first == 0x00bfea08: return 'the next dword 00bfea08 is _purecall, slot 0 of the next table 0x%08X' % nx
    return ('the next dword %08x is slot 0 of the next table 0x%08X (a separate table: it is code-referenced at 0x%08X%s, the list\'s stack visitor adapter)'
            % (first, nx, refs[0], (' inside ForEach 0x%s' % fn.upper()) if fn else '')) if refs else 'the next dword %08x (UNEXPLAINED: check)' % first
for T, t, vt, dt, g, fb, ct, gf in insts:
    for a in ('%08x' % g, '%08x' % ct):
        o = P + '/tryc/%s/%s.obj' % (a, a); assert os.path.exists(o), o
        n = subprocess.run(['python3', LT + '/coordinator/session_kit/vtnortti.py', o], cwd=VR, env=env, capture_output=True, text=True)
        open(KD + '/logs/vtnortti_%s.txt' % a, 'w').write(n.stdout)
        v = subprocess.run(['python3', LT + '/coordinator/vtgate2.py', o], cwd=VR, env=env, capture_output=True, text=True)
        open(KD + '/logs/vt_%s.expected' % a, 'w').write(v.stdout)
        bad = [l for l in n.stdout.splitlines() if 'BAD' in l or 'RETAIL_LONGER' in l]
        print('%s %s vtnortti: %d lines, BAD/LONGER: %s | vtgate2 last: %s' % (T, a, len(n.stdout.splitlines()), ' || '.join(bad)[:300], (v.stdout.strip().splitlines() or ['(none)'])[-1][:150]))
        if n.stderr.strip(): print('  vtnortti stderr:', n.stderr.strip()[:300])
    print('  next:', nexttab(vt))
    o = P + '/tryc/%08x/%08x.obj' % (ct, ct); out = subprocess.run(['llvm-objdump', '-r', o], capture_output=True, text=True).stdout
    rel = {}; cur = None
    for l in out.splitlines():
        m = re.match(r'RELOCATION RECORDS FOR \[(.*)\]:', l)
        if m: cur = []; rel[len(rel)] = cur; continue
        m = re.match(r'([0-9a-f]{8})\s+(\S+)\s+(\S+)', l)
        if cur is not None and m: cur.append((int(m.group(1), 16), m.group(3)))
    tab = [sorted(v) for v in rel.values() if any('MorphToArray' in s for _, s in v)][0]
    base = tab[1][0] if tab[0][1].startswith('??_R4') else tab[0][0]
    sl = {(x - base) // 4: s for x, s in tab if x >= base}
    want = ['_purecall'] * 4 + ['deleting destructor (row 0x%08X)' % g] + ['%s (row 0x%08X)' % (m_, fb + off) for m_, off in (('MorphToArray', 0), ('MorphToTree', 0x10), ('Find', 0x20), ('Remove', 0x40), ('Add', 0x60))] + \
           ['ForEach', 'GetFirst (landed 0x%08X)' % gf, 'GetLast', 'GetItemByIndex', 'Reserve', 'GetCount']
    L = ['# hand check (CX1c shape, regenerated by CX1d pklogs.py 2026-12-19): retail vftable 0x%08X (PKCTRList<%s>; libpk has no RTTI, so vtgate2 cannot find it) slot by slot' % (vt, T),
         '# against the slot relocations of its ??_7 in the kit object 0x%08X (0x%08X emits the same table).' % (ct, g), '# slot  retail-addr  retail-target  kit-object slot symbol  -> member']
    for i in range(17):
        v = struct.unpack('<I', rd(vt + 4 * i, 4))[0]
        L.append('%2d  0x%08X  0x%08X  %-64s %s' % (i, vt + 4 * i, v, sl.get(i, '(none: the object table has 16 slots)'), want[i] if i < 16 else 'not a slot: vtnortti RETAIL_LONGER; ' + nexttab(vt)))
    open(KD + '/logs/vt_%08x_hand.txt' % vt, 'w').write('\n'.join(L) + '\n')
print('LOGS_DONE', kit)
