// operator==(const CIntelligentPointer<CThingTrackNode>& first, const CIntelligentPointer<CThingTrackNode>& second) -- the two pointers' items are equal
// Leaf: ??$?8VCThingTrackNode@@@@YI_NABV?$CIntelligentPointer@VCThingTrackNode@@@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065D6DB, 30 bytes, __fastcall (ecx = first, edx = second): CBaseIntelligentPointer::GetPItem 0x00A01B50 on
//   each, then `sub ; neg ; sbb ; inc` to a bool.
// Identity (LF21; was the stand-in free function ?thingbuilding_ip_equal@@YI_NPAUCIntelligentPointer@@0@Z, shared by nine rows): Ego_r.pdb + FableWin.pdb ??$?8VCThingTrackNode@@@@YI_NABV?$CIntelligentPointer@VCThingTrackNode@@@@0@Z.
//   Ten byte-identical bodies (0x0065D655 .. 0x007C2880) differ only in their element type, so each address takes its name from its caller:
//   the landed list<CIntelligentPointer<CThingTrackNode> >::remove 0x0065DF94 (call 0x0065DFAF) binds this exact spelling here (curbind,
//   current sha). Symbol map: OPEN.
// Shape: engine/CIntelligentPointer.h's CIntelligentPointer<T> == CIntelligentPointer<T> (the FableWin02179d3e body, under its existing opt-in
//   FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST; this unit uses only that operator), explicitly instantiated.
// Size mode: 0x0065D6DB is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "rebuild_abi.h"
class CThingTrackNode;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#include "engine/CIntelligentPointer.h"
template bool FABLE_FASTCALL operator==(const CIntelligentPointer<CThingTrackNode>& first, const CIntelligentPointer<CThingTrackNode>& second);
