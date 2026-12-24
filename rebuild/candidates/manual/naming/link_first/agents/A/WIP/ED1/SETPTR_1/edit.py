"""edit.py ROOT : the 'pointer set through a temporary' rows take their PDB name over the shared header (SETPTR_1). rows.txt"""
import os,re,subprocess,sys
root=sys.argv[1]; D0=os.environ['KEEP']+'/SETPTR_1/'
G=lambda a:subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,t): os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
IP=['CINTELLIGENTPOINTER','CINTELLIGENTPOINTER_ASSIGN']
# address: (signature line, leaf, macros, lines before the header, header, body statement)
J={
'00487b80':('void CPlayer::SetPlayerCharacter(CThingPlayerCreature* character)','?SetPlayerCharacter@CPlayer@@QAEXPAVCThingPlayerCreature@@@Z',['PLAYER','CPLAYER_SETPLAYERCHARACTER'],'','CPlayer.h','PlayerCharacter = character;'),
'004ab270':('void CTCHero::SetTeleportParticle(CThing& particle)','?SetTeleportParticle@CTCHero@@QAEXAAVCThing@@@Z',['CTCHERO_TELEPORTPARTICLE_MEMBER'],'','CTCHero.h','PTeleportParticle = &particle;'),
'005ed440':('void CTCCreatedEntity::SetPCreator(const CThing& creator)','?SetPCreator@CTCCreatedEntity@@QAEXABVCThing@@@Z',['CTCCREATEDENTITY_SETPCREATOR_OUTOFLINE'],'','CTCCreatedEntity.h','PCreator = &creator;'),
'00669230':('void CThingDeadCreature::SetKiller(const CThingCreatureBase* killer)','?SetKiller@CThingDeadCreature@@QAEXPBVCThingCreatureBase@@@Z',['CTHINGDEADCREATURE_KILLER_PASS26','CTHINGDEADCREATURE_SETKILLER'],'class CClass;\nclass CThingCreatureBase;\n','CThingDeadCreature.h','PKiller = killer;'),
'0072a4a0':('void NCameraModes::CScriptModuleBase::SetPCameraPoint(CThing& camera_point)','?SetPCameraPoint@CScriptModuleBase@NCameraModes@@QAEXAAVCThing@@@Z',['NCAMERAMODES_CSCRIPTMODULEBASE_SETTERS'],'','NCameraModes_CScriptModuleBase.h','PCamPoint = &camera_point;'),
'0074d0d0':('void CTCGeneratedCreature::SetGenerator(const CThing& generator)','?SetGenerator@CTCGeneratedCreature@@QAEXABVCThing@@@Z',['CTCBASE'],'','CTCGeneratedCreature.h','PGenerator = &generator;'),
'0079f910':('void CTCWillLightning::SetTargetOverride(CThing& target)','?SetTargetOverride@CTCWillLightning@@QAEXAAVCThing@@@Z',['CTCBASE','CTCWILLLIGHTNING_CLASS','CTCWILLLIGHTNING_SETTARGETOVERRIDE'],'','CTCWillLightning.h','PTargetOverride = &target;'),
'007c76d0':('void CTCTurncoat::SetTurncoatOriginator(CThing* originator)','?SetTurncoatOriginator@CTCTurncoat@@QAEXPAVCThing@@@Z',['CTCBASE','CTCTURNCOAT'],'#include "engine/ETCInterfaceType.h"\nclass CCharString;\nclass CThing;\n','CTCTurncoat.h','TurncoatOriginator = originator;'),
'0085ab00':('void CTCFlourishTarget::SetAttacker(const CThing& attacker)','?SetAttacker@CTCFlourishTarget@@QAEXABVCThing@@@Z',['CTCFLOURISHTARGET_SETTERS'],'','CTCFlourishTarget.h','PAttacker = &attacker;'),
'00860560':('void CVillageTaskTorch::AssignCreatureToTask(const CThing& creature)','?AssignCreatureToTask@CVillageTaskTorch@@UAEXABVCThing@@@Z',['CVILLAGETASKTORCH'],'class CThing;\n','CVillageTaskTorch.h','CreatureAssignedToTask = &creature;'),
'00860750':('void CVillageTaskHorn::AssignCreatureToTask(const CThing& creature)','?AssignCreatureToTask@CVillageTaskHorn@@UAEXABVCThing@@@Z',['CVILLAGETASKHORN'],'class CThing;\n','CVillageTaskHorn.h','CreatureAssignedToTask = &creature;'),
'00860e20':('void CVillageTaskSecuritySweep::AssignCreatureToTask(const CThing& creature)','?AssignCreatureToTask@CVillageTaskSecuritySweep@@UAEXABVCThing@@@Z',['CVILLAGETASKSECURITYSWEEP'],'class CThing;\n','CVillageTaskSecuritySweep.h','CreatureAssignedToTask = &creature;'),
'008abba0':('void CTCTargetingAI::SetScriptTargetOverride(CThingCreatureBase* target)','?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z',['CTCBASE','CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE_OUTOFLINE'],'class CThingCreatureBase;\n','CTCTargetingAI.h','PScriptTargetOverride = target;'),
'00933280':('void CTCVillage::SetGuardWarningHero(CThingAICreature* creature)','?SetGuardWarningHero@CTCVillage@@QAEXPAVCThingAICreature@@@Z',['CTCBASE','CTCVILLAGE','GUARD_CRIMINAL_UPDATE_PASS29'],'','CTCVillage.h','GuardWarningHero = creature;'),
}
for a,(sig,leaf,mac,pre,hdr,body) in J.items():
    f=G(a); t=rd(f); i=t.index('class CBaseObject;'); c=t[:i].split('\n'); c[0]='// '+re.sub(r'^void ','',sig)+' -- '+c[0].split(' -- ',1)[1]
    c=[l.replace(' The class comes from the manifest label when unique.','') for l in c]
    t='// Leaf: '+leaf+'\n'+'\n'.join(c).rstrip('\n')+'\n// Name and signature: Ego_r.pdb and FableWin.pdb; the class and its member come from the shared header.\n'
    t+=''.join('#define FABLE_RETAIL_%s\n'%m for m in mac+IP)+pre+'#include "engine/%s"\n\n%s\n{\n    %s\n}\n'%(hdr,sig,body)
    x=D0+'fix/%s.cpp'%a; wr(f,rd(x) if os.path.exists(x) else t)
H='rebuild/include/engine/'
def hd(h,*p):
    t=rd(H+h)
    for o,n in p: assert t.count(o)==1,(h,o,t.count(o)); t=t.replace(o,n)
    wr(H+h,t)
def opt(m,decl,addr,row,mang,nl='\n'): return '#ifdef FABLE_RETAIL_%s\n    // Opt-in (E1_SETPTR_1, row 0x%s): declaration only. Ego_r.pdb and FableWin.pdb %s.\n%s    %-68s // 0x%s\n#endif\n'%(m,row,mang,'public:\n' if nl!='\n' else '',decl,addr)
exec(open(D0+'headers.py').read())
open(D0+'rows.txt','w').write('\n'.join(sorted(set(list(J)+CALLERS)))+'\n'); print(len(J),'homes',len(CALLERS),'callers')
