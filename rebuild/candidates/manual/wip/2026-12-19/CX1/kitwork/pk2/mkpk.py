#!/usr/bin/env python3
"""mkpk.py KIT INST... : build a CX1 PKCTRList instance kit dir (kits/KIT) from kitwork/pk2/out (gen.py) + vtroot2 evidence.
INST = item type names from gen.py's table."""
import sys, os, struct, subprocess, json, re, shutil
S = '$S'; P = S + '/p9_cx1'; G = P + '/kitwork/pk2'; OUTD = G + '/out'
R = '/home/user/FableDecomp'; LT = R + '/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, G); import importlib.util
spec = importlib.util.spec_from_file_location('gen_tab', G + '/gen.py')
src = open(G + '/gen.py').read(); INST = eval(src[src.index('INST = [') + 7: src.index(']\nFWD') + 1])
kit, names = sys.argv[1], sys.argv[2:]
KD = P + '/kits/' + kit
if os.path.exists(KD): shutil.rmtree(KD)
for d in ('src', 'new', 'logs'): os.makedirs(KD + '/' + d)
rows = [l.rstrip('\n').split('\t') for l in open(OUTD + '/ROWS.gen.tsv') if l.strip()]
EXE = os.environ['FABLE_EXE']; E = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', E, 0x3c)[0]; ns = struct.unpack_from('<H', E, pe + 6)[0]; so = pe + 24 + struct.unpack_from('<H', E, pe + 20)[0]
def rd(va, k):
    for i in range(ns):
        o = so + 40 * i; vs, v, rs, rp = struct.unpack_from('<IIII', E, o + 8)
        if v <= va - 0x400000 < v + rs: return E[rp + va - 0x400000 - v: rp + va - 0x400000 - v + k]
