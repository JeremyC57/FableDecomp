// behaviour test for 0x00471832: CAnimationSet::operator= hands the animation vector to its assignment (0x00471865) once, then copies the dirty flag and the
// four defaults, leaves the compare byte and the padding alone and returns the object
#define FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL
#include "engine/CAnimationSet.h"
#include <cstdio>
#include <string.h>

namespace std {
template <class T1, class T2> struct pair;
template <class T> class allocator;
template <class T, class A> class vector;
template <> class vector<pair<unsigned long, CAnimationEntry>, allocator<pair<unsigned long, CAnimationEntry> > > { public: vector& operator=(const vector& x); };   // the callee 0x00471865
}
typedef std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry> > > CEntryVector;
static int g_calls = 0;
static const void* g_this = 0;
static const void* g_right = 0;
CEntryVector& CEntryVector::operator=(const CEntryVector& right) { ++g_calls; g_this = this; g_right = &right; return *this; }

int main()
{
    CAnimationSet a, b;
    memset(&a, 0x11, sizeof a);
    memset(&b, 0x22, sizeof b);
    b.Anims[0xd] = 1; b.DefaultFlags = 3; b.DefaultTransitionTime = 4; b.DefaultDelay = 5; b.DefaultGroup[0] = 6;
    CAnimationSet& r = (a = b);
    int ok = &r == &a && g_calls == 1 && g_this == a.Anims && g_right == b.Anims && a.Anims[0xd] == 1 && a.Anims[0] == 0x11 && a.Anims[0xb] == 0x11
        && a.Anims[0xc] == 0x11 && a.Anims[0xe] == 0x11 && a.DefaultFlags == 3 && a.DefaultTransitionTime == 4 && a.DefaultDelay == 5
        && a.DefaultGroup[0] == 6 && a.DefaultGroup[3] == 0x22 && b.DefaultFlags == 3;
    std::printf(ok ? "00471832_TEST PASS\n" : "00471832_TEST FAIL\n");
    return !ok;
}
