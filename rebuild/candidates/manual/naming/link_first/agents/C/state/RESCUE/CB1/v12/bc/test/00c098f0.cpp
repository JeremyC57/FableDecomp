// Behaviour test for 0x00C098F0: the owned bank is deleted once through slot 6 of its table and the pointer is cleared; an empty owner does nothing. It runs the row's own code.
#include <cstdio>
#include "../src/compiled/00/c0/CScopedObjectPointer_CScopedObjectPointer_00c098f0.cpp"
static int g_deleted, g_flags; static void* g_self;
struct SFake { void* Delete(unsigned int flags) { ++g_deleted; g_flags = (int)flags; g_self = this; return this; } };
int main()
{
    void* table[7]; for (int i = 0; i < 7; ++i) table[i] = 0;
    union { void* (SFake::*member)(unsigned int); void* address; } slot; slot.member = &SFake::Delete; table[6] = slot.address;
    void** object = table; void* bank = &object; void* owner = bank;
    PKCAutoDelete<CStreamSoundBank>* holder = reinterpret_cast<PKCAutoDelete<CStreamSoundBank>*>(&owner);
    holder->~PKCAutoDelete();
    if (g_deleted != 1 || g_flags != 1 || g_self != bank || owner != 0) { std::printf("00c098f0_TEST FAIL\n"); return 1; }
    holder->~PKCAutoDelete();
    if (g_deleted != 1 || owner != 0) { std::printf("00c098f0_TEST FAIL\n"); return 1; }
    std::printf("00c098f0_TEST PASS\n");
    return 0;
}
