// Leaf: ?Draw@CTCInventoryBase@NInventory@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z
// NInventory::CTCInventoryBase::Draw(const CEnginePrimitivePrepareInfo&, bool) -- empty in retail.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC4D8, 3 bytes: `ret 8`.
// Name (CX1, link-first group 1): Ego_r.pdb 0x0061F360 + FableWin.pdb 0x02369195; the retail run GetBuildingThing 0x005BC4C4, SetBuildingThing
//   0x005BC4CB, this row, (GetCanItemBeUsed 0x005BC4DB,) SetCanItemBeUsed 0x005BC4DF is the Ego_r run 0x0061F34A .. 0x0061F367 (two empty
//   sound members between them in Ego_r have no retail body). The one caller, CTCInventoryQuests::DrawPreparePrimitivesForRendering
//   0x0061B3C0, passes its prepare info and the information-screen flag.
// Size mode: 0x005BC4D8 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_DRAW
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::Draw(const CEnginePrimitivePrepareInfo& info, bool is_information_screen)
{
}
