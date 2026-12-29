// Links the row object: CThingFilter_HasScriptSupervision: true when CThing::IsUnderScriptSupervision answers what the filter holds.
#include <stdio.h>
#include <string.h>
class CThing { public: bool IsUnderScriptSupervision() const; };
static bool g_answer; static int g_calls; static const void* g_this;
bool CThing::IsUnderScriptSupervision() const { ++g_calls; g_this = this; return g_answer; }
class CThingFilter_HasScriptSupervision { public: bool operator()(const CThing&) const; bool wanted; };
#define CHECK(x) if (!(x)) { printf("006a7530_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CThingFilter_HasScriptSupervision filter;
    const CThing* thing = (const CThing*)0x01234560;
    filter.wanted = true;  g_answer = true;  CHECK(filter(*thing) && g_this == thing)
    filter.wanted = true;  g_answer = false; CHECK(!filter(*thing))
    filter.wanted = false; g_answer = false; CHECK(filter(*thing))
    filter.wanted = false; g_answer = true;  CHECK(!filter(*(const CThing*)0x02345670) && g_calls == 4 && g_this == (void*)0x02345670)
    printf("006a7530_TEST PASS\n");
    return 0;
}
