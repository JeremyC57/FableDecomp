// Behaviour test of 0x00443E20, CSubtitleRenderer::~CSubtitleRenderer, run on the object of 0x0043A570, which writes it: the compiler makes it where a CSubtitleRenderer member ends.
// Expected from the code of Fable.exe: the members end last first, each vector its elements from the first to the last and then its block, and the base class ends at the end.
#include <stdio.h>
#include <string.h>
typedef unsigned long D;
static int g_fails; static char g_log[8000], g_want[8000]; static bool g_on; static unsigned char* g_self;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: not so: %s\n", __LINE__, #c); } } while (0)
// Every block the test hands out lies in g_blocks; a call is logged with the place of its argument: in the object (+) or in the blocks (#).
static D g_blocks[0x800]; static int g_used;
static D* Block(int words) { D* p = g_blocks + g_used; g_used += words; return p; }
static void Put(char* log, const char* what, void* p) { int at = (int)((unsigned char*)p - g_self); bool in = at >= 0 && at < 0x1000; sprintf(log + strlen(log), "%s%c%x ", what, in ? '+' : '#', in ? at : (int)((D*)p - g_blocks)); }
static void Want(const char* what, void* p) { Put(g_want, what, p); }
static void Same(const char* name) { if (strcmp(g_log, g_want)) { int i = 0; while (g_log[i] == g_want[i]) ++i; while (i && g_want[i - 1] != ' ') --i; ++g_fails; printf("%s: call at %d: %.60s\n   expected %.60s\n", name, i, g_log + i, g_want + i); } g_log[0] = g_want[0] = 0; }
// Stand-ins for what the object calls outside. The C library frees memory of its own before and after the test.
extern "C" void __cdecl free(void* p) { if (g_on) Put(g_log, "free", p); }
void __cdecl operator delete(void* p) { Put(g_log, "delete", p); }
extern "C" void __fastcall EndString(void* p) { Put(g_log, "string", p); }
extern "C" void __fastcall EndQueue(void* p) { Put(g_log, "queue", p); }
extern "C" void __fastcall EndRendererBase(void* p) { Put(g_log, "base", p); }
extern "C" void __fastcall EndHandleBase(void* p) { Put(g_log, "handlebase", p); }
extern "C" void __fastcall ClearMessages(void* p) { Put(g_log, "messages", p); }
extern "C" void __fastcall ClearTexts(void* p) { Put(g_log, "texts", p); }
extern "C" void __fastcall EndTexture(void* p) { Put(g_log, "texture", p); }
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@EndString@4")
#pragma comment(linker, "/alternatename:??1?$deque@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@QAE@XZ=@EndQueue@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@EndRendererBase@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndHandleBase@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCScreenMessage@NPlayerGui@@V?$allocator@VCScreenMessage@NPlayerGui@@@std@@@std@@QAEXXZ=@ClearMessages@4")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@VCScriptScreenText@NPlayerGui@@V?$allocator@VCScriptScreenText@NPlayerGui@@@std@@@std@@QAEXXZ=@ClearTexts@4")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=@EndTexture@4")
#pragma comment(linker, "/alternatename:?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A=_g_guiDefinition")
extern "C" void* g_guiDefinition; void* g_guiDefinition;   // the static CPlayerGui::PGuiDef, one pointer
static D& At(int offset) { return *(D*)(g_self + offset); }
extern "C" void __fastcall Trap(void* p) { Put(g_log, "TRAP", p); }
extern "C" void* __fastcall DeleteHandle(void* p, D, D flags) { Put(g_log, flags ? "WRONGFLAG" : "handle", p); return p; }
static void* const g_handleTable[4] = { (void*)DeleteHandle, (void*)Trap, (void*)Trap, (void*)Trap };
// A vector at an offset: count elements of some words each. Mode 0: no block; 1: a block without elements; 2: with elements.
static void Vector(int offset, int words, int count, int mode, bool handles)
{
    D* p = mode ? Block(words * count + 2) : 0; At(offset) = (D)p; At(offset + 4) = (D)(mode == 2 ? p + words * count : p); At(offset + 8) = (D)(mode ? p + words * count + 2 : 0);
    if (handles && p) for (int i = 0; i < count; ++i) p[i * words] = (D)g_handleTable;
}
static void WantVector(int offset, int words, const char* element)
{
    D* p = (D*)At(offset); D* e = (D*)At(offset + 4);
    if (element) for (D* q = p; q != e; q += words) Want(element, q);
    if (p) Want("free", p);
}
// CSubtitleRenderer: six vectors, seven strings, the queue and the tag, last member first; then the base class.
static void MakeRenderer(int at, int mode)
{
    Vector(at + 0x94, 2, 2, mode, true); Vector(at + 0xa0, 2, 4, mode, true); Vector(at + 0xac, 2, 3, mode, true);
    Vector(at + 0xb8, 4, 2, mode, false); Vector(at + 0xc4, 5, 3, mode, false); Vector(at + 0xd0, 1, 4, mode, false);
}
static void WantRenderer(int at)
{
    WantVector(at + 0xd0, 1, "string"); WantVector(at + 0xc4, 5, "string"); WantVector(at + 0xb8, 4, 0);
    WantVector(at + 0xac, 2, "handle"); WantVector(at + 0xa0, 2, "handle"); WantVector(at + 0x94, 2, "handle");
    for (int s = 0x74; s >= 0x5c; s -= 4) Want("string", g_self + at + s);
    Want("queue", g_self + at + 0x34); Want("string", g_self + at + 0x30); Want("base", g_self + at);
}
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CSubtitleRenderer@@UAE@XZ")
int main()
{
    static D memory[0x400], before[0x400]; static const char* const name[3] = { "no blocks", "empty blocks", "elements" }; g_on = true;
    for (int mode = 0; mode < 3; ++mode) {
        g_used = 0; memset(g_blocks, 0, sizeof g_blocks); for (int i = 0; i < 0x400; ++i) memory[i] = 0xA5000000 + i; g_self = (unsigned char*)memory; MakeRenderer(0, mode); WantRenderer(0);
        memcpy(before, memory, sizeof memory); Function(memory); Same(name[mode]); CHECK(!memcmp(before, memory, sizeof memory));   // it writes nothing into the object
    }
    g_on = false; printf(g_fails ? "FAIL\n" : "00443e20_TEST PASS\n"); return g_fails ? 1 : 0;
}
