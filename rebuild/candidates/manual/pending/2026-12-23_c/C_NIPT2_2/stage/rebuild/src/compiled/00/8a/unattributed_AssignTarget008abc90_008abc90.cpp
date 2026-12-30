// CTCTargetingPlayer::SetPTargetOnlyThing(CThing*) -- sets PTargetOnlyThing (+0xec) to the target through a temporary CIntelligentPointer<CThing>
// Leaf: ?SetPTargetOnlyThing@CTCTargetingPlayer@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ABC90, oracle length 74 bytes.
// Form: an inline member, tc_targeting_player.hpp line 68 (line records of FableWin.pdb).
// The temporary (class table 0x01238C6C) is made with the inlined constructor (base constructor 0x00A01B10, SetPItem 0x00A01B90), its item is
// read back with GetPItem 0x00A01B50 into the member, and it is destroyed with 0x00A01C10.
// Name and signature: Ego_r.pdb and FableWin.pdb. The class and its member come from the shared header.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_SETPTARGETONLYTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCTargetingPlayer.h"

inline void CTCTargetingPlayer::SetPTargetOnlyThing(CThing* target)
{
    PTargetOnlyThing = target;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline member so that this object holds its copy (pick-any). Internal to this file, never called.
void (CTCTargetingPlayer::* ReferenceSetPTargetOnlyThing())(CThing*)
{
    return &CTCTargetingPlayer::SetPTargetOnlyThing;
}
}
