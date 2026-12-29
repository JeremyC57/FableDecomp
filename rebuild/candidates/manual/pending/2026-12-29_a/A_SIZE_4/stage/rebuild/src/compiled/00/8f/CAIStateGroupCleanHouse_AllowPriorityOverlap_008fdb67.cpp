// Leaf: ?AllowPriorityOverlap@CAIStateGroup_CleanHouse@@UAE_NXZ
// Retail: Fable.exe @ 0x008FDB67 (mov al,1 ; ret).
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8; T3 nf324 own-port line of this address): was
//   ?CAIStateGroup_CleanHouse_AllowPriorityOverlap@@YI_NXZ, a free-function stand-in; the PDB spelling (Ego_r.pdb) at retail vftable slot 4 of
//   CAIStateGroup_CleanHouse = 0x008FDB67. R522-7: the class is polymorphic, so it comes from engine/CAIStateGroup_CleanHouse.h's new add-only
//   opt-in FABLE_RETAIL_CAISTATEGROUP_CLEANHOUSE_VIRTUAL_MODEL (on the new engine/CAIStateGroup_Clean.h), not a local class.
// Size mode: 0x008FDB67 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CLEANHOUSE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_CleanHouse.h"
bool CAIStateGroup_CleanHouse::AllowPriorityOverlap()
{
    return true;
}
