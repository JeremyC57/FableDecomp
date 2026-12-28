// CTCInventoryClothing::AddClothingMenuEntry(EClothingSuitPart, NUISystem::CComponent*) -- note the menu entry of a suit part
// Leaf: ?AddClothingMenuEntry@CTCInventoryClothing@@QAEXW4EClothingSuitPart@@PAVCComponent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B4771. Name: FableWin.pdb and Ego_r.pdb.
// Callee: the push_back 0x005BBA5B of the vector. Layout: ClothingMenuEntries +0x134.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryClothing.h"
void CTCInventoryClothing::AddClothingMenuEntry(EClothingSuitPart part, NUISystem::CComponent* entry)
{
    ClothingMenuEntries.push_back(std::make_pair(part, entry));
}
