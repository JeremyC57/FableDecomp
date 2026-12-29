// Links the row object: std::_Destroy runs the virtual destructor of every 0x48-byte element of the range, in order.
#include <stdio.h>
#include <string.h>
static int g_count; static const void* g_seen[8];
class CBlurredAttitudesDef { public: virtual ~CBlurredAttitudesDef(); unsigned long body[17]; };
CBlurredAttitudesDef::~CBlurredAttitudesDef() { g_seen[g_count++ & 7] = this; }

void operator delete(void*) { g_count += 100; }
namespace std { template<class I> void __fastcall _Destroy(I first, I last); }
#define CHECK(x) if (!(x)) { printf("0067b7b0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static CBlurredAttitudesDef elements[4];
    CHECK(sizeof elements[0] == 0x48)
    std::_Destroy(elements + 2, elements + 2);
    CHECK(g_count == 0)
    std::_Destroy(elements, elements + 3);
    CHECK(g_count == 3 && g_seen[0] == elements && g_seen[1] == elements + 1 && g_seen[2] == elements + 2)
    g_count = 0;
    printf("0067b7b0_TEST PASS\n");
    return 0;
}
