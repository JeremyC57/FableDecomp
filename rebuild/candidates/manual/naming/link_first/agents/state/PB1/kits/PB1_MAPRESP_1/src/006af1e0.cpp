// CMessageEventFilter_IsTargettedAtThing::operator()(const CMessageEvent&) const -- true when the event's target UID equals the filter's thing UID
// Leaf: ??RCMessageEventFilter_IsTargettedAtThing@@QBE_NABVCMessageEvent@@@Z
// Name fix (PB1, kit PB1_MAPRESP_1): self respelt from the made-up ??RCMessageEventFilter_IsOriginatedByThing@@QAE_NPAVCMessageEvent@@@Z to
//   the Ego_r.pdb / FableWin.pdb spelling the symbol map gives here (tier P1/P2) and the landed callers 0x008D46D0, 0x00911240 and
//   0x0091A5B0 already bind. Ego_r.pdb's CMessageEvent layout puts TargetUID (ulong64) at +0x28, the two words this compares, which
//   confirms the target filter (the old model called them originator fields; OriginatorUID is +0x20).
// Retail: compares the event's +0x28 / +0x2C words with the filter's two words (low word first, short-circuit).
// Shared header: engine/CMessageEventFilters.h's CMessageEventFilter_IsTargettedAtThing (both PDB complete types: unary_function base,
//   UID as unsigned __int64) with operator() declared out of line (FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29); the row defines it.
//   `event.TargetUID == UID` keeps retail's operand order (the event's word is loaded first); the 64-bit compare emits the two short-circuit
//   word compares.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_MINION_SINGLE_TARGET_PREDICATE_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"

bool CMessageEventFilter_IsTargettedAtThing::operator()(const CMessageEvent& event) const
{
    return event.TargetUID == UID;
}
