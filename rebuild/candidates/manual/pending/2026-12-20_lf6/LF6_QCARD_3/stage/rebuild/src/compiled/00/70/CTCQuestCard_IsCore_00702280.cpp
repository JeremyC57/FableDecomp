// CTCQuestCard::IsCore() const -- a quest card is core when it is no feat card (FeatIndex <= -1) and its def's IsCore flag is set
// Leaf: ?IsCore@CTCQuestCard@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00702280, thiscall `ret` (FeatIndex +0x14, PDef +0x0C, CQuestCardDef::IsCore +0x58).
// Name evidence: Ego_r.pdb 0x00723DA0 + FableWin.pdb 0x025546A0 ?IsCore@CTCQuestCard@@QBE_NXZ; Ego_r order IsCore / IsExclusive / IsOptional /
//   IsVignette = retail 0x00702280 / 0x007022A0 / 0x007022C0 / 0x007022E0. Eight landed rows call ?IsCore@CTCQuestCard@@QBE_NXZ at this
//   address. Was the made-up free `?CTCQuestCard_IsCore@@YI_NPAVCTCQuestCard@@@Z` over a local view (lead from LF5, 2026-12-20).
// Home form (owner rule 3, pick-any home): IsOptional 0x007022C0 emits its own pick-any copy of IsCore (its inline body, which retail
//   expands there), so this row is the inline member's pick-any COMDAT, emitted by the address-taking scaffolding helper below (the r16 /
//   0x008C3510 form, as LF4_PICKANY_2); the 0x007022C0 copy is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#include "engine/CTCQuestCard.h"

inline bool CTCQuestCard::IsCore() const
{
    if (FeatIndex <= -1) {
        if (PDef->IsCore)
            return true;
    }
    return false;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its caller's copy; never called; r16's form)
typedef bool (CTCQuestCard::*IsCorePtr)() const;
IsCorePtr AddressOfIsCore() { return &CTCQuestCard::IsCore; }
}
