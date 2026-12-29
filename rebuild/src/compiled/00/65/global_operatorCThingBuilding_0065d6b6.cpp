// operator==(const CIntelligentPointer<CThingObject>& first, const CIntelligentPointer<CThingObject>& second) -- the two pointers' items are equal
// Leaf: ??$?8VCThingObject@@@@YI_NABV?$CIntelligentPointer@VCThingObject@@@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065D6B6, 30 bytes, __fastcall (ecx = first, edx = second): CBaseIntelligentPointer::GetPItem 0x00A01B50 on
//   each, then `sub ; neg ; sbb ; inc` to a bool.
// Identity (LF21; was the stand-in free function ?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z, shared by nine rows): FableWin.pdb (one PDB) ??$?8VCThingObject@@@@YI_NABV?$CIntelligentPointer@VCThingObject@@@@0@Z.
//   Ten byte-identical bodies (0x0065D655 .. 0x007C2880) differ only in their element type, so each address takes its name from its caller:
//   the landed list<CIntelligentPointer<CThingObject> >::remove 0x0065DF0F (call 0x0065DF2A) binds this exact spelling here (curbind,
//   current sha). Symbol map: OPEN.
// Shape: engine/CIntelligentPointer.h's CIntelligentPointer<T> == CIntelligentPointer<T> (the FableWin02179d3e body, under its existing opt-in
//   FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST; this unit uses only that operator), explicitly instantiated.
// Size mode: 0x0065D6B6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "rebuild_abi.h"
class CThingObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#include "engine/CIntelligentPointer.h"
template bool FABLE_FASTCALL operator==(const CIntelligentPointer<CThingObject>& first, const CIntelligentPointer<CThingObject>& second);
