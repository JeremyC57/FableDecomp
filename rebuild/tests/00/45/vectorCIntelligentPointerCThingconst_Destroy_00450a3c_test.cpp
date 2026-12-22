// Behaviour test for 0x00450A3C std::__destroy_aux<CQuickAccessItemButtonGuiDef*>: every 80-byte def of [first, last) is destroyed once through its virtual destructor, in order.
// A model of the function: the def is a polymorphic class of the same size.
#include <cstdio>
#include <new>

static int g_calls = 0;
static void* g_destroyed[8];

struct SButtonDef {
    unsigned char rest[0x4c];
    virtual ~SButtonDef() { g_destroyed[g_calls++ & 7] = this; }
};

static void DestroyRange(SButtonDef* first, SButtonDef* last)
{
    for (; first != last; ++first)
        first->~SButtonDef();
}

int main()
{
    static double storage[3 * 0x50 / sizeof(double)];
    SButtonDef* defs = (SButtonDef*)storage;
    if (sizeof(SButtonDef) != 0x50) return 1;
    for (int i = 0; i < 3; ++i)
        new (&defs[i]) SButtonDef;

    DestroyRange(defs, defs);                                          // an empty range destroys nothing
    if (g_calls != 0) return 1;
    DestroyRange(defs, defs + 3);
    if (g_calls != 3) return 1;
    for (int j = 0; j < 3; ++j)
        if (g_destroyed[j] != &defs[j]) return 1;

    puts("vecdestroy_00450a3c_TEST PASS");
    return 0;
}
