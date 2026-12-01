// operator==(const CBaseObject* item, const CIntelligentPointer<CThingPlayerCreature>& pointer) -- the raw item equals the pointer's item
// Leaf: ??$?8VCThingPlayerCreature@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00933250, 21 bytes (__fastcall: ecx = item, edx = pointer; CBaseIntelligentPointer::GetPItem 0x00A01B50).
// Name: FableWin.pdb ??$?8VCThingPlayerCreature@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z (one PDB set).
// HP37 (F564-4): was the free stand-in Is_94b330; now engine/CIntelligentPointer.h's FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST(_BODY)
//   template, instantiated here for CThingPlayerCreature (the instance 0x00932990 calls).
#include "rebuild_abi.h"
class CBaseObject;
class CThingPlayerCreature;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#include "engine/CIntelligentPointer.h"
template bool FABLE_FASTCALL operator==(const CBaseObject* item, const CIntelligentPointer<CThingPlayerCreature>& pointer);
