import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/x')
from conv import *
def L(a,v):
    t=T(a); t.t=open(X+a+'.'+v+'.cpp').read(); return t
OLD='class CBaseObject;\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n'
t=T('009432c0'); t.R('class CThing { public:\n    unsigned char _pad0[0x20];',BO+'class CThing : public CBaseObject { public:\n    unsigned char _pad08[0x18];')
t.R(OLD,'class CThingBuilding : public CThing { };\n'+IP()); t.dropstruct('struct CIntelligentPointerThing')
t.R('    CBaseIntelligentPointer Workplace; ','    CIntelligentPointer<CThingBuilding> Workplace; ')
q='    CIntelligentPointerThing school(((CThing*)GetCreature()->Workplace.GetPItem()));'
s=t.t; t.R(q,'    CIntelligentPointer<CThingBuilding> school(GetCreature()->Workplace.Get());').w('a')
t.t=s; t.R(q,'    CIntelligentPointer<CThingBuilding> school;\n    school.Set(GetCreature()->Workplace.Get());').w('b')
t=T('0094dac0'); t.R('class CThing { public:\n    unsigned char _pad0[0x20];',BO+'class CThing : public CBaseObject { public:\n    unsigned char _pad08[0x18];')
t.dropstruct('struct CIntelligentPointerThing'); t.dropstruct('struct CIntelligentPointerCreature')
t.R(OLD,'class CThingCreatureBase;\n'+IP(A))
t.R('    CIntelligentPointerCreature PEnemy; ','    CIntelligentPointer<CThingCreatureBase> PEnemy; ')
t.R('struct CAIStateGroup_TrollBase','class CThingCreatureBase : public CThingPhysical { };\n\nstruct CAIStateGroup_TrollBase')
q='PEnemy = CIntelligentPointerCreature(enemy);'
s=t.t; t.R(q,'PEnemy = CIntelligentPointer<CThingCreatureBase>((CThingCreatureBase*)enemy);').w('a')
t.t=s; t.R(q,'{\n                CIntelligentPointer<CThingCreatureBase> pointer;\n                pointer.Set((CThingCreatureBase*)enemy);\n                PEnemy = pointer;\n            }').w('b')
t=T('00911630'); t.R(OLD,IP('_CONVERT_MUTABLE')); 
for s_ in ('Thing :','Target :','ConstThing :'): t.dropstruct('struct CIntelligentPointer'+s_)
t.R('CIntelligentPointerConstThing target','CIntelligentPointer<const CThing> target',2)
q='CIntelligentPointerTarget target((CThing*)((const CThingAICreature*)PBrain->PCreature)->PeekPLoudestDetectableSound());'
s=t.t; t.R(q,'CIntelligentPointer<const CThingGameObject> target(((const CThingAICreature*)PBrain->PCreature)->PeekPLoudestDetectableSound());').w('a')
t.t=s; t.R(q,'CIntelligentPointer<const CThingGameObject> target;\n    target.Set(((const CThingAICreature*)PBrain->PCreature)->PeekPLoudestDetectableSound());').w('b')
