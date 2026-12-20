#!/usr/bin/env python3
"""pkmeta.py KIT (CX1d): rebuild the hand-back-lost inputs of a PKCTRList kit (kits/KIT) from its own files, the mkpk.py way, without
touching src/, new/, TABLE_ADD.tsv, DESCRIPTIVE_ADD.tsv, VT_ACCEPT.tsv or PLACEHOLDER_OK.tsv (CX1c wrote those). Writes HAND.in,
ORACLE_EDITS.in, NEW_ROWS.in, BOUNDS.in, LABELS.in, SELF_NEW.in, META.json. The vftable logs come from pklogs.py (needs objects)."""
import sys, os, struct, json, re
S = os.environ['S']; P = S + '/p9_cx1'; R = S + '/wt_cx1'
src = open(P + '/kitwork/pk2/gen.py').read(); INST = eval(src[src.index('INST = [') + 7: src.index(']\nFWD') + 1])
INST = [('CListItem', 'U', 0x012B1BC0, 0x00C098B0, 0x00C09E00, 0x00C09BC0, 0x00C09DE0, 0x00C09C40)] + INST   # the CX1_PKLIST_1 pilot
kit = sys.argv[1]; KD = P + '/kits/' + kit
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
kitl = [l.rstrip('\n').split('\t') for l in open(KD + '/KIT.tsv') if l.strip()][1:]
kaddr = {q[0] for q in kitl}
news = sorted(f[:8] for f in os.listdir(KD + '/new') if re.fullmatch(r'[0-9a-f]{8}\.cpp', f))
leafof = lambda f: re.search(r'// Leaf: (\S+)', open(f).read()).group(1)
insts = [x for x in INST if '%08x' % x[6] in news]
assert insts and len(insts) == len(news), (news, [x[0] for x in insts])
nr = ['address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest']; bd = []; lb = []; sn = []; oe = []; ev = {}; basis = {}
for T, t, vt, dt, g, fb, ct, gf in insts:
    a = '%08x' % ct; A = ct; leaf = leafof(KD + '/new/%s.cpp' % a)
    by = rd(A, 18).hex(); s_ = '00/%s/PKCTRList%s_PKCTRList_%s.cpp' % (a[2:4], T, a); te = s_[:-4] + '_test.cpp'
    nr.append('\t'.join([a, 'PKCTRList<%s>' % T, 'PKCTRList', '18', by, s_, te, '%s_TEST PASS' % a, '', '', 'add']))
    prev = max(x for x in starts if x < a); pe_ = int(prev, 16) + orc[prev][1]; nxt = min(x for x in starts if x > a)
    bd.append('%s\t18\tPKCTRList<%s>::PKCTRList\t%s: the only code reference to vftable 0x%08X (PKCTRList<%s>); 18 bytes to `ret 4` at 0x%08X; the preceding 0x%s ends at 0x%08X, int3 padding to the next start 0x%s'
              % (a, T, kit, vt, T, A + 16, prev.upper(), pe_, nxt.upper()))
    lb.append('%s\tPKCTRList<%s>::PKCTRList\t%s: stores the abstract vftable 0x%08X (its only code reference) and the container pointer (+4); libpk/PKCTRList.h explicit constructor; descriptive (libpk has no PDB / RTTI)' % (a, T, kit, vt))
    sn.append('%s\t%s\tRELOCATION_MATCH\t%s' % (a, leaf, leaf))
    mem = {dt: '~PKCTRList', g: "`scalar deleting destructor'", fb: 'MorphToArray', fb + 0x10: 'MorphToTree', fb + 0x20: 'Find', fb + 0x40: 'Remove', fb + 0x60: 'Add'}
    SLOT = {'~PKCTRList': None, "`scalar deleting destructor'": 4, 'MorphToArray': 5, 'MorphToTree': 6, 'Find': 7, 'Remove': 8, 'Add': 9}
    for ad, m in mem.items():
        x = '%08x' % ad; assert x in kaddr, (kit, x, m)
        nm = 'PKCTRList<%s>::%s' % (T, m)
        if orc.get(x, ('',))[0] != nm: oe.append('\t'.join([x, 'name', orc[x][0], nm]))
        sl = SLOT[m]; basis[x] = 'descriptive'
        ev[x] = (('out-of-line destructor: the deleting destructor 0x%08X (vftable 0x%08X slot 4) calls it' % (g, vt)) if sl is None else
                 ('slot %d of vftable 0x%08X (stored by the new constructor row 0x%08X)' % (sl, vt, ct))) + '; descriptive (libpk has no PDB / RTTI; descriptive_names line)'
