// CQuestManager::OnQuestStartScreenDisplayed(const CCharString& questName) -- record a quest as between its start and end screens (once), counting it; false when it was already listed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B2FE0, length 114 bytes (`ret 4`, bool).
// Layout (retail CQuestManager: STLport lists are one word, vectors three): BetweenStartAndEndScreenQuests
// (vector<CCharString>) +0x4c (PDB +0x6c), NumberOfQuestsBetweenStartAndFinishScreens +0x98 (PDB +0xf4).
// Callees: STLport __find(first, last, const CCharString&, const random_access_iterator_tag&) @ 0x004B8E40 (`__fastcall`),
// Compare(const char*, const char*) @ 0x00411570 (`__fastcall`, called from the inlined CCharString operator==),
// CCharString::CCharString(const CCharString&) @ 0x0099EC30 (push_back's in-place copy),
// vector<CCharString>::_M_insert_overflow(pos, const T&, __false_type, n, atend) @ 0x00433530.
// Shape: find() == end() on the member vector directly (no reference local), end() loaded once (ebx); push_back inlined
// with the null-tested placement copy. The STLport __find instantiation is defined in this TU (noinline, /Gr, real
// four-way unrolled body + remainder switch over the inlined CCharString operator==, value and tag by const reference)
// as retail compiled it in the caller's TU; with the body visible VC7.1 schedules `lea esi,[edi+4Ch]` between the tag
// and key pushes as retail. Compare 0x00411570 is the landed body.
// Name fix (NF212, 2026-11-21, q6332 / q6341): the header-less CStringVector / __false_type stand-ins move onto the shared STLport
//   vector (stlport/fable_containers.h, overflow declaration-only as at HEAD), so push_back's growth call binds the protected IAE
//   vector<CCharString>::_M_insert_overflow of the owner row 0x00433530. The CCharString / CQuestManager local models are HEAD
//   debt, unchanged (engine/CQuestManager.h port queued: its __find 0x004B8E40 / Compare 0x00411570 same-TU bodies and the
//   inlined operator== shape need the header CCharString first). Leaf line completed to the mangled self symbol (same symbol).
// Leaf: ?OnQuestStartScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CQUESTMANAGER_STARTSCREEN
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CQuestManager.h"

bool CQuestManager::OnQuestStartScreenDisplayed(const CCharString& questName)
{
    if (std::find(BetweenStartAndEndScreenQuests.begin(), BetweenStartAndEndScreenQuests.end(), questName) == BetweenStartAndEndScreenQuests.end()) {
        ++NumberOfQuestsBetweenStartAndFinishScreens;
        BetweenStartAndEndScreenQuests.push_back(questName);
        return true;
    }
    return false;
}
