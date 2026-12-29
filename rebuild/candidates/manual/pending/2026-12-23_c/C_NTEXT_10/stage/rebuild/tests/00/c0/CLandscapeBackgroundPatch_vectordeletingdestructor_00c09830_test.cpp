// Behaviour test for 0x00C09830 the scalar deleting destructor of CAudioParamBlock, reached through a delete-expression of the row, linked with the row object.
#include <cstdio>
static int g_n = 0; static void* g_dtor = 0; static void* g_free = 0; static int g_dtorStep = 0, g_freeStep = 0;
struct CAudioParamBlock { int Value; ~CAudioParamBlock(); };
CAudioParamBlock::~CAudioParamBlock() { g_dtor = this; g_dtorStep = ++g_n; }   // stub: 0x00C0A9A0
void __cdecl operator delete(void* p) { g_free = p; g_freeStep = ++g_n; }
void DeleteAudioParamBlock(CAudioParamBlock* block);

int main()
{
    static int block[64];
    g_n = 0; DeleteAudioParamBlock((CAudioParamBlock*)block);
    bool ok = g_n == 2 && g_dtor == block && g_free == block && g_dtorStep == 1 && g_freeStep == 2;
    DeleteAudioParamBlock(0);
    ok &= g_n == 2;
    std::printf(ok ? "PASS_00c09830\n" : "00c09830_TEST FAIL\n");
    return ok ? 0 : 1;
}
