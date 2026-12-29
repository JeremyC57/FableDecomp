// Links the row object: vector<CBlurredAttitudesDef>::_M_clear destroys the elements in order and frees the block when there is one.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>

static int g_count; static const void* g_seen[8];
class CBlurredAttitudesDef { public: virtual ~CBlurredAttitudesDef(); unsigned long body[17]; };
CBlurredAttitudesDef::~CBlurredAttitudesDef() { g_seen[g_count++ & 7] = this; }

namespace std {
template<class T> class allocator;
template<class T, class A> class vector { public: void Clear() { _M_clear(); } protected: void _M_clear(); };
}
typedef std::vector<CBlurredAttitudesDef, std::allocator<CBlurredAttitudesDef> > TVector;
#define CHECK(x) if (!(x)) { printf("0067b7e0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CBlurredAttitudesDef* block = (CBlurredAttitudesDef*)malloc(3 * sizeof(CBlurredAttitudesDef));
    for (int i = 0; i < 3; ++i) new (&block[i]) CBlurredAttitudesDef;
    CBlurredAttitudesDef* words[3] = { block, block + 2, block + 3 };
    CHECK(sizeof block[0] == 0x48)
    ((TVector*)words)->Clear();
    CHECK(g_count == 2 && g_seen[0] == block && g_seen[1] == block + 1)
    words[0] = words[1] = words[2] = 0;
    ((TVector*)words)->Clear();
    CHECK(g_count == 2 && words[0] == 0)
    printf("0067b7e0_TEST PASS\n");
    return 0;
}
