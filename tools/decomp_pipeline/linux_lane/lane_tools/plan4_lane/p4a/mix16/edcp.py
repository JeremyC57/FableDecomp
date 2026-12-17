#!/usr/bin/env python3
# edcp.py WT : CCountedPointer<CCombatActionBase>::Reset binder respells (0x00905FD0) into new/
import glob, re, sys
WT = sys.argv[1]; NEW = '/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
A = ['009061e0', '00907e00', '00908810', '00908960', '00908f20', '0090a340']
B = ['00906050', '00909e30', '0090a1f0']
NOTE = ('// Naming (PLAN5 P4A_MIX16): the action pointer is CCountedPointer<CCombatActionBase>, as the 51 landed sibling OnCreate rows bind\n'
        '//   0x00905FD0 (FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z; the CCreatureActionBase instance is\n'
        '//   0x00668D90, a byte-identical body in the creature-action code).\n')
for a in A + B:
    f = glob.glob(f'{WT}/rebuild/src/compiled/00/90/*_{a}.cpp')[0]; t = open(f).read(); o = t
    if a in A:
        t, k1 = re.subn(r'(class CCreatureActionBase \{\npublic:\n    virtual ~CCreatureActionBase\(\);\n\};\n)',
                        r'\1class CCombatActionBase : public CCreatureActionBase {                 // FableWin.pdb: every CCreatureAction_* combat action derives from it\npublic:\n};\n', t, count=1)
        t, k2 = re.subn(r'(class CCreatureAction_\w+ : public )CCreatureActionBase\b', r'\1CCombatActionBase', t)
        t, k3 = re.subn(r'CCountedPointer<CCreatureActionBase> action;', 'CCountedPointer<CCombatActionBase> action;', t)
        t = t.replace('// 0x00905FD0 for CCreatureActionBase', '// 0x00905FD0 for CCombatActionBase')
        ks = (k1, k2, k3)
    else:
        t, k1 = re.subn(r'\nstruct CCountedPointer \{', '\ntemplate <class T> struct CCountedPointer {', t, count=1)
        t, k3 = re.subn(r'\bCCountedPointer action;', 'CCountedPointer<CCombatActionBase> action;', t)
        ks = (k1, k3)
    i = t.index('\n', t.index('// Leaf:')) + 1
    t = t[:i] + NOTE + t[i:]
    open(NEW + '/' + f.split('/')[-1], 'w').write(t)
    print(a, ks)
