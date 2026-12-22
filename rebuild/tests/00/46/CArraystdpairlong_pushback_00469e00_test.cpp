#include <stdio.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTextureReplacementDef.h"
typedef CTextureReplacementDef::CEntry Pair;
typedef std::vector<Pair> CArrayPair;
struct SWords { Pair* First; Pair* Last; Pair* End; };     // the three words of the vector
static SWords& Words(CArrayPair& v) { return *(SWords*)&v; }

// Stub definitions of the masked members so the link resolves and the two
// dispatch branches are exercised.  These record which branch ran and with
// what arguments (offsets/counts), without doing real reallocation.
static int   g_eraseCalled;
static long  g_eraseFromIdx;   // begin()+_Newsize as an index
static long  g_eraseCount;     // end()-first, number erased

static int          g_insertCalled;
static unsigned int g_insertCount;
static long         g_insertValFirst;
static long         g_insertValSecond;

namespace std {
template <> Pair* vector<Pair>::erase(Pair* _F, Pair* _L)
{
    g_eraseCalled  = 1;
    g_eraseFromIdx = (long)(_F - Words(*this).First);
    g_eraseCount   = (long)(_L - _F);
    return _F;
}

template <> void vector<Pair>::_M_fill_insert(Pair* _Where, unsigned int _Count, const Pair& _Val)
{
    g_insertCalled    = 1;
    g_insertCount     = _Count;
    g_insertValFirst  = _Val.OriginalTexture;
    g_insertValSecond = _Val.NewTexture;
    // _Where should be end().
    if (_Where != Words(*this).Last) g_insertCalled = 2;
}
}

int main()
{
    Pair buf[5];
    int i;
    for (i = 0; i < 5; ++i) { buf[i].OriginalTexture = i; buf[i].NewTexture = i * 10; }

    Pair val;
    val.OriginalTexture = 0x1111;
    val.NewTexture = 0x2222;

    int ok = 1;

    // Case 1: newsize (7) >= size (5) -> INSERT branch, count = 2.
    CArrayPair a;
    Words(a).First = &buf[0];
    Words(a).Last  = &buf[5];   // size == 5
    g_eraseCalled = g_insertCalled = 0;
    g_insertCount = 0;
    a.resize(7u, val);
    if (g_insertCalled != 1) ok = 0;            // ran and _Where==end()
    if (g_eraseCalled != 0) ok = 0;
    if (g_insertCount != 2u) ok = 0;            // 7 - 5
    if (g_insertValFirst != 0x1111) ok = 0;
    if (g_insertValSecond != 0x2222) ok = 0;

    // Case 2: newsize (3) < size (5) -> ERASE branch, from idx 3, count 2.
    CArrayPair b;
    Words(b).First = &buf[0];
    Words(b).Last  = &buf[5];   // size == 5
    g_eraseCalled = g_insertCalled = 0;
    b.resize(3u, val);
    if (g_eraseCalled != 1) ok = 0;
    if (g_insertCalled != 0) ok = 0;
    if (g_eraseFromIdx != 3) ok = 0;            // begin()+3
    if (g_eraseCount != 2) ok = 0;              // end() - (begin()+3)

    // Case 3: newsize == size (5) -> INSERT branch (jae), count 0.
    CArrayPair c;
    Words(c).First = &buf[0];
    Words(c).Last  = &buf[5];
    g_eraseCalled = g_insertCalled = 0;
    g_insertCount = 999u;
    c.resize(5u, val);
    if (g_insertCalled != 1) ok = 0;
    if (g_eraseCalled != 0) ok = 0;
    if (g_insertCount != 0u) ok = 0;

    if (ok) printf("CARRAY_PAIR_RESIZE_00469E00_TEST PASS\n");
    else    printf("CARRAY_PAIR_RESIZE_00469E00_TEST FAIL\n");
    return ok ? 0 : 1;
}