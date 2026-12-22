// Behaviour test for 00834cd0: CAnimFilterAnyGroup's deleting destructor through the vftable, on the shared header.
#include <cstdio>
#include <cstdlib>
#include <new>
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterAnyGroup.h"
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; std::printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

static int g_frees = 0; static void* g_freed = 0;
void operator delete(void* p) { ++g_frees; g_freed = p; std::free(p); }

bool CAnimFilterAnyGroup::operator()(const CAnimationEntry&) const { return true; }
CAnimFilterBase* CAnimFilterAnyGroup::Clone() const { return new CAnimFilterAnyGroup(*this); }

int main()
{
    CAnimFilterAnyGroup probe;
    void* anyTable = *(void**)&probe;
    CAnimFilterAnyGroup* made = new CAnimFilterAnyGroup;
    CAnimFilterBase* copy = made->Clone();
    CHECK(*(void**)copy == anyTable);                       // Clone gives another CAnimFilterAnyGroup
    g_frees = 0;
    delete copy;                                            // flag 1: destroyed and freed once
    CHECK(g_frees == 1); CHECK(g_freed == (void*)copy);
    CAnimFilterBase* base = made;
    base->~CAnimFilterBase();                               // flag 0: destroyed, not freed
    CHECK(g_frees == 1);
    CHECK(*(void**)made != anyTable);                       // the base's vftable is stored
    ::operator delete(made); CHECK(g_frees == 2);
    if (fails == 0) std::printf("00834cd0_TEST PASS\n"); else std::printf("00834cd0_TEST FAIL\n");
    return fails;
}
