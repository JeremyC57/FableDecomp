// Behaviour test of 0x00B2EFB0, std::__destroy_aux(CGraphicFrame* first, CGraphicFrame* last, const __false_type&), run on the row's own object.
// Expected from the code of Fable.exe: for each frame from first up to last, in that order, one reference goes. The last one runs Uninitialise when the bit IsInitialised is set, lets the texture go (count down; at
// zero its destroy function, then the block is freed) and frees the data. The pointer of each frame becomes 0, also when others hold the data; a frame without data stays. The frames around the range stay as they are.
#include <cstdio>
#include <cstring>
#include <malloc.h>
struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Texture; };
#pragma pack(push, 1)
struct FrameData { unsigned long References; void* Memory; void* Texture; Block* Info; unsigned short Sizes[5]; unsigned char Flags; };   // 0x1B bytes
#pragma pack(pop)
static int g_fails; static char g_log[400]; static int g_textures[2]; static Block g_blocks[2]; static FrameData g_data[2];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static void __fastcall Destroy(void* texture) { Log(texture == &g_textures[0] ? "d0 " : texture == &g_textures[1] ? "d1 " : "d? "); }
// the last reference goes: u = Uninitialise, d = the texture, B = its count block, F = the frame data; the number says which of the two. The data go back with both texture pointers 0.
void __cdecl operator delete(void* p)
{
    for (int i = 0; i < 2; ++i) { if (p == &g_data[i]) { Log(g_data[i].Texture || g_data[i].Info || g_data[i].Sizes[0] != 0x5A5A ? "F-wrong " : i ? "F1 " : "F0 "); return; } if (p == &g_blocks[i]) { Log(i ? "B1 " : "B0 "); return; } }
    Log("F? ");
}
extern "C" void __fastcall StubUninitialise(FrameData* data) { Log(data == &g_data[0] ? "u0 " : data == &g_data[1] ? "u1 " : "u? "); }
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=@StubUninitialise@4")
static void Make(int i, unsigned long references, unsigned char flags, bool block, unsigned long count)
{
    memset(&g_data[i], 0x5A, sizeof(FrameData)); g_data[i].References = references; g_data[i].Flags = flags; g_data[i].Texture = block ? &g_textures[i] : 0; g_data[i].Info = block ? &g_blocks[i] : 0;
    g_blocks[i].Count = count; g_blocks[i].Destroy = Destroy; g_blocks[i].Texture = &g_textures[i]; g_log[0] = 0;
}
static void Fail(const char* what) { ++g_fails; printf("%s: log %s, references %lu %lu, blocks %lu %lu\n", what, g_log, g_data[0].References, g_data[1].References, g_blocks[0].Count, g_blocks[1].Count); }
static void Want(const char* what, const char* log, unsigned long references, unsigned long count) { if (strcmp(g_log, log) || g_data[0].References != references || g_blocks[0].Count != count) Fail(what); }
extern "C" void __fastcall Function(FrameData** first, FrameData** last, const void* tag);
#pragma comment(linker, "/alternatename:@Function@12=??$__destroy_aux@PAVCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@0ABU__false_type@0@@Z")
static void Run(const char* what, int a, int b, int c, int from, int to, const char* log, unsigned long references, unsigned long count, unsigned long other)   // 0 and 1: the two data, 2: no data
{
    FrameData* data[3] = { &g_data[0], &g_data[1], 0 }; FrameData* was[5] = { &g_data[1], data[a], data[b], data[c], &g_data[1] }; FrameData* frames[5]; int i; memcpy(frames, was, sizeof was); g_log[0] = 0; char tag = 0x77;
    char* level = (char*)_alloca(16); Function(frames + 1 + from, frames + 1 + to, &tag); if (level - (char*)_alloca(16) != 16) Fail("the stack moved");
    Want(what, log, references, count); if (g_data[1].References != other || tag != 0x77) Fail(what); for (i = 0; i < 5; ++i) if (frames[i] != (i > from && i <= to ? 0 : was[i])) { printf("frame %d, ", i); Fail(what); }
}
static void Two(unsigned long first, unsigned char flags, bool block, unsigned long count, unsigned long second) { Make(0, first, flags, block, count); Make(1, second, 0x10, true, 1); }
int main()
{
    Two(1, 0x10, true, 1, 1); Run("no frame", 0, 1, 2, 1, 1, "", 1, 1, 1);
    Two(1, 0x10, true, 1, 1); Run("two and an empty one", 0, 1, 2, 0, 3, "u0 d0 B0 F0 u1 d1 B1 F1 ", 0, 0, 0);
    Two(1, 0x10, true, 1, 1); Run("the other order", 1, 2, 0, 0, 3, "u1 d1 B1 F1 u0 d0 B0 F0 ", 0, 0, 0);
    Two(3, 0x10, true, 1, 9); Run("one thing three times", 0, 0, 0, 0, 3, "u0 d0 B0 F0 ", 0, 0, 9);
    Two(4, 0x10, true, 1, 9); Run("one reference left", 0, 0, 0, 0, 3, "", 1, 1, 9);
    Two(5, 0x10, true, 1, 9); Run("only the middle one", 1, 0, 1, 1, 2, "", 4, 1, 9);
    Two(1, 0x10, true, 2, 9); Run("texture held by another", 2, 0, 1, 0, 2, "u0 F0 ", 0, 1, 9);
    Two(1, 0x10, false, 5, 9); Run("no texture", 0, 1, 1, 0, 1, "u0 F0 ", 0, 5, 9);
    Two(1, 0xEF, true, 1, 9); Run("every other flag, not initialised", 1, 1, 0, 2, 3, "d0 B0 F0 ", 0, 0, 9);
    Two(1, 0, false, 5, 9); Run("nothing to undo", 0, 2, 2, 0, 3, "F0 ", 0, 5, 9);
    printf(g_fails ? "00b2efb0_TEST FAIL\n" : "00b2efb0_TEST PASS\n"); return g_fails ? 1 : 0;
}