w = lambda n, L: open(KD + '/' + n, 'w').write('\n'.join(L) + '\n')
w('HAND.in', ['%s\t??_7T@@6B@\t??_7CTypedListBase@@6B@\t012b1ab0' % q[0] for q in kitl if q[5].startswith('??1')])
w('ORACLE_EDITS.in', oe); w('NEW_ROWS.in', nr); w('BOUNDS.in', bd); w('LABELS.in', lb); w('SELF_NEW.in', sn)
inst_txt = ', '.join('PKCTRList<%s> (vftable 0x%08X)' % (x[0], x[2]) for x in insts)
n = len(insts); names = ', '.join(x[0] for x in insts)
pilot = kit == 'CX1_PKLIST_1'
m = {"title": ("PKCTRList<CListItem> pilot: its destructor, deleting destructor and five list forwarders define their template-member names instead of local stand-ins, and its 18-byte constructor lands, binding the list vftable" if pilot else
               "%d PKCTRList instances (%s): destructors, deleting destructors and list forwarders define their template-member names instead of local stand-ins, and their 18-byte constructors land, binding each list vftable" % (n, names)),
     "group": ("libpk PKCTRList pilot (coordinator rulings 2026-12-19: VT_ACCEPT with vtnortti evidence, the ctor 0x00C09DE0 lands in the kit, the 5 forwarders respelt, not rule 3)" if pilot else
               "libpk PKCTRList instances, batch after the CX1_PKLIST_1 pilot (coordinator rulings 2026-12-19)"),
     "basis": basis,
     "header": "No header change. Every row is an explicit instantiation of the shared libpk/PKCTRList.h template (`template class` members, as ruled for CCountedPointer: not rule 3)" + ("." if pilot else ", as the CX1_PKLIST_1 pilot (PKCTRList<CListItem>)."),
     "evidence": ev,
     "notes": ["**Instances.** " + inst_txt + ". Per instance: the out-of-line destructor, the deleting destructor (slot 4), the five container forwarders (slots 5-9), and the new 18-byte constructor (the only code reference to the vftable)." + ("" if pilot else " Built from the pilot's shapes (kitwork/pk2/gen.py)."),
               "**New rows (%d).** The constructor%s %s (RELOCATION_MATCH, tests `<addr>_TEST PASS`); each binds its vftable (TABLE_CHANGES add, the new constructor as witness) and defines FABLE_RETAIL_PKCTRLIST_DTOR so the ??_G copy it emits is comdat_cmp IDENTICAL to its deleting-destructor row's." % (n, '' if n == 1 else 's', ', '.join('0x%08X' % x[6] for x in insts)),
               "**Destructors.** Each ??1 row's base CTypedListBase vftable store now binds `??_7CTypedListBase@@6B@` (landed 0x012B1AB0) instead of the stand-in `??_7T@@6B@` (HAND line).",
               "**Vftables (VT_ACCEPT, %d objects).** libpk has no RTTI, so vtgate2 reads `retail vftable not found` (logs/vt_<a>.expected); vtnortti (logs/vtnortti_<a>.txt) reads every slot OK and the ??_G bytes EQ, its only BAD line RETAIL_LONGER: the next dword is the next table's first entry (_purecall, or slot 0 of the list's stack-visitor table, code-referenced by its ForEach; coordinator rulings (1) and INVDRAW_2 note 1); hand checks of all 16 slots: logs/vt_<vftable>_hand.txt." % (2 * n),
               "**Tests.** The forwarder tests are behaviour tests that link the row (a recording container), keeping their catalog patterns; destructor and deleting-destructor tests unchanged.",
               "**Names.** Descriptive (libpk light-name rule; libpk is in no PDB name set, FSE manifest or retail string); descriptive_names lines (DESCRIPTIVE.tsv add). The constructors' parameter type is the header's existing container class PKCContainer_00c17b70 (156 landed files); the placeholder gate's note on it is accepted for that reason (PLACEHOLDER_OK.tsv; coordinator ruling 2026-12-19, logged as naming debt)."],
     "body": "PKCTRList instance%s %s now define%s destructors, deleting destructors and container forwarders as explicit instantiations of the shared libpk/PKCTRList.h template, and the constructor%s land%s as new 18-byte rows binding each list vftable." % ('' if n == 1 else 's', names, 's its' if n == 1 else ' their', '' if n == 1 else 's', 's' if n == 1 else ''),
     "cleared_n": len(kitl) + n,
     "link": "each row now defines the template-member spelling its vftable slot names (each vftable bound by its new constructor row); the stand-ins the rows defined (shared gap-scan names such as ?Run@T@@QAEXXZ) are gone."}
json.dump(m, open(KD + '/META.json', 'w'), indent=1)
print(kit, 'kit lines', len(kitl), 'new rows', n, 'oracle edits', len(oe))
