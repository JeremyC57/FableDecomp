// Reconstruction of ?IsRunnable@CAIStateGroup_ThrowLogsOnFire@@UAE_NXZ @ 0x00917110
// Leaf: ?IsRunnable@CAIStateGroup_ThrowLogsOnFire@@UAE_NXZ
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8; T3 nf324 own-port line of this address): was
//   ?CAIStateGroup_ThrowLogsOnFire_IsRunnable@@YI_NPAUCAIStateGroup_IdleAtHome@@@Z, a free-function stand-in; the PDB spelling (Ego_r + FableWin)
//   at retail vftable 0x012899C4 slot 11 = 0x00917110. R522-7: the class is polymorphic, so it comes from engine/CAIStateGroup_ThrowLogsOnFire.h's
//   new add-only opt-in FABLE_RETAIL_CAISTATEGROUP_THROWLOGSONFIRE_VIRTUAL_MODEL (on engine/CAIStateGroup_MoveGoodsBase.h's retail branch), not a
//   local class. The member form (thiscall) calls the two landed private helpers by their PDB spellings
//   ?GetPNearestFreeLogPile@CAIStateGroup_ThrowLogsOnFire@@ABEPAVCThingObject@@XZ (0x00917050) and ?GetPNearestBonfire@...@@ABEPAVCThingObject@@XZ
//   (0x009170B0), which the stand-in called as subA / subB (their reloc_bindings lines go: TABLE_CHANGES.tsv).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#define FABLE_RETAIL_CAISTATEGROUP_THROWLOGSONFIRE_VIRTUAL_MODEL
class CThing; enum EMovementType;   // forward declarations the base header's _FILTER branch names (MS forward enum)
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/CAIStateGroup_ThrowLogsOnFire.h"
bool CAIStateGroup_ThrowLogsOnFire::IsRunnable()
{
    if (GetPNearestFreeLogPile() != 0 && GetPNearestBonfire() != 0)
        return true;
    return false;
}
