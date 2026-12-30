from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
D='#define FABLE_RETAIL_'
e('00968230',('#include "engine/CThingAICreature.h"\n','#include "engine/CThingAICreature.h"\n#include "engine/CThingObject.h"\n#include "engine/CThingBuilding.h"\n'))
e('00984b40',('const CThing& creature = GetCreature();','const CThing* creature = PBrain->Creature;'),('creature.GetPos()','creature->GetPos()'))
e('00995eb0',('''void CDataOutputStream::Write(const''','''inline const void* PeekArrayData(const CArray<char>& data)
{
    return data.size() != 0 ? (const void*)data.begin() : (const void*)&data;
}

void CDataOutputStream::Write(const'''),('data.GetAsCArray()','PeekArrayData(data)'))
