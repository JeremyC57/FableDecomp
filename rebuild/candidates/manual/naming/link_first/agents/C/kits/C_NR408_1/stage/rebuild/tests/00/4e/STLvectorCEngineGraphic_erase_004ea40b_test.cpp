// Test for 0x004EA40B std::vector<CEngineGraphic>::erase(first, last): the function under test comes from the object of its row, here it is only declared.
// The tail moves down over [first, last), the end drops, the rest of the storage and the return value are as they should be.
#include <stdio.h>
#include <string.h>
#include "engine/CEngineGraphic.h"
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    T* erase(T* first, T* last);                // the row
};
}
typedef std::vector<CEngineGraphic> V;
static CEngineGraphic g[7], g_was[7];
static int g_bad;
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); ++g_bad; } } while (0)
static bool Same(int a, int b) { return memcmp(&g[a], &g_was[b], sizeof(CEngineGraphic)) == 0; }
static void Fill(V& v)
{
    for (int i = 0; i < 7; ++i) {
        g[i].BankIndex = 100 + i; g[i].AnimStep = i + 0.5f; g[i].RenderSizeX = 10.0f * i; g[i].AdditiveAlpha = (i & 1) != 0; g[i].Type = (unsigned char)(200 + i);
    }
    memcpy(g_was, g, sizeof g);
    v._M_start = g; v._M_finish = g + 6; v._M_end_of_storage = g + 7;
}
int main()
{
    V v;
    CHECK(sizeof(CEngineGraphic) == 14);
    Fill(v);
    CHECK(v.erase(g + 1, g + 3) == g + 1);
    CHECK(v._M_start == g && v._M_finish == g + 4 && v._M_end_of_storage == g + 7);
    CHECK(Same(0, 0) && Same(1, 3) && Same(2, 4) && Same(3, 5) && Same(6, 6));
    Fill(v);
    CHECK(v.erase(g + 4, g + 6) == g + 4);      // the tail of the vector: nothing moves
    CHECK(v._M_finish == g + 4 && Same(0, 0) && Same(3, 3) && Same(4, 4) && Same(5, 5));
    Fill(v);
    CHECK(v.erase(g + 2, g + 2) == g + 2);      // an empty range changes nothing
    CHECK(v._M_finish == g + 6 && memcmp(g, g_was, sizeof g) == 0);
    puts(g_bad ? "004ea40b_TEST FAIL" : "004ea40b_TEST PASS");
    return g_bad != 0;
}
