import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/x')
from conv import *
t=T('00967650'); t.t=open(X+'00967650.b.cpp').read()
t.R('(CThingBuilding*)((CThing*)((CThingAICreature*)GetCreature(this))->PWorkplace.GetPItem());','((CThingAICreature*)GetCreature(this))->PWorkplace.Get();').R('    CBaseIntelligentPointer PWorkplace; ','    CIntelligentPointer<CThingBuilding> PWorkplace; ')
s=t.t; i=s.index('class CThingBuilding : public CThing { };\n'); s=s.replace('class CThingBuilding : public CThing { };\n',''); s=s.replace('class CTCVillage;\nclass CTCVillageMember','class CThingBuilding : public CThing { };\nclass CTCVillage;\nclass CTCVillageMember',1); t.t=s; t.w('c')
