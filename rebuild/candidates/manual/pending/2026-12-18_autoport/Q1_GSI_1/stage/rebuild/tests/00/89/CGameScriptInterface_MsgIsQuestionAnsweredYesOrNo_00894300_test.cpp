// Behaviour test for 0x00894300 CGameScriptInterface::MsgIsQuestionAnsweredYesOrNo() const (linked): links the row object (the member is
// declared by engine/CGameScriptInterface.h, not defined here) and defines its callees under the row's PDB spellings (Ego_r.pdb /
// FableWin.pdb): the protected frame getters GetMinWorldFrameForMessages 0x006E7510 / GetMaxWorldFrameForMessages 0x006E7530 and
// CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> > 0x008ABED0.
// The row reads World at this+4 and the message event manager at World+0x60 (engine/CWorld.h), so the fakes are raw buffers; the bound
// filter is two pointers (CFilter_Bind2 F1 / F2), the type filter one long, the frame filter MinFrame / MaxFrame.
// Checks: the filter carries MESSAGE_EVENT_CONVERSATION_ANSWER_YES_OR_NO (16) and the [min, max] frame window; ExtraData 1 / 0 / 2 map to
// 1 / 0 / 2, any other value or no message to -1. PLAN7 Q1 (2026-12-18, kit Q1_GSI_1): rewritten for the PDB spellings.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
#include <cstdio>

typedef CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_OccuredBetween> CAnswerFilter;

static char g_gsi[0x400], g_world[0x400], g_manager[0x40], g_messageStorage[0x100];
static CMessageEvent* const g_message = reinterpret_cast<CMessageEvent*>(g_messageStorage);
static const CMessageEvent* g_result = 0;
static int g_min = 0, g_max = 0, g_finds = 0, g_bad = 0;
static char g_order[4]; static int g_orderCount = 0;
static void Note(char c) { if (g_orderCount < 4) g_order[g_orderCount++] = c; }

long CGameScriptInterface::GetMinWorldFrameForMessages() const { ++g_min; Note('a'); if ((const void*)this != g_gsi) ++g_bad; return 1200; }
long CGameScriptInterface::GetMaxWorldFrameForMessages() const { ++g_max; Note('b'); if ((const void*)this != g_gsi) ++g_bad; return 1234; }
template <> const CMessageEvent* CMessageEventManager::FindMostRecentMessage<CAnswerFilter>(const CAnswerFilter& filter) const
{
    ++g_finds; Note('f');
    if ((const void*)this != g_manager) ++g_bad;
    const long* const* parts = reinterpret_cast<const long* const*>(&filter);   // F1 -> {Type}, F2 -> {MinFrame, MaxFrame}
    if (parts[0][0] != 16 || parts[1][0] != 1200 || parts[1][1] != 1234) ++g_bad;
    return g_result;
}

static long Run(bool found, long answer)
{
    g_message->ExtraData = answer; g_result = found ? g_message : 0; g_orderCount = 0;
    const CGameScriptInterface* gsi = reinterpret_cast<const CGameScriptInterface*>(g_gsi);
    return gsi->CGameScriptInterface::MsgIsQuestionAnsweredYesOrNo();
}

int main()
{
    *reinterpret_cast<void**>(g_gsi + 4) = g_world;
    *reinterpret_cast<void**>(g_world + 0x60) = g_manager;
    int fail = 0;
    if (Run(true, 1) != 1) { std::printf("FAIL yes\n"); ++fail; }
    if (g_orderCount != 3 || g_order[0] != 'a' || g_order[1] != 'b' || g_order[2] != 'f') { std::printf("FAIL call order\n"); ++fail; }
    if (Run(true, 0) != 0) { std::printf("FAIL no\n"); ++fail; }
    if (Run(true, 2) != 2) { std::printf("FAIL two\n"); ++fail; }
    if (Run(true, 3) != -1 || Run(true, -1) != -1 || Run(true, 7) != -1) { std::printf("FAIL other\n"); ++fail; }
    if (Run(false, 1) != -1) { std::printf("FAIL none\n"); ++fail; }
    if (g_min != 7 || g_max != 7 || g_finds != 7) { std::printf("FAIL call counts\n"); ++fail; }
    if (g_bad) { std::printf("FAIL argument check (%d)\n", g_bad); ++fail; }
    if (fail) return 1;
    std::printf("FSE2_00894300_TEST PASS\n");
    return 0;
}
