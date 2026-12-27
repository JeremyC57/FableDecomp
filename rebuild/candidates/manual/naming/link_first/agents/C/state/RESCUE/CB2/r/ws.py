import re
p='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/'; t=open(p+'bak/lm/009432c0.cpp',encoding='latin-1').read()
a=t.index('enum EAIActionRepeat;'); b=t.index('class CTCVillage { public:'); 
D='CCHARSTRING CCLASS DEF_CLASS_BASE BASE_OBJECT CTHING CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_HOMEBUILDING CTHINGAICREATURE_SAVE CTHINGAICREATURE_WORKBUILDING CTHINGAICREATURE_BUILDING_GETTERS_PASS26 CINTELLIGENTPOINTER CTCBASE CTCGRAPHICAPPEARANCE_DUMMYOBJECT'.split()
I='fable_string.h engine/fable_ai_action_enums.h engine/C3DVector.h engine/CRightHandedSet.h engine/CIntelligentPointer.h engine/CThingAICreature.h engine/CThingBuilding.h engine/NGraphicAppearance_CTCGraphicAppearance.h'.split()
mid=''.join('#define FABLE_RETAIL_%s\n'%d for d in D)+''.join('#include "%s"\n'%i for i in I)
mid+='bool __fastcall GetDummyObjectRecursive(const CThing* thing, const CCharString& name, long index, unsigned long flags, C3DVector& pos, CRightHandedSet& set);   // 0x00942B30\n'
r=t[b:]
r=r.replace('CThingCreatureBase* PCreature;              //','CThingAICreature* PCreature;                //').replace('CThingCreatureBase* GetCreature()','CThingAICreature* GetCreature()').replace('enum EAIActionReturn { };\n','')
r=r.replace('school(GetCreature()->Workplace.Get())','school(GetCreature()->GetWorkBuilding())').replace('((CThing*)school.GetPItem())->GetInterface(&member, 0x23)','school.Get()->GetTC(TCI_VILLAGE_MEMBER, &member)').replace('GetCreature()->GetInterface(&self, 0x23)','GetCreature()->GetTC(TCI_VILLAGE_MEMBER, &self)')
r=r.replace('GetSchoolTimes(*(&startTime), *(&endTime))','GetSchoolTimes(startTime, endTime)').replace('CTCGraphicAppearance* app = ((CThing*)school.GetPItem())->PGraphicAppearance;','const NGraphicAppearance::CTCGraphicAppearance* app = school.Get()->GetTCGraphicAppearance();').replace('app->GetDummyObject(name, 0, 0, &boardPos, &boardSet, 1.0f)','app->GetDummyObject(name, 0, 0, boardPos, boardSet, 1.0f)')
r=r.replace('((CThing*)school.GetPItem())','school.Get()').replace('(EAIActionRepeat)(2)','ACTION_REPEAT_CALLBACK')
r=re.sub(r'(boardSet|deskSet)\.Up',r'\1.GetForward()',r).replace(' == 4)',' == AI_ACTION_IN_PROGRESS)').replace(' != 4)',' != AI_ACTION_IN_PROGRESS)')
open(p+'e/009432c0.cpp','w',encoding='latin-1').write(t[:a]+mid+r)
