// CAIStateGroup_ServeFood::InitStateGroup(const CWorld&, CThingAICreature&) -- no food carried, no seat, no serving action point.
// Leaf: ?InitStateGroup@CAIStateGroup_ServeFood@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00922FA0, 19 bytes, `ret 8` (the two reference arguments are unused).
// NF561 (2026-11-30, NF554-1 slot-named row, slot 13 of vftable 0x0128AA1C, inherited unchanged by ServeFoodAtTavern 0x0128AA7C and
//   ServeFoodAtHome 0x0128CEFC): onto engine/CAIStateGroup_ServeFood.h (FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL declares the
//   protected virtual InitStateGroup, slot 13) as the landed derived rows 0x00902CDC / 0x00902CA7; Ego_r.pdb / FableWin.pdb
//   ?InitStateGroup@CAIStateGroup_ServeFood@@MAEXABVCWorld@@AAVCThingAICreature@@@Z. Second check (NF542-2): the Ego_r twin 0x00945FD0 is the
//   same 19-byte `ret 8` body (FableWin 0x02C54C10 `ret 8`); slot 11 (0x00923070 IsRunnable, `ret`) of the same vftable is agree_pdb.
//   Members CarriedFoodItems +0x14, Seat +0x1C, ServeActionPoint +0x44 (the header's names), stored in source order.
//   Was the row-local stand-in ?InitStateGroup@CAIStateGroup_ServeFood@@QAEXHH@Z.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL
#include "engine/CAIStateGroup_ServeFood.h"

void CAIStateGroup_ServeFood::InitStateGroup(const CWorld&, CThingAICreature&)
{
    CarriedFoodItems = 0;
    Seat = -1;
    ServeActionPoint = -1;
}
