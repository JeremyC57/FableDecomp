import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_IPTR_2/x')
from conv import *
t=T('00967650'); t.dropstruct('struct CIntelligentPointerThing'); BL='CIntelligentPointer<CThingBuilding>'
t.R('class CBaseObject;\nFABLE_FORCEINLINE','class CThingBuilding : public CThing { };\nFABLE_FORCEINLINE').R('IS_THING_ALIVE(const CIntelligentPointerThing& p)','IS_THING_ALIVE(const '+BL+'& p)')
t.R('            (*(CIntelligentPointerThing*)&PPub) = CIntelligentPointerThing(((CThing*)((CThingAICreature*)GetCreature(this))->PWorkplace.GetPItem()));',
'''        {
            %s pointer;
            pointer.Set((CThingBuilding*)((CThing*)((CThingAICreature*)GetCreature(this))->PWorkplace.GetPItem()));
            PPub.Set(pointer.Get());
        }'''%BL)
t.R('(*(CIntelligentPointerThing*)&PPub)','PPub',2).w('a')
