// Behaviour test for 0x009C02D0 CDisplayManager::EnumerateDisplayModes(CArray<CDisplayModeDesc>&, C2DExtentsI, C2DExtentsI), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SValue { long Width, Height, Depth, Refresh; };                            // CDisplayModeDesc
static bool Less(const SValue& a, const SValue& b)
{ return a.Width != b.Width ? a.Width < b.Width : a.Height != b.Height ? a.Height < b.Height : a.Depth != b.Depth ? a.Depth < b.Depth : a.Refresh < b.Refresh; }
static bool g_tree_ok;

struct SNode { unsigned char Color; SNode* Parent; SNode* Left; SNode* Right; SValue Value; };       // STLport 4.6 tree node; the head has no value
static int g_inserts = 0, g_refused = 0;
static SNode* g_nodes[16]; static int g_node_count = 0;
static SNode* g_head = 0;
static void* g_freed[32]; static int g_freed_count = 0;
extern "C" void __cdecl free(void* block) { if (g_freed_count < 32) g_freed[g_freed_count] = block; ++g_freed_count; }        // writes down only
static int Freed(const void* block) { int n = 0; for (int i = 0; i < g_freed_count && i < 32; ++i) n += g_freed[i] == block; return n; }
// insert_unique: into a plain sorted tree; the row walks it and frees it
extern "C" void* __fastcall InsertUnique(long* self, void*, long* result, const SValue& value)
{
    SNode* head = (SNode*)self[0]; SNode* parent = head; SNode* at = head->Parent; bool left = true;
    if (g_inserts == 0) { g_head = head; g_node_count = 0; g_tree_ok = self[1] == 0 && head->Parent == 0 && head->Left == head && head->Right == head && head->Color == 0; }
    ++g_inserts;
    while (at) {
        if (!Less(value, at->Value) && !Less(at->Value, value)) { ++g_refused; result[0] = (long)at; result[1] = 0; return result; }
        parent = at; left = Less(value, at->Value); at = left ? at->Left : at->Right;
    }
    SNode* node = (SNode*)malloc(sizeof(SNode));
    node->Color = 1; node->Parent = parent; node->Left = 0; node->Right = 0; node->Value = value;
    if (parent == head) { head->Parent = node; head->Left = node; head->Right = node; }
    else if (left) { parent->Left = node; if (head->Left == parent) head->Left = node; }
    else { parent->Right = node; if (head->Right == parent) head->Right = node; }
    ++self[1]; g_nodes[g_node_count++] = node; result[0] = (long)node; result[1] = 1; return result;
}
static bool TreeFreed() { for (int i = 0; i < g_node_count; ++i) if (Freed(g_nodes[i]) != 1) return false; return Freed(g_head) == 1; }     // every node and the head, once
static bool g_grow; static unsigned int g_reserved;
extern "C" void __fastcall Reserve(SValue** self, void*, unsigned int count)
{
    g_reserved = count;
    if (!g_grow) return;                                                          // no room made: push_back of the row has to grow
    long size = self[1] - self[0]; SValue* block = (SValue*)malloc(count * sizeof(SValue));
    self[0] = block; self[1] = block + size; self[2] = block + count;
}

static int g_erases = 0;
extern "C" void* __fastcall Erase(SValue** self, void*, SValue* first, SValue* last) { ++g_erases; if (first == self[0] && last == self[1]) self[1] = first; return first; }

extern "C" const long g_formats[4][9] = { { 11 }, { 22 }, { 33 }, { 44 } };      // GD3DFormats: 0x24 bytes each, the D3DFORMAT first
extern "C" unsigned long __fastcall ColourDepth(const long* self) { return *self == 1 ? 16 : 32; }
struct SMode { long Width, Height, Refresh, Format; };                            // D3DDISPLAYMODE
static const SMode g_modes[2][5] = {
    { { 1024, 768, 60, 0 }, { 640, 480, 60, 0 }, { 1025, 768, 60, 0 }, { 640, 480, 60, 0 }, { 800, 600, 85, 0 } },
    { { 800, 600, 75, 0 }, { 639, 480, 60, 0 }, { 800, 479, 60, 0 }, { 800, 600, 75, 0 }, { 800, 769, 75, 0 } } };
