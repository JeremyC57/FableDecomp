// Behaviour test of 0x0046C430 std::vector<CObjectFamilyEntry>::resize(n, x), linked with the row's object. The two out-of-line members it
// calls are recording stubs; the elements are raw storage, compared by address and byte.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY    // the resize under test is the one of the row's object
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"

typedef CObjectFamilyEntry TElement;
typedef std::vector<TElement> TVector;

static int          g_eraseCalled;
static long         g_eraseFrom;      // first - begin(), in bytes
static long         g_eraseTo;        // last - begin(), in bytes
static int          g_insertCalled;
static long         g_insertAt;       // position - begin(), in bytes
static unsigned int g_insertCount;
static const void*  g_insertValue;
static const void*  g_this;
static char*        g_begin;

namespace std {
template<> TElement* TVector::erase(TElement* first, TElement* last)
{
    ++g_eraseCalled; g_this = this;
    g_eraseFrom = (char*)first - g_begin;
    g_eraseTo   = (char*)last - g_begin;
    return first;
}
template<> void TVector::_M_fill_insert(TElement* position, size_t n, const TElement& x)
{
    ++g_insertCalled; g_this = this;
    g_insertAt    = (char*)position - g_begin;
    g_insertCount = n;
    g_insertValue = &x;
}
}

static double g_storage[64];
static double g_value[8];

static int Run(unsigned int size, unsigned int new_size)
{
    char* rep[3];                     // _M_start, _M_finish, _M_end_of_storage
    char* before[3];
    int ok = 1;
    memset(g_storage, 0x5a, sizeof(g_storage));
    memset(g_value, 0x3c, sizeof(g_value));
    g_begin = (char*)g_storage;
    rep[0] = g_begin; rep[1] = g_begin + size * sizeof(TElement); rep[2] = g_begin + sizeof(g_storage);
    memcpy(before, rep, sizeof(rep));
    g_eraseCalled = g_insertCalled = 0; g_this = 0; g_insertValue = 0; g_insertCount = 999u; g_insertAt = g_eraseFrom = g_eraseTo = -1;
    reinterpret_cast<TVector*>(rep)->resize(new_size, *reinterpret_cast<const TElement*>(g_value));
    if (g_this != rep) ok = 0;
    if (new_size < size) {            // erase [begin() + new_size, end())
        if (g_eraseCalled != 1 || g_insertCalled != 0) ok = 0;
        if (g_eraseFrom != (long)(new_size * sizeof(TElement)) || g_eraseTo != (long)(size * sizeof(TElement))) ok = 0;
    } else {                          // insert new_size - size copies of x at end()
        if (g_insertCalled != 1 || g_eraseCalled != 0) ok = 0;
        if (g_insertAt != (long)(size * sizeof(TElement)) || g_insertCount != new_size - size || g_insertValue != g_value) ok = 0;
    }
    if (memcmp(before, rep, sizeof(rep)) != 0) ok = 0;                          // resize itself moves nothing
    for (unsigned int i = 0; i < sizeof(g_storage); ++i) if (((unsigned char*)g_storage)[i] != 0x5a) ok = 0;
    for (unsigned int j = 0; j < sizeof(g_value); ++j) if (((unsigned char*)g_value)[j] != 0x3c) ok = 0;
    return ok;
}

int main()
{
    int ok = 1;
    if (!Run(5, 7)) ok = 0;           // append two
    if (!Run(5, 3)) ok = 0;           // erase the last two
    if (!Run(5, 5)) ok = 0;           // equal size: the insert branch with count 0
    if (!Run(0, 4)) ok = 0;
    if (!Run(6, 0)) ok = 0;
    if (ok) printf("CARRAY_PAIR_RESIZE_0046C430_TEST PASS\n");
    else    printf("CARRAY_PAIR_RESIZE_0046C430_TEST FAIL\n");
    return ok ? 0 : 1;
}
