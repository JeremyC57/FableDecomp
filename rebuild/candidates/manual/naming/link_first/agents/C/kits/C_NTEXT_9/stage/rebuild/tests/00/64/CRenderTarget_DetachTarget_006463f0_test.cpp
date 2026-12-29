// Links the row object: CDrawQuestInfo::OracleSymbolPopFront drops the first of the symbols (+0x40) when the list is not empty.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
static int g_calls; static const void* g_this;
template <> void std::list<long>::pop_front() { ++g_calls; g_this = this; }
void (std::list<long>::*g_keep)() = &std::list<long>::pop_front;     // keeps the definition in this object
namespace NPlayerGui { class CDrawQuestInfo { public: void OracleSymbolPopFront(); }; }
#define CHECK(x) if (!(x)) { printf("006463f0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long info[20], head[4], node[4];
    memset(info, 0, sizeof info);
    head[0] = head[1] = (unsigned long)head; head[2] = 0; info[16] = (unsigned long)head;
    ((NPlayerGui::CDrawQuestInfo*)info)->OracleSymbolPopFront();
    CHECK(g_calls == 0)
    head[0] = head[1] = (unsigned long)node; node[0] = node[1] = (unsigned long)head; node[2] = 7;
    ((NPlayerGui::CDrawQuestInfo*)info)->OracleSymbolPopFront();
    CHECK(g_calls == 1 && g_this == &info[16])
    printf("006463f0_TEST PASS\n");
    return 0;
}
