// CTCHeroStats::GetWivesInMarriageState(std::list<const CThingAICreature*>& wives, EMarriageState state) const -- collects the living wives whose marriage is in the given state (0 = any)
// Leaf: ?GetWivesInMarriageState@CTCHeroStats@@QBEXAAV?$list@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@W4EMarriageState@@@Z
// Name: Ego_r.pdb 0x0056E195 and FableWin.pdb.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AE53, 97 bytes; frame-pointer size TU (`#pragma optimize("y", off)` + `optimize("s", on)`).
// Callees: _List_base<const CThingAICreature*>::clear 0x0057F5E1, CTCBase::GetThingManager 0x00686AF0, CThingManager::PeekPThingWithUID 0x0051ED60,
//   list<const CThingAICreature*>::push_back 0x005805C9.
// Shape: the marriage list is walked from the head at +0x1D8 (head in edi, node in esi); a zero state matches every marriage (`test eax,eax ; je`); the
//   wife is looked up by UID and kept when it is non-null and a creature; the cast's temporary is what lands in [ebp-4] after the tests.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_WIVES
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_CHEROMARRIAGEINFO_STATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#include <new>
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CHeroMarriageInfo.h"
#include "engine/CTCHeroStats.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

void CTCHeroStats::GetWivesInMarriageState(std::list<const CThingAICreature*>& wives, EMarriageState state) const
{
    wives.clear();
    const std::list<CHeroMarriageInfo>::const_iterator end = Marriages.end();
    for (std::list<CHeroMarriageInfo>::const_iterator it = Marriages.begin(); it != end; ++it) {
        if (state == 0 || it->State == state) {
            const CThing* wife = GetThingManager().PeekPThingWithUID(it->WifeUID);
            if (wife && wife->GetType() == 1)
                wives.push_back((const CThingAICreature*)wife);
        }
    }
}
