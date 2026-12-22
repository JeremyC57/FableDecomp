#include <stdio.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL
#include "engine/CHeroLogBook.h"

static int          g_dtorCount = 0;
static CCharString* g_lastThis  = 0;

CCharString::~CCharString()
{
    ++g_dtorCount;
    g_lastThis = this;
}

// Target under test -- declared with source_cpp's exact __fastcall signature,
// NOT redefined (resolved from source.obj by the fallback link).

int main(void)
{
    // Raw storage so the array elements are NOT auto-destroyed by C++ scope exit
    // (destruction is invoked explicitly through the routine under test).
    static char buf[3 * sizeof(CHeroLogBook::CQuestObjectiveDesc)];
    CHeroLogBook::CQuestObjectiveDesc* a = (CHeroLogBook::CQuestObjectiveDesc*)buf;
    int i;
    for (i = 0; i < 3; ++i) {
        a[i].SubObjectiveID = i;
        *(void**)&a[i].TextDescription = 0;
        a[i].QuestObjectiveCompleted = false;
    }

    // Empty range: entry guard (_First == _Last) -> nothing destroyed.
    g_dtorCount = 0;
    g_lastThis  = 0;
    std::_Destroy(&a[1], &a[1]);
    int emptyOk = (g_dtorCount == 0 && g_lastThis == 0);

    // Full range: three sub-objects destroyed, last `this` == &a[2].TextDescription,
    // which also proves the +4 sub-object offset and 12-byte stride.
    g_dtorCount = 0;
    g_lastThis  = 0;
    std::_Destroy(&a[0], &a[3]);
    CCharString* expLast = &a[2].TextDescription;

    if (emptyOk && g_dtorCount == 3 && g_lastThis == expLast)
        printf("DESTROY_RANGE_CSPEECHFRAME_TEST PASS\n");
    else
        printf("FAIL empty=%d count=%d last=%p exp=%p\n",
               emptyOk, g_dtorCount, (void*)g_lastThis, (void*)expLast);
    return 0;
}