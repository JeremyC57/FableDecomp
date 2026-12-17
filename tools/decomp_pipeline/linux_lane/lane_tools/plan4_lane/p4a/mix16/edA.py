import re,glob,sys
W='/tmp/claude-0/s/998039617953/scratchpad/wt_p4a16'
NEW='/tmp/claude-0/s/998039617953/scratchpad/p4a/mix16/new'
NOTE = ('// Naming (PLAN5 P4A_MIX16): the action pointer is CCountedPointer<CCombatActionBase>, as the 51 landed sibling OnCreate rows bind\n'
        '//   0x00905FD0 (FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z; the CCreatureActionBase instance is\n'
        '//   0x00668D90, a byte-identical body in the creature-action code). CCombatActionBase (engine/CCombatActionBase.h, the actions\' base)\n'
        '//   is only named here: each new action is converted to it by a cast (single inheritance at offset 0: no code).\n')
for a in sys.argv[1:]:
    f=glob.glob(f'{W}/rebuild/src/compiled/00/90/*_{a}.cpp')[0]; t=open(f).read()
    t,k1=re.subn(r'(class CCreatureActionBase \{\npublic:\n    virtual ~CCreatureActionBase\(\);\n\};\n)', r'\1class CCombatActionBase;\n', t, count=1)
    t,k3=re.subn(r'CCountedPointer<CCreatureActionBase> action;', 'CCountedPointer<CCombatActionBase> action;', t)
    t,k2=re.subn(r'action = new (CCreatureAction_\w+)\(', r'action = (CCombatActionBase*)new \1(', t)
    t=t.replace('// 0x00905FD0 for CCreatureActionBase','// 0x00905FD0 for CCombatActionBase')
    i=t.index('\n',t.index('// Leaf:'))+1; t=t[:i]+NOTE+t[i:]
    open(NEW+'/'+f.split('/')[-1],'w').write(t); print(a,k1,k2,k3)
