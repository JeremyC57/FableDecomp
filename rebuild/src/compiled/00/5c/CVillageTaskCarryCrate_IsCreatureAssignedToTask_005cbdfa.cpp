// operator==<CThing>(const CBaseObject* item, const CIntelligentPointer<CThing>& pointer) -- the free comparison with the raw item first:
//   item == pointer.GetPItem()
// Leaf: ??$?8VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CBDFA, 21 bytes: `push esi ; mov esi,ecx ; mov ecx,edx ; call 0x00A01B50 ; xor ecx,ecx ;
//   cmp esi,eax ; sete cl ; mov al,cl ; pop esi ; ret`. Callers: CTCInventoryWeapons::OnItemReturnedToInventory 0x005C2E82 (`mov ecx,<thing> ;
//   lea edx,<pointer>`, twice) and CAIStateGroup_OpinionReactionRoot::IsRunnable 0x0095EF80.
// Respell (agent DEF39, 2026-12-07, F38-2): was the extern "C" stand-in @Is_94b330@8 (manifest label CVillageTaskCarryCrate::
//   IsCreatureAssignedToTask, propagated). Name: FableWin.pdb (one PDB) ??$?8VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z,
//   the `==` twin of the landed operator!=<CThing> 0x005CBDD2 (FableWin ??$?9VCThing@@@@YI_NPBVCBaseObject@@...) right before it, and the
//   same body as the landed operator==<CThingPlayerCreature> 0x00933250 (engine/CIntelligentPointer.h _EQUAL_RAW_ITEM_FIRST_BODY).
// Size mode: 0x005CBDFA is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "rebuild_abi.h"
class CBaseObject;
class CThing;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#include "engine/CIntelligentPointer.h"
template bool FABLE_FASTCALL operator==(const CBaseObject* item, const CIntelligentPointer<CThing>& pointer);
