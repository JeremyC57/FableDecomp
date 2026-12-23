// Leaf: ?OnQuestFinishScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z
// CQuestManager::OnQuestFinishScreenDisplayed(const CCharString&) -- if the quest is waiting between its start and finish screens, drop it from that list (decrementing the positive waiting count) and report true
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B0160, length 75 bytes.
// Callees: the SGI __find for CCharString ranges @ 0x004B8E40 (`__fastcall`; manifest "VectorFind"),
// vector<CCharString>::erase(iterator) @ 0x004B8770 (manifest "vector_pop_back_shift").
// Identity: FableWin.pdb ?OnQuestFinishScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z.
// Layout (retail): BetweenStartAndEndScreenQuests (vector<CCharString>) at +0x4c (PDB +0x6c),
// NumberOfQuestsBetweenStartAndFinishScreens at +0x98 (PDB +0xf4).
// Shape: `last` is read once into a local (edi) and compared after the call; the vector's address is a named
// pointer (ebx: `lea ebx,[esi+4Ch]`) declared after it (callee-saved registers go in reverse declaration order);
// the found path is the `if` body so the `return false` tail sits at the end; the empty iterator-category tag is a const-reference temporary that VC homes
// in the quest argument's slot once its value is in ecx (`lea eax,[esp+10h]`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CQUESTMANAGER_FINISHSCREEN
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CQuestManager.h"

bool CQuestManager::OnQuestFinishScreenDisplayed(const CCharString& questName)
{
    std::vector<CCharString>::iterator it = std::find(BetweenStartAndEndScreenQuests.begin(), BetweenStartAndEndScreenQuests.end(), questName);
    if (it != BetweenStartAndEndScreenQuests.end()) {
        if (NumberOfQuestsBetweenStartAndFinishScreens > 0)
            --NumberOfQuestsBetweenStartAndFinishScreens;
        BetweenStartAndEndScreenQuests.erase(it);
        return true;
    }
    return false;
}
