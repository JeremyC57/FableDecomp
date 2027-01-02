// Behaviour test of 0x00444F20, the scalar deleting destructor of CPlayerGui, run on the object of 0x0043A570, which writes it together with the class table. The destructor is the real one.
// Expected from the code of Fable.exe: the destructor runs once; the memory is freed only if bit 0 of the flag is set; the object is returned.
#include <stdio.h>
#include <string.h>
#include <malloc.h>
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
// CPlayerGui at its real offsets. References: 0 = no pointer, 1 = the only one, 2 = one of two.
static int g_counted[42]; static D g_memory[0x1000 / 4], g_image[0x1000 / 4]; extern "C" void* GuiTable[]; extern "C" void* GuiBaseTable[]; extern "C" void* HandleTable[];
extern "C" void __fastcall DeleteDefinition(void* p) { Put(g_log, "definition", p); CHECK(((D*)p)[1] == 0 && g_guiDefinition == p && At(0) == (D)GuiTable); }
extern "C" void __fastcall NotifyReleased(void* p, D, void* handle) { Put(g_log, "released", p); Put(g_log, "by", handle); CHECK(((D*)p)[1] == 1 && At(0x31c) == (D)HandleTable); }
extern "C" void __fastcall DeletePrimitive(void* p) { Put(g_log, "primitive", p); CHECK(((D*)p)[1] == 0); }
extern "C" void __fastcall DeleteData(void* p) { Put(g_log, "data", p); }
static void* const g_definitionTable[4] = { (void*)Trap, (void*)DeleteDefinition, (void*)Trap, (void*)Trap };
static void* const g_primitiveTable[5] = { (void*)Trap, (void*)DeletePrimitive, (void*)Trap, (void*)NotifyReleased, (void*)Trap };
#pragma comment(linker, "/alternatename:_GuiTable=??_7CPlayerGui@@6B@")
#pragma comment(linker, "/alternatename:_GuiBaseTable=??_7?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@6B@")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CEnginePrimitiveHandle@@6B@")
static D *g_definition, *g_primitive, *g_manager; static D* g_infos[42]; static int g_references[42];
static void MakeGui(int mode, int references, int step)   // step: every counted pointer has another number of references
{
    g_used = 0; memset(g_blocks, 0, sizeof g_blocks); g_self = (unsigned char*)g_memory; for (int i = 0; i < 0x400; ++i) g_memory[i] = 0xA5000000 + i; int k;
    for (k = 0; k < 42; ++k) {
        g_counted[k] = k < 35 ? 0x138 + 8 * k : 0x2cc + 8 * (k - 35); int n = g_references[k] = (references + step * k) % 4;
        D* info = g_infos[k] = n ? Block(3) : 0; D* data = Block(1); if (info) { info[0] = n; info[1] = (D)DeleteData; info[2] = (D)data; } At(g_counted[k]) = (D)data; At(g_counted[k] + 4) = (D)info;
    }
    g_definition = references ? Block(2) : 0; if (g_definition) { g_definition[0] = (D)g_definitionTable; g_definition[1] = references; } g_guiDefinition = g_definition;
    g_primitive = references ? Block(2) : 0; if (g_primitive) { g_primitive[0] = (D)g_primitiveTable; g_primitive[1] = references; } At(0x320) = (D)g_primitive;
    g_manager = mode ? Block(16) : 0; if (g_manager) for (k = 0; k < 16; ++k) g_manager[k] = 0xB6000000 + k; if (g_manager) for (k = 1; k < 8; k += 3) g_manager[k] = mode == 2 ? (D)Block(2) : 0;
    At(0x32c) = (D)g_manager; At(0x328) = mode ? (D)Block(3) : 0; At(0x324) = mode ? (D)Block(3) : 0;
    Vector(0x304, 2, 3, mode, true); Vector(0x310, 2, 2, mode, true); Vector(0x2c0, 1, 3, mode, false); Vector(0x26c, 1, 4, mode, false); Vector(0x260, 1, 3, mode, false); Vector(0x254, 1, 2, mode, false);
    MakeRenderer(0x18, mode);
}
static void WantCounted(int k) { if (g_references[k] == 1) { Want("data", (void*)At(g_counted[k])); Want("delete", g_infos[k]); } }
static void WantGui(int references)
{
    int k; if (references == 1) Want("definition", g_definition);
    if (g_manager) { for (k = 7; k > 0; k -= 3) if (g_manager[k]) Want("free", (void*)g_manager[k]); Want("delete", g_manager); }
    Want("messages", g_self + 0x328); if (At(0x328)) Want("free", (void*)At(0x328)); Want("texts", g_self + 0x324); if (At(0x324)) Want("free", (void*)At(0x324));
    if (references == 1) { Want("released", g_primitive); Want("by", g_self + 0x31c); Want("primitive", g_primitive); } Want("handlebase", g_self + 0x31c);
    WantVector(0x310, 2, "handle"); WantVector(0x304, 2, "handle"); for (k = 41; k >= 35; --k) WantCounted(k);
    WantVector(0x2c0, 1, 0); Want("texture", g_self + 0x2b4); WantVector(0x26c, 1, 0); WantVector(0x260, 1, 0); WantVector(0x254, 1, 0); for (k = 34; k >= 0; --k) WantCounted(k);
    WantRenderer(0x18);
    memcpy(g_image, g_memory, sizeof g_image); g_image[0] = (D)GuiBaseTable; g_image[0x31c / 4] = (D)HandleTable; g_image[0x320 / 4] = 0; for (k = 0; k < 42; ++k) g_image[g_counted[k] / 4] = g_image[g_counted[k] / 4 + 1] = 0;
}
static void CheckGui(const char* name, int references)
{
    Same(name); CHECK(g_guiDefinition == 0); for (int i = 0; i < 0x400; ++i) if (g_memory[i] != g_image[i]) { ++g_fails; printf("%s: word +%x is %lx, expected %lx\n", name, i * 4, g_memory[i], g_image[i]); break; }
    if (references) CHECK(g_definition[1] == (D)references - 1 && g_primitive[1] == (D)references - 1);
    for (int k = 0; k < 42; ++k) if (g_infos[k]) CHECK(g_infos[k][0] == (D)g_references[k] - 1);
}
extern "C" void* __fastcall Function(void* self, D, D flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCPlayerGui@@UAEPAXI@Z")
int main()
{
    static const D flags[6] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff }; g_on = true;
    for (int f = 0; f < 6; ++f) {
        char name[40]; sprintf(name, "flags %lx", flags[f]); MakeGui(f % 3, 1, 1); WantGui(1); if (flags[f] & 1) Want("delete", g_self);
        char* before = (char*)_alloca(16); void* result = Function(g_self, 0, flags[f]); char* after = (char*)_alloca(16);
        CHECK(result == g_self && before - after == 16); CheckGui(name, 1);   // and the argument is taken off the stack
    }
    g_on = false; printf(g_fails ? "FAIL\n" : "PASS_00444f20\n"); return g_fails ? 1 : 0;
}
