// Behaviour test of 0x0041C0E0, CGraphicFrame::operator=, run on the row's own object.
// Expected from the code of Fable.exe: the old data lose one reference (the last one deletes them, as Release does), then the frame takes the pointer of the other frame and counts up. The
// other frame stays. There is no test for the same frame: with one reference the data are deleted and then shared again.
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
// The object also holds CGraphicInfoFrame::GetFrame; what it calls is not reached here.
extern "C" void __cdecl NotReached() { Log("not reached "); }
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=_NotReached")
extern "C" FrameData** __fastcall Function(FrameData** frame, int, FrameData* const* other);
#pragma comment(linker, "/alternatename:@Function@12=??4CGraphicFrame@@QAEABV0@ABV0@@Z")
static void Run(const char* what, FrameData* old, FrameData* next, const char* log, unsigned long references, unsigned long count, unsigned long shared)
{
    FrameData* frames[3] = { &g_data[1], old, &g_data[1] }; FrameData* other = next; g_log[0] = 0;
    char* level = (char*)_alloca(16); FrameData** result = Function(&frames[1], 0, &other); if (level - (char*)_alloca(16) != 16) Fail("the stack moved");
    Want(what, log, references, count); if (result != &frames[1] || frames[0] != &g_data[1] || frames[1] != next || frames[2] != &g_data[1] || other != next || g_data[1].References != shared || g_blocks[1].Count != 1) Fail(what);
}
int main()
{
    Make(1, 5, 0x10, true, 1); Make(0, 2, 0x10, true, 1); Run("one of two references", &g_data[0], &g_data[1], "", 1, 1, 6); Run("the last one", &g_data[0], &g_data[1], "u0 d0 B0 F0 ", 0, 0, 7);
    Make(0, 1, 0x10, true, 2); Run("texture held by another", &g_data[0], &g_data[1], "u0 F0 ", 0, 1, 8); Make(0, 1, 0xEF, false, 5); Run("not initialised, no texture", &g_data[0], &g_data[1], "F0 ", 0, 5, 9);
    Make(0, 1, 0x10, true, 1); Run("no new data", &g_data[0], 0, "u0 d0 B0 F0 ", 0, 0, 9); Make(0, 3, 0x10, true, 1); Run("no old data", 0, &g_data[1], "", 3, 1, 10); Run("neither", 0, 0, "", 3, 1, 10);
    FrameData* self = &g_data[0]; Make(0, 2, 0x10, true, 1); if (Function(&self, 0, &self) != &self || self != &g_data[0]) Fail("the same frame"); Want("the same frame, two references", "", 2, 1);
    Make(0, 1, 0x10, true, 1); Function(&self, 0, &self); Want("the same frame, one reference", "u0 d0 B0 F0 ", 1, 0); if (self != &g_data[0]) Fail("the same frame, pointer");
    printf(g_fails ? "0041c0e0_TEST FAIL\n" : "0041c0e0_TEST PASS\n"); return g_fails ? 1 : 0;
}
