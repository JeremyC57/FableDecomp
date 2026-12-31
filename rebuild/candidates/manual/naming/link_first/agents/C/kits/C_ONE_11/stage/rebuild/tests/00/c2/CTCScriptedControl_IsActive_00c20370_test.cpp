// Behaviour test for 0x00C20370: operator==(const CSoundPosition&, const CSoundPosition&), linked with the row's object.
// The coordinates are compared only when the two flags are equal; the result is the one of C3DVector::operator==.
#include <cstdio>
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_C3DVECTOR_OPERATOR_EQ_BOOL_ONE
#include "libpk/CSoundPosition.h"

CSoundPosition::CSoundPosition() {}

static bool g_compareResult = false;
static int g_compareCalls = 0;
static const C3DVector* g_first;
static const C3DVector* g_second;

bool __fastcall C3DVector::operator==(const C3DVector& other) const
{
    ++g_compareCalls;
    g_first = this;
    g_second = &other;
    return g_compareResult;
}

int __fastcall operator==(const CSoundPosition& first, const CSoundPosition& second);

int main()
{
    CSoundPosition a, b;
    a.Relative = true;
    b.Relative = false;

    // the flags differ: 0, the coordinates are not compared
    g_compareResult = true; g_compareCalls = 0;
    int r1 = a == b;
    int calls1 = g_compareCalls;

    // the flags are equal, the coordinates are not: 0
    b.Relative = true;
    g_compareResult = false; g_compareCalls = 0;
    int r2 = a == b;
    int calls2 = g_compareCalls;

    // both are equal: 1
    g_compareResult = true; g_compareCalls = 0;
    int r3 = a == b;
    int calls3 = g_compareCalls;
    bool places = g_first == &a.Position && g_second == &b.Position;

    if (r1 == 0 && calls1 == 0 && r2 == 0 && calls2 == 1 && r3 == 1 && calls3 == 1 && places) {
        printf("ISACTIVE_OK\n");
        return 0;
    }
    printf("ISACTIVE_FAIL r1=%d c1=%d r2=%d c2=%d r3=%d c3=%d places=%d\n", r1, calls1, r2, calls2, r3, calls3, places);
    return 1;
}
