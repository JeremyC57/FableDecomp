// std::for_each(std::list<CClass*>::const_iterator first, std::list<CClass*>::const_iterator last, CFillListIfPlayerStart f) -- append every holy site of the list that is a player start to f.Sites; returns f
// Leaf: ??$for_each@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@VCFillListIfPlayerStart@@@std@@YI?AVCFillListIfPlayerStart@@U?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@0@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D5C0, 122 bytes, /Gr `__fastcall` with the hidden result pointer in ecx and
//   first, last, f on the stack (`ret 0Ch`).
// Name: FableWin.pdb 0x01AD7960 and Ego_r.pdb 0x00496560 (the for_each of the player unit). Caller: CPlayer::LocateCharacterStartHolySite
//   0x00488B20 (the list at +0x8C of ThingManager+4). Was named by behaviour (CopyFlaggedThings).
// Callee: vector<CThingHolySite*>::_M_insert_overflow 0x0048D0D0. The +0xD4 bool is CThingHolySite::IsPlayerStart.
// Shape: the overflow body is visible but out of line, so VC7.1 knows that the empty tag is never read and homes it over the dead argument slot.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART
#include "fable_string.h"
#include "engine/CClass.h"
#include "engine/CFillListIfPlayerStart.h"
#include "stlport/fable_algorithm.h"
template CFillListIfPlayerStart __fastcall std::for_each<std::list<CClass*>::const_iterator, CFillListIfPlayerStart>(std::list<CClass*>::const_iterator, std::list<CClass*>::const_iterator, CFillListIfPlayerStart);
