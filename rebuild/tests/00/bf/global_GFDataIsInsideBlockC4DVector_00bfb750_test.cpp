// Behaviour test for 0x00BFB750: GFDataIsInsideBlock<C4DVector*>(pointer, block, size) -- true when the pointer is not null and lies in [block, block + size)
// It links the row's own object. Expected from the code of Fable.exe: as named; the pointer itself stays. Both ends are compared without a sign.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void** pointer, void* block, long size);
#pragma comment(linker, "/alternatename:@Function@12=??$GFDataIsInsideBlock@PAVC4DVector@@@@YI_NAAPAVC4DVector@@PAXJ@Z")
int main()
{
    static const unsigned long blocks[] = { 0x1000, 0x7FFFFF00, 0x80000000, 0xE0000000 }, steps[] = { 0, 1, 0x7F, 0xFF, 0x100, 0x101, 0x40000000, 0xFFFFFFFF, 0xFFFFFF00 }; static const long sizes[] = { 0, 1, 0x100 };
    for (int b = 0; b < 4; ++b) for (int s = 0; s < 3; ++s) for (int p = 0; p <= 9; ++p) {
        unsigned long at = p == 9 ? 0 : blocks[b] + steps[p], before = at; bool want = at != 0 && at >= blocks[b] && at < blocks[b] + sizes[s];
        CHECK(Function((void**)&at, (void*)blocks[b], sizes[s]) == want); CHECK(at == before);
    }
    unsigned long null = 0; CHECK(!Function((void**)&null, 0, 0x100));                  // null is outside even of a block at zero
    printf(g_fails ? "00bfb750_TEST FAIL\n" : "00bfb750_TEST PASS\n");
    return g_fails ? 1 : 0;
}
