// Behaviour test for 0x0041C090, CGraphicFrameData::Release. It links the row's object.
// Each call drops one reference. The last one runs Uninitialise when the bit IsInitialised is set, then lets the texture go (count down on its block; at zero the
// block's destroy function gets the texture and the block is freed), then frees the frame data. The order is asked for, and that every block is freed exactly once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Release@4=?Release@CGraphicFrameData@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=@Uninitialise@4")

extern "C" void __fastcall Release(void* frame);

struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Texture; };
static unsigned char g_frame[0x20]; static Block g_block; static int g_texture; static char g_log[32]; static int g_n; static bool g_bad;
static void Log(char c) { if (g_n < 31) g_log[g_n++] = c; }
static void Check(bool good) { if (!good) g_bad = true; }
void __cdecl operator delete(void* block) { Log(block == g_frame ? 'F' : block == &g_block ? 'B' : '?'); }
extern "C" void __fastcall Uninitialise(void* frame) { Check(frame == g_frame); Log('u'); }
static void __fastcall Destroy(void* texture) { Check(texture == &g_texture); Log('d'); }

// One frame: its references, its flag byte, whether it has a texture block and the block's count
static void Make(unsigned long references, unsigned char flags, bool block, unsigned long count)
{
    std::memset(g_frame, 0x5a, sizeof(g_frame)); *(unsigned long*)g_frame = references; g_frame[0x1a] = flags; g_block.Count = count; g_block.Destroy = Destroy; g_block.Texture = &g_texture;
    *(void**)(g_frame + 8) = block ? &g_texture : 0; *(Block**)(g_frame + 12) = block ? &g_block : 0; g_n = 0; std::memset(g_log, 0, sizeof(g_log));
}
static void Want(const char* what, const char* log, unsigned long references, unsigned long count)
{
    if (std::strcmp(g_log, log) || *(unsigned long*)g_frame != references || g_block.Count != count || g_bad) {
        std::printf("%s: %s, references %lu, block %lu\n", what, g_log, *(unsigned long*)g_frame, g_block.Count); g_bad = true;
    }
}

int main()
{
    Make(3, 0x10, true, 1); Release(g_frame); Want("three references, first call", "", 2, 1); Release(g_frame); Want("second call", "", 1, 1);
    Release(g_frame); Want("last call", "udBF", 0, 0);
    Make(1, 0x10, true, 2); Release(g_frame); Want("texture held by another", "uF", 0, 1);
    Make(1, 0x10, false, 5); Release(g_frame); Want("no texture", "uF", 0, 5);
    Make(1, 0xef, true, 1); Release(g_frame); Want("every other flag, not initialised", "dBF", 0, 0);
    Make(1, 0x00, false, 5); Release(g_frame); Want("nothing to undo", "F", 0, 5);
    if (g_bad) { std::printf("0041c090_TEST FAIL\n"); return 1; }
    std::printf("0041c090_TEST PASS\n"); return 0;
}
