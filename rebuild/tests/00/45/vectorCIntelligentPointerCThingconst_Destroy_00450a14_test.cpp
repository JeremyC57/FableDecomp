// Behaviour test for 0x00450A14 std::__destroy_aux<NSpeechGainManager::CDialogueLayerDef*>: every 64-byte def of [first, last) is destroyed once through its virtual destructor, in order.
// A model of the function: the def is a polymorphic class of the same size.
#include <cstdio>
#include <new>

static int g_calls = 0;
static void* g_destroyed[8];

struct SLayerDef {
    unsigned char rest[0x3c];
    virtual ~SLayerDef() { g_destroyed[g_calls++ & 7] = this; }
};

static void DestroyRange(SLayerDef* first, SLayerDef* last)
{
    for (; first != last; ++first)
        first->~SLayerDef();
}

int main()
{
    static double storage[3 * 0x40 / sizeof(double)];
    SLayerDef* defs = (SLayerDef*)storage;
    if (sizeof(SLayerDef) != 0x40) return 1;
    for (int i = 0; i < 3; ++i)
        new (&defs[i]) SLayerDef;

    DestroyRange(defs, defs);                                          // an empty range destroys nothing
    if (g_calls != 0) return 1;
    DestroyRange(defs, defs + 3);
    if (g_calls != 3) return 1;
    for (int j = 0; j < 3; ++j)
        if (g_destroyed[j] != &defs[j]) return 1;

    puts("DESTROY_450A14_PASS");
    return 0;
}