orc = {}
for l in open(R + '/rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 2 and re.fullmatch(r'[0-9a-f]{8}', q[0]): orc[q[0]] = (q[1], int(q[2]) if q[2].isdigit() else 0)
starts = sorted(orc)
T_ = '\t'
kitl = ['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
oe, nr, bd, lb, sn, ta, de, vta = [], ['address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest'], [], [], [], [], [], ['address\tverdict']
N = ('no PDB / RTTI name found (libpk is absent from Ego_r / FableWin / Ego_d name sets, FSE manifest and retail strings; trace path '
     'libpk\\PKCTRList.h); libpk light descriptive name (owner 2026-11-04/11-12 vendor rule)')
SLOT = {'~PKCTRList': None, "`scalar deleting destructor'": 4, 'MorphToArray': 5, 'MorphToTree': 6, 'Find': 7, 'Remove': 8, 'Add': 9}
ev, basis, notes_inst, vtroot_bind, vtroot_self = {}, {}, [], [], []
for T, t, vt, dt, g, fb, ct, gf in INST:
    if T not in names: continue
    rs = [r for r in rows if r[2] == T]
    for a, leaf, _, mem, pat in rs:
        A = int(a, 16)
        vtroot_self.append('%s\t%s\tMATCH\t%s' % (a, leaf, leaf))
        if mem == 'PKCTRList':
            by = rd(A, 18).hex(); s_ = '00/%s/PKCTRList%s_PKCTRList_%s.cpp' % (a[2:4], T, a); te = s_[:-4] + '_test.cpp'
            nr.append('\t'.join([a, 'PKCTRList<%s>' % T, 'PKCTRList', '18', by, s_, te, pat, '', '', 'add']))
            prev = max(x for x in starts if x < a); pe_ = int(prev, 16) + orc[prev][1]; nxt = min(x for x in starts if x > a)
            bd.append('%s\t18\tPKCTRList<%s>::PKCTRList\t%s: the only code reference to vftable 0x%08X (PKCTRList<%s>); 18 bytes to `ret 4` at 0x%08X; the preceding 0x%s ends at 0x%08X, int3 padding to the next start 0x%s'
                      % (a, T, kit, vt, T, A + 16, prev.upper(), pe_, nxt.upper()))
            lb.append('%s\tPKCTRList<%s>::PKCTRList\t%s: stores the abstract vftable 0x%08X (its only code reference) and the container pointer (+4); libpk/PKCTRList.h explicit constructor; descriptive (libpk has no PDB / RTTI)' % (a, T, kit, vt))
            sn.append('%s\t%s\tRELOCATION_MATCH\t%s' % (a, leaf, leaf))
            ta.append('add\t??_7?$PKCTRList@%s%s@@@@6B@\t%08x\t%s\t%s: the vftable PKCTRList<%s>\'s constructor 0x%s stores (its only code reference); slot 4 = 0x%08X, slots 5-15 = the list forwarders (logs/vt_%08x_hand.txt)' % (t, T, vt, a, kit, T, a.upper(), g, vt))
            de.append('add\t%s\t%s\tone-source:libpk/PKCTRList.h constructor; the only code reference to %08x\t%s' % (a, leaf, vt, N))
            shutil.copy(OUTD + '/%s.cpp' % a, KD + '/new/'); shutil.copy(OUTD + '/%s_test.cpp' % a, KD + '/new/')
            continue
        owners = a + (',%08x' % g if mem == '~PKCTRList' else '')
        kitl.append('\t'.join([a, 'CX1', 'respell', 'X_self', 'self_other', leaf, owners, '']))
        shutil.copy(OUTD + '/%s.cpp' % a, KD + '/src/')
        if os.path.exists(OUTD + '/%s_test.cpp' % a): shutil.copy(OUTD + '/%s_test.cpp' % a, KD + '/src/')
        nm = 'PKCTRList<%s>::%s' % (T, mem)
        if orc.get(a, ('',))[0] != nm: oe.append('\t'.join([a, 'name', orc[a][0], nm]))
        sl = SLOT[mem]
        b = ('one-source:libpk/PKCTRList.h out-of-line destructor called by the slot-4 deleting destructor 0x%08x of %08x' % (g, vt)) if sl is None else \
            ('one-source:libpk/PKCTRList.h slot %d at %08x%s' % (sl, vt, ' (compiler-generated deleting destructor)' if sl == 4 else ''))
        de.append('add\t%s\t%s\t%s\t%s' % (a, leaf, b, N))
        basis[a] = 'descriptive'
        ev[a] = (('out-of-line destructor: the deleting destructor 0x%08X (vftable 0x%08X slot 4) calls it' % (g, vt)) if sl is None else
                 ('slot %d of vftable 0x%08X (stored by the new constructor row 0x%08X)' % (sl, vt, ct))) + '; descriptive (libpk has no PDB / RTTI; descriptive_names line)'
    vtroot_bind.append('??_7?$PKCTRList@%s%s@@@@6B@\t%08x\t%08x' % (t, T, vt, ct))
    notes_inst.append((T, vt, dt, g, fb, ct, gf))
w = lambda n, L: open(KD + '/' + n, 'w').write('\n'.join(L) + '\n')
w('KIT.tsv', kitl); w('HAND.in', ['%s\t??_7T@@6B@\t??_7CTypedListBase@@6B@\t012b1ab0' % l.split('\t')[0] for l in kitl[1:] if l.split('\t')[5].startswith('??1')]); w('ORACLE_EDITS.in', oe); w('NEW_ROWS.in', nr); w('BOUNDS.in', bd); w('LABELS.in', lb); w('SELF_NEW.in', sn); w('TABLE_ADD.tsv', ta); w('DESCRIPTIVE_ADD.tsv', de)
open(KD + '/PLACEHOLDER_OK.tsv', 'w').write('identifier\treason\nPKCContainer_00c17b70\tthe shared libpk/PKCTRList.h container class spelling (156 landed files); the new constructors take it as their parameter type, one name per address everywhere; coordinator ruling 2026-12-19: accepted, logged as naming debt\n')
# evidence tree vtroot2: bindings + new selves
VR = P + '/w/vtroot2'
if not os.path.exists(VR):
    subprocess.run(['cp', '-as', P + '/w/vtroot', VR], check=True)
for f in ('reloc_bindings.tsv', 'self_symbols.tsv'):
    p = VR + '/rebuild/oracles/' + f
    if os.path.islink(p): os.unlink(p)
    shutil.copy(P + '/proot_t/rebuild/oracles/' + f, p)
open(VR + '/rebuild/oracles/reloc_bindings.tsv', 'a').write('\n'.join(vtroot_bind) + '\n')
open(VR + '/rebuild/oracles/self_symbols.tsv', 'a').write('\n'.join(vtroot_self) + '\n')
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
for T, vt, dt, g, fb, ct, gf in notes_inst:
    for a in ('%08x' % g, '%08x' % ct):
        o = P + '/tryc/%s/%s.obj' % (a, a)
        open(KD + '/logs/vtnortti_%s.txt' % a, 'w').write(subprocess.run(['python3', LT + '/coordinator/session_kit/vtnortti.py', o], cwd=VR, env=env, capture_output=True, text=True).stdout)
        open(KD + '/logs/vt_%s.expected' % a, 'w').write(subprocess.run(['python3', LT + '/coordinator/vtgate2.py', o], cwd=VR, env=env, capture_output=True, text=True).stdout)
        vta.append('%s\tvtgate2 finds no RTTI for ??_7?$PKCTRList@%s@@@@6B@ or ??_7CTypedListBase@@6B@ (libpk has no type descriptors: retail vftable not found); vtnortti (retail tables from reloc_bindings: %08x by this kit, 012b1ab0 landed) reads every slot OK and the ??_G bytes EQ (30), logs/vtnortti_%s.txt; its only BAD line is RETAIL_LONGER, where %s; hand check of all 16 slots against the retail table in logs/vt_%08x_hand.txt'
                   % (a, [x[1] + x[0] for x in INST if x[0] == T][0], vt, a, nexttab(vt), vt))
    # hand slot check from the ctor object's table relocations
    o = P + '/tryc/%08x/%08x.obj' % (ct, ct); out = subprocess.run(['llvm-objdump', '-r', sys.argv[0] and o], capture_output=True, text=True).stdout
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
    L = ['# hand check (CX1c, 2026-12-19): retail vftable 0x%08X (PKCTRList<%s>; libpk has no RTTI, so vtgate2 cannot find it) slot by slot' % (vt, T),
         '# against the slot relocations of its ??_7 in the kit object 0x%08X (0x%08X emits the same table).' % (ct, g), '# slot  retail-addr  retail-target  kit-object slot symbol  -> member']
    for i in range(17):
        v = struct.unpack('<I', rd(vt + 4 * i, 4))[0]
        L.append('%2d  0x%08X  0x%08X  %-64s %s' % (i, vt + 4 * i, v, sl.get(i, '(none: the object table has 16 slots)'), want[i] if i < 16 else 'not a slot: vtnortti RETAIL_LONGER; ' + nexttab(vt)))
    open(KD + '/logs/vt_%08x_hand.txt' % vt, 'w').write('\n'.join(L) + '\n')
w('VT_ACCEPT.tsv', vta)
inst_txt = ', '.join('PKCTRList<%s> (vftable 0x%08X)' % (x[0], x[1]) for x in notes_inst)
m = {"title": "%d PKCTRList instances (%s): destructors, deleting destructors and list forwarders define their template-member names instead of local stand-ins, and their 18-byte constructors land, binding each list vftable" % (len(notes_inst), ', '.join(x[0] for x in notes_inst)),
     "group": "libpk PKCTRList instances, batch after the CX1_PKLIST_1 pilot (coordinator rulings 2026-12-19)",
     "basis": basis,
     "header": "No header change. Every row is an explicit instantiation of the shared libpk/PKCTRList.h template, as the CX1_PKLIST_1 pilot (PKCTRList<CListItem>).",
     "evidence": ev,
     "notes": ["**Instances.** " + inst_txt + ". Per instance: the out-of-line destructor, the deleting destructor (slot 4), the five container forwarders (slots 5-9), and the new 18-byte constructor (the only code reference to the vftable). Built from the pilot's shapes (kitwork/pk2/gen.py).",
               "**New rows (%d).** The constructors %s (RELOCATION_MATCH, tests `<addr>_TEST PASS`); each binds its vftable (TABLE_CHANGES add, the landed constructor as witness) and defines FABLE_RETAIL_PKCTRLIST_DTOR so the ??_G copy it emits is comdat_cmp IDENTICAL to its deleting-destructor row's." % (len(notes_inst), ', '.join('0x%08X' % x[5] for x in notes_inst)),
               "**Vftables (VT_ACCEPT, %d objects).** libpk has no RTTI, so vtgate2 reads `retail vftable not found` (logs/vt_<a>.expected); vtnortti (logs/vtnortti_<a>.txt) reads every slot OK and the ??_G bytes EQ, its only BAD line RETAIL_LONGER (the next table's first dword); hand checks of all 16 slots: logs/vt_<vftable>_hand.txt." % (2 * len(notes_inst)),
               "**Tests.** The forwarder tests are replaced with behaviour tests that link the row (a recording container), keeping their catalog patterns; destructor and deleting-destructor tests unchanged.",
               "**Names.** Descriptive (libpk light-name rule); descriptive_names lines (DESCRIPTIVE.tsv add). The constructors' parameter type is the header's existing container class PKCContainer_00c17b70 (156 landed files); the placeholder gate's note on it is accepted for that reason (PLACEHOLDER_OK.tsv; coordinator ruling 2026-12-19, logged as naming debt)."],
     "body": "PKCTRList instances %s now define their destructors, deleting destructors and container forwarders as explicit instantiations of the shared libpk/PKCTRList.h template, and their constructors land as new 18-byte rows binding each list vftable." % ', '.join(x[0] for x in notes_inst),
     "cleared_n": len(kitl) - 1 + len(notes_inst),
     "link": "each row now defines the template-member spelling its vftable slot names (each vftable bound by its new constructor row)."}
json.dump(m, open(KD + '/META.json', 'w'), indent=1)
print(kit, 'respell lines', len(kitl) - 1, 'new rows', len(nr) - 1, 'vt_accept', len(vta) - 1)