static int g_wrong = 0;
static void* g_slots[8]; static void* g_d3d[1] = { g_slots };
static long __stdcall WrongSlot(void*) { ++g_wrong; return 0; }
static unsigned int __stdcall ModeCount(void* self, unsigned int adapter, long format) { if (self != g_d3d || adapter != 0 || (format != 22 && format != 44)) ++g_wrong; return format == 22 ? 5 : 6; }   // slot 6
static long __stdcall EnumModes(void*, unsigned int adapter, long format, unsigned int mode, SMode* out)                                 // slot 7
{ if (adapter != 0) ++g_wrong; if (mode == 5) { SMode in = { 700, 500, 1, 0 }; *out = in; return -1; } *out = g_modes[format == 44][mode]; return 0; }          // the sixth is refused
extern "C" void __fastcall Row(void* self, void*, SValue** modes, long min_x, long min_y, long max_x, long max_y);
#pragma comment(linker, "/alternatename:@Row@28=?EnumerateDisplayModes@CDisplayManager@@QAEXAAV?$CArray@VCDisplayModeDesc@@@@VC2DExtentsI@@1@Z")
#pragma comment(linker, "/alternatename:?GD3DFormats@@3QBVCD3DFormatInfo@@B=_g_formats")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCDisplayModeDesc@@V1@U?$_Identity@VCDisplayModeDesc@@@std@@U?$less@VCDisplayModeDesc@@@3@V?$allocator@VCDisplayModeDesc@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@VCDisplayModeDesc@@U?$_Nonconst_traits@VCDisplayModeDesc@@@std@@@std@@_N@2@ABVCDisplayModeDesc@@@Z=@InsertUnique@16")
#pragma comment(linker, "/alternatename:?reserve@?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@QAEXI@Z=@Reserve@12")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@QAEPAVCDisplayModeDesc@@PAV3@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?GetColourDepth@CPixelFormat@@QBEKXZ=@ColourDepth@4")

#define CHECK(x) if (!(x)) { printf("009c02d0_TEST FAIL: %s\n", #x); return 1; }

int main()
{
    static unsigned char manager[0x2cc]; static long formats[2] = { 1, 3 };
    for (int i = 0; i < 8; ++i) g_slots[i] = (void*)WrongSlot;
    g_slots[6] = (void*)ModeCount; g_slots[7] = (void*)EnumModes;
    *(void**)(manager + 0x54) = g_d3d; *(long**)(manager + 0x298) = formats; *(long**)(manager + 0x29c) = formats + 2; *(long**)(manager + 0x2a0) = formats + 2;
    static const SValue expect[4] = { { 640, 480, 16, 60 }, { 800, 600, 16, 85 }, { 800, 600, 32, 75 }, { 1024, 768, 16, 60 } };     // sorted, each once, the limits included
    static SValue old[2];
    for (int run = 0; run < 2; ++run) {                                           // run 1: reserve makes no room
        SValue* modes[3] = { old, old + 2, old + 2 };
        g_grow = run == 0; g_inserts = g_refused = g_freed_count = g_erases = 0;
        Row(manager, 0, modes, 640, 480, 1024, 768);
        CHECK(g_wrong == 0 && g_erases == 1 && g_reserved == 4 && g_inserts == 6 && g_refused == 2 && g_tree_ok);
        CHECK(modes[1] - modes[0] == 4 && memcmp(modes[0], expect, sizeof expect) == 0 && modes[2] - modes[0] == 4);
        CHECK(TreeFreed() && g_freed_count == 5 + run && Freed(old) == run);
        CHECK(manager[0] == 0 && *(long**)(manager + 0x298) == formats);
    }
    SValue* modes[3] = { old, old + 2, old + 2 };
    g_grow = true; g_inserts = g_freed_count = g_erases = 0;
    Row(manager, 0, modes, 2000, 2000, 4000, 4000);                               // nothing fits: the old entries go all the same
    CHECK(g_inserts == 0 && g_erases == 1 && g_reserved == 0 && modes[0] == modes[1] && g_freed_count == 1);
    printf("009c02d0_TEST PASS\n");
    return 0;
}
