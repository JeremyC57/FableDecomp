import os,re
p=os.environ['KITS']+'/C_RESLOT_3/README.md'; t=open(p).read()
def r(a,b):
    global t; assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
r('5 rows; no shared header, compiler flag or function name of a landed row changes.','5 rows. One new switch in a shared header, `engine/CScriptThing.h`, off by default. No compiler flag and no function name of a landed row changes; 0x004AAEE0 changes its COMDAT selection (section 4).')
r("  - The trailing comment of a replaced line stays as a comment line of its own (1 row: 0x004AAEE0).\n",'')
r("- Plan C2, G1 (one entry per class): **0** of 541 entries closed.\n",'')
r(" They are declared in slot order with the PDB names; 0 rows also lose a destructor line that retail's class does not have."," They are declared in slot order with the PDB names. CScriptThing::MsgGetThingsKilled moves into the class's shared header, behind a switch, because retail's header has it inline.")
r("- Behaviour tests: `logs/kit_tests.log`","- Checks before the gate, with the kit applied at PREBASE: STEPS\n- Behaviour tests: `logs/kit_tests.log`")
open(p,'w').write(t)
