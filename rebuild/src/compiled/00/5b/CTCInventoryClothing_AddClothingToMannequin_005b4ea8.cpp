// CTCInventoryClothing::AddClothingToMannequin(long item) -- dresses the mannequin of the inventory screen in a clothing item
// Leaf: ?AddClothingToMannequin@CTCInventoryClothing@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B4EA8, 18 bytes, `ret 4`; size-optimised unit (`optimize("s", on)`).
// Callee: CTCInventoryClothing::AddClothingToThing(long, CThing*) 0x005B43A2. PMannequin stands at +0x158.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_ADDCLOTHINGTOTHING
#include "engine/CTCInventoryClothing.h"
#pragma optimize("s", on)

void CTCInventoryClothing::AddClothingToMannequin(long item)
{
    AddClothingToThing(item, PMannequin);
}
