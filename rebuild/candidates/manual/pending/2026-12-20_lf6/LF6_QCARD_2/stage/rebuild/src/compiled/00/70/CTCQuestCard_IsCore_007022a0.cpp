// CTCQuestCard::IsExclusive() const -- a quest card is exclusive when it is no feat card (FeatIndex <= -1) and its def's IsExclusive flag is set
// Leaf: ?IsExclusive@CTCQuestCard@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007022A0, thiscall `ret` (FeatIndex +0x14, PDef +0x0C, CQuestCardDef::IsExclusive +0x5A).
// Name evidence: Ego_r.pdb 0x00723DC0 + FableWin.pdb 0x02554800 ?IsExclusive@CTCQuestCard@@QBE_NXZ; Ego_r order IsCore / IsExclusive /
//   IsOptional / IsVignette = retail 0x00702280 / 0x007022A0 / 0x007022C0 / 0x007022E0, and the body reads the def's IsExclusive (+0x5A,
//   engine/CQuestCardDef.h: IsCore +0x58, IsVignette +0x59, IsExclusive +0x5A). Was the made-up free `?IsCore_2@@YI_NPAUQCard@@@Z` over a
//   local QCard view (lead from LF5 via the coordinator, 2026-12-20).
// Shape: as the landed IsCore 0x00702280 / IsOptional 0x007022C0: `if (FeatIndex <= -1) { if (flag) return true; } return false;`.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_ISEXCLUSIVE
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#include "engine/CTCQuestCard.h"

bool CTCQuestCard::IsExclusive() const
{
    if (FeatIndex <= -1) {
        if (PDef->IsExclusive)
            return true;
    }
    return false;
}
