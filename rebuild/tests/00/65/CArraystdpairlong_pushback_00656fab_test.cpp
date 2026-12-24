#include <stdio.h>

#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C2DCoordI.h"

typedef C2DCoordI Pair;
class CArrayPair : public std::vector<C2DCoordI> {
public:
    CArrayPair(Pair* first, Pair* last) { _M_start = first; _M_finish = last; _M_end_of_storage._M_data = last; }
    ~CArrayPair() { _M_start = _M_finish = _M_end_of_storage._M_data = 0; }   // the storage is the test's own array
};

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

static Pair* g_first; static Pair* g_last;
template <> C2DCoordI* std::vector<C2DCoordI>::erase(C2DCoordI* _F, C2DCoordI* _L)
{
    g_eraseCalled  = 1;
    g_eraseFromIdx = (long)(_F - g_first);
    g_eraseCount   = (long)(_L - _F);
    return _F;
}

template <> void std::vector<C2DCoordI>::_M_fill_insert(C2DCoordI* _Where, unsigned int _Count, const C2DCoordI& _Val)
{
    g_insertCalled    = 1;
    g_insertCount     = _Count;
    g_insertValFirst  = _Val.X;
    g_insertValSecond = _Val.Y;
    // _Where should be end().
    if (_Where != g_last) g_insertCalled = 2;
}

int main()
{
    Pair buf[5];
    int i;
    for (i = 0; i < 5; ++i) { buf[i].X = i; buf[i].Y = i * 10; }

    Pair val;
    val.X = 0x1111;
    val.Y = 0x2222;

    int ok = 1;

    // Case 1: newsize (7) >= size (5) -> INSERT branch, count = 2.
    CArrayPair a(&buf[0], &buf[5]);   // size == 5
    g_first = &buf[0]; g_last = &buf[5];
    g_eraseCalled = g_insertCalled = 0;
    g_insertCount = 0;
    a.resize(7u, val);
    if (g_insertCalled != 1) ok = 0;            // ran and _Where==end()
    if (g_eraseCalled != 0) ok = 0;
    if (g_insertCount != 2u) ok = 0;            // 7 - 5
    if (g_insertValFirst != 0x1111) ok = 0;
    if (g_insertValSecond != 0x2222) ok = 0;

    // Case 2: newsize (3) < size (5) -> ERASE branch, from idx 3, count 2.
    CArrayPair b(&buf[0], &buf[5]);   // size == 5
    g_first = &buf[0]; g_last = &buf[5];
    g_eraseCalled = g_insertCalled = 0;
    b.resize(3u, val);
    if (g_eraseCalled != 1) ok = 0;
    if (g_insertCalled != 0) ok = 0;
    if (g_eraseFromIdx != 3) ok = 0;            // begin()+3
    if (g_eraseCount != 2) ok = 0;              // end() - (begin()+3)

    // Case 3: newsize == size (5) -> INSERT branch (jae), count 0.
    CArrayPair c(&buf[0], &buf[5]);   // size == 5
    g_first = &buf[0]; g_last = &buf[5];
    g_eraseCalled = g_insertCalled = 0;
    g_insertCount = 999u;
    c.resize(5u, val);
    if (g_insertCalled != 1) ok = 0;
    if (g_eraseCalled != 0) ok = 0;
    if (g_insertCount != 0u) ok = 0;

    if (ok) printf("CARRAY_PAIR_RESIZE_00656FAB_TEST PASS\n");
    else    printf("CARRAY_PAIR_RESIZE_00656FAB_TEST FAIL\n");
    return ok ? 0 : 1;
}