import re,os,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2/r/'
F={re.search(r'([0-9a-f]{8})\.cpp',l)[1]:l.strip().split('rebuild/src/compiled/')[-1] for l in open(L+'files.txt') if re.search(r'([0-9a-f]{8})\.cpp',l)}
D=[('C_ACTION_6','0074dd20','008ec700','CCreatureAction_UndeadReturnToEarth::FinishAction, whose file has the body expanded in place',
 'FableWin.pdb has it in tc_creature_generator.obj, whose CTCCreatureGenerator::CreateCreaturesUndead calls it, and 0x008EC700 of combat_action_undead.obj has it expanded in place'),
('C_ACTION_6','008e4800','008dff50','CModeChargeForcePush::FrameUpdate, its user, which has the body expanded in place','FableWin.pdb has it in creature_modes.obj, straight behind its first user CModeChargeForcePush::FrameUpdate, and the ordinary functions of the class in creature_action_will.obj; no call reaches this copy'),
('C_ACTION_6','00953750','0094fbb0','the file of CAIStateGroup_JackDragon::UpdateHover 0x00951FB0, its user','FableWin.pdb has it in ai_state_group_dragon.obj and the ordinary functions of the class in combat_action_dragon.obj; in Fable.exe it stands in one run with the class-body functions of the dragon actions (0x00953200 to 0x00953880) and in front of their deleting destructors; 0x00951FB0 calls it once and has it expanded in place once'),
('C_ACTION_7','00953530','0094fbb0','the file of CAIStateGroup_JackDragon::UpdateHover 0x00951FB0, its user, which has the body expanded in place','FableWin.pdb has it in ai_state_group_dragon.obj, straight behind its first user CAIStateGroup_JackDragon::UpdateHover, and the ordinary functions of the class in combat_action_dragon.obj; no call reaches this copy'),
('C_ACTION_7','00907fb0','00908000','the constructor of CCreatureAction_TrollAngryGroundPound, its first user, which has the body expanded in place','FableWin.pdb has it in combat_sequence_troll.obj, straight behind that constructor, and the ordinary functions of the class in combat_action_troll.obj; no call reaches this copy')]
for K,a,p,why,ev in D:
    f=L+K+'/e/%s.cpp'%a; b=L+K+'/before6/'; os.makedirs(b,exist_ok=True)
    if not os.path.exists(b+a+'.cpp'): shutil.copy(f,b)
    t=open(b+a+'.cpp',encoding='latin-1').read(); c=[l for l in t.splitlines() if l.startswith('//')]
    c=[l for l in c if not l.startswith('// Class (account C')]
    c+=['// Body: written in the class: '+ev+'.','// Unit (account C, 2026-12-25): '+why+' (no code of its own).','#include "../src/compiled/%s"'%F[p]]
    open(f,'w',encoding='latin-1').write('\n'.join(c)+'\n')
