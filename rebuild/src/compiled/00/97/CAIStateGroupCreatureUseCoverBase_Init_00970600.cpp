// CAIStateGroup_CreatureUseCoverBase::Init() -- clear the timing-critical flag, the failed-to-find-cover flag and the failed time
// Leaf: ?Init@CAIStateGroup_CreatureUseCoverBase@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00970600, 12 bytes, `ret` (one `xor eax,eax` shared by the three stores).
// NF559 (2026-11-30, NF554-1 slot-named row, slot 14 of vftable 0x0128D31C): onto engine/CAIStateGroup_CreatureUseCoverBase.h
//   (FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL declares the protected virtual Init, slot 14) as the landed sibling
//   0x00902F9A; Ego_r.pdb / FableWin.pdb ?Init@CAIStateGroup_CreatureUseCoverBase@@MAEXXZ. Second check (NF542-2, leaf): the Ego_r twin
//   0x009953D0 is the same three stores (byte +0x1e, byte +0x38, dword +0x3c: Ego_r's 16-byte vector shifts the last two by 4), `ret`;
//   slot neighbours with a different N that also match: slot 1 Initialise 0x009705D0 (`ret 14h`), slot 23 GetCoverThingList 0x00970DF0 (`ret 4`).
//   Was the row-local __fastcall ?Init@CAIStateGroup_CreatureUseCoverBase@@QAIXPAX@Z with a dummy edx parameter.
// Members (PDB): TimingCritical +0x1e, FailedToFindCover +0x34, FailedTime +0x38.
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"

void CAIStateGroup_CreatureUseCoverBase::Init()
{
    TimingCritical = false;
    FailedToFindCover = false;
    FailedTime = 0;
}
