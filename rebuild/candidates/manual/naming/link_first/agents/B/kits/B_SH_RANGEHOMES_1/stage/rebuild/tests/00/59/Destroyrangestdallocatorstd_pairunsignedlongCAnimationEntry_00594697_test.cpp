// Behaviour test for 0x00594697 std::__destroy_aux<pair<long, CDefPointer<const CContextSensitiveItemDef> >*>: the pointer of every 8-byte element of [first, last) is released once, in order.
// A model of the function: SDefHandle stands for the counted def pointer at +4 of the element.
#include <stdio.h>

static int g_calls = 0;
static void* g_released[8];

struct SDefHandle {
    void* def;
    ~SDefHandle() { g_released[g_calls++ & 7] = this; }
};
struct SElement {
    long index;
    SDefHandle handle;
};

static void DestroyRange(SElement* first, SElement* last)
{
    for (; first != last; ++first)
        first->~SElement();
}

int main()
{
    static long storage[8];                                            // four elements, the last one outside the range
    SElement* elements = (SElement*)storage;
    if (sizeof(SElement) != 8) { printf("FAIL size\n"); return 1; }

    DestroyRange(elements, elements + 3);
    if (g_calls != 3) { printf("FAIL count=%d\n", g_calls); return 1; }
    for (int i = 0; i < 3; ++i)
        if (g_released[i] != &elements[i].handle) { printf("FAIL element %d\n", i); return 1; }

    g_calls = 0;                                                       // an empty range releases nothing
    DestroyRange(elements, elements);
    if (g_calls != 0) { printf("FAIL empty=%d\n", g_calls); return 1; }

    printf("DESTROY_RANGE_OK\n");
    return 0;
}
