// CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase()
// Leaf: ??1CAIStateGroup_CreatureUseCoverBase@@MAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00902F71, length 33 bytes. The destructor is written and protected in Ego_r.pdb and FableWin.pdb.
// Callees: ~vector 0x004406D0 of CoverList (+0x28), ~CBaseIntelligentPointer 0x00A01C10 of PCoverThing (+0x1F), then ~CAIStateGroup_EnemyCreatureBase 0x008FD769 (jump).
// Class (account C, 2026-12-27): on engine/CAIStateGroup_CreatureUseCoverBase.h, so class table 0x0128D31C has all 24 slots of Fable.exe. The size option ends behind
//   the function, because the vector's destructor 0x004406D0, which this object writes too, has 50 bytes in Fable.exe and was built for speed.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_MEMBERS
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"

#pragma optimize("s",on)
CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase()
{
}
#pragma optimize("",on)
