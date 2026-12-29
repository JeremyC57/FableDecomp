// Links the row object: CThingFilter_IsLyingDown hands the thing to NCreatureMode::IsLyingDown and gives its answer back.
#include <stdio.h>
#include <string.h>
class CThing;
namespace NCreatureMode { bool __fastcall IsLyingDown(const CThing&); }
static const CThing* g_thing; static int g_calls; static bool g_answer;
bool __fastcall NCreatureMode::IsLyingDown(const CThing& thing) { ++g_calls; g_thing = &thing; return g_answer; }
class CThingFilter_IsLyingDown { public: bool operator()(const CThing&) const; };
#define CHECK(x) if (!(x)) { printf("006a7400_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CThingFilter_IsLyingDown filter;
    const CThing* thing = (const CThing*)0x01234560;
    g_answer = true;
    CHECK(filter(*thing) && g_calls == 1 && g_thing == thing)
    g_answer = false;
    CHECK(!filter(*(const CThing*)0x02345670) && g_calls == 2 && g_thing == (const CThing*)0x02345670)
    printf("THUNK_FORWARD_OK\n");
    return 0;
}
