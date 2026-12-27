import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/x')
from conv import *
def L(a,v):
    t=T(a); t.t=open(X+a+'.'+v+'.cpp').read(); return t
t=L('00713850','a'); t.R('    CIntelligentPointer<CScriptGameResourceObjectScriptedThing> PScriptHandleImp; ','    unsigned char       _pad0a[2];\n    CIntelligentPointer<CScriptGameResourceObjectScriptedThing> PScriptHandleImp; ').w('b')
for v,w in (('a','c'),('b','d')):
    t=L('007446b0',v); t.R('    CIntelligentPointer<const CThing> PerceivedThing; ','    unsigned char _pad0a[2];\n    CIntelligentPointer<const CThing> PerceivedThing; ').w(w)
t=L('009614a0','a'); t.R('    CThingPlayerCreature* hero = ','    CThing* hero = ').R('pointer.Set(hero);','pointer.Set((CThingPlayerCreature*)hero);').w('c')
t=L('009614a0','b'); t.R('    CThing* Creature; ','    CThing* Creature; '); t.R('PBrain->Creature->GetPos()','PBrain->GetCreature()->GetPos()').R('    CThing* Creature;                               // +0x18\n','    CThing* Creature;                               // +0x18\n    CThing* GetCreature() const { return Creature; }\n').w('d')
t=L('009614a0','c'); t.R('            PTargetThing = pointer;','            PTargetThing.Set(pointer.Get());').w('e')
t=L('00941210','a'); t.R('{\n                CIntelligentPointer<CThing> pointer;\n                pointer.Set(board);\n                PHopscotchBoard = pointer;\n            }','PHopscotchBoard = CIntelligentPointer<CThing>(board);').w('b')
t=L('00941210','a'); t.R('((CThing*)PHopscotchBoard.GetPItem())->','PHopscotchBoard.Get()->',2).w('c')
