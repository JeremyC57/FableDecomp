// Behaviour test for 0x009C05C0 CDisplayManager::EnumerateAntiAliasingModes(CArray<ESurfaceMultisampleType>&), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long SValue;                                                              // ESurfaceMultisampleType
static bool Less(const SValue& a, const SValue& b) { return a < b; }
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

extern "C" const long g_formats[4][9] = { { 60 }, { 61 }, { 62 }, { 63 } };      // GD3DFormats: 0x24 bytes each, the D3DFORMAT first
static int g_wrong = 0, g_asked = 0;
static void* g_slots[12]; static void* g_d3d[1] = { g_slots };
static long __stdcall WrongSlot(void*) { ++g_wrong; return 0; }
static long __stdcall CheckMultiSample(void* self, unsigned int adapter, long device_type, long format, long windowed, long type, void* quality)          // slot 11
{
    ++g_asked;
    if (self != g_d3d || adapter != 0 || device_type != 5 || windowed != 0 || quality != 0) ++g_wrong;
    if (format == 63) return type == 8 || type == 2 || type == 0 ? 0 : (long)0x8876086A;
    if (format == 61) return type == 4 || type == 2 ? 0 : type == 6 ? 1 : (long)0x8876086A;     // 1 is not D3D_OK
    ++g_wrong; return -1;
}
extern "C" void __fastcall Row(void* self, void*, SValue** types);
#pragma comment(linker, "/alternatename:@Row@12=?EnumerateAntiAliasingModes@CDisplayManager@@QAEXAAV?$CArray@W4ESurfaceMultisampleType@@@@@Z")
#pragma comment(linker, "/alternatename:?GD3DFormats@@3QBVCD3DFormatInfo@@B=_g_formats")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@W4ESurfaceMultisampleType@@W41@U?$_Identity@W4ESurfaceMultisampleType@@@std@@U?$less@W4ESurfaceMultisampleType@@@3@V?$allocator@W4ESurfaceMultisampleType@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@W4ESurfaceMultisampleType@@U?$_Nonconst_traits@W4ESurfaceMultisampleType@@@std@@@std@@_N@2@ABW4ESurfaceMultisampleType@@@Z=@InsertUnique@16")
#pragma comment(linker, "/alternatename:?reserve@?$vector@W4ESurfaceMultisampleType@@V?$allocator@W4ESurfaceMultisampleType@@@std@@@std@@QAEXI@Z=@Reserve@12")

#define CHECK(x) if (!(x)) { printf("009c05c0_TEST FAIL: %s\n", #x); return 1; }

int main()
{
    static unsigned char manager[0x2cc]; static long formats[2] = { 3, 1 }; static long asked[6] = { 8, 6, 4, 2, 0, 3 };
    for (int i = 0; i < 12; ++i) g_slots[i] = (void*)WrongSlot;
    g_slots[11] = (void*)CheckMultiSample;
    *(void**)(manager + 0x54) = g_d3d; *(long*)(manager + 0x5c) = 5;
    *(long**)(manager + 0x298) = formats; *(long**)(manager + 0x29c) = formats + 2;       // BackBufferFormats
    *(long**)(manager + 0x2a4) = asked; *(long**)(manager + 0x2a8) = asked + 6;           // MultisampleTypes
    static const long expect[4] = { 0, 2, 4, 8 };                                 // sorted, each once
    static long old[1];
    for (int run = 0; run < 2; ++run) {                                           // run 1: reserve makes no room
        SValue* types[3] = { old, old + 1, old + 1 };
        old[0] = 99; g_grow = run == 0; g_inserts = g_refused = g_freed_count = g_asked = 0;
        Row(manager, 0, types);
        CHECK(g_wrong == 0 && g_asked == 12 && g_reserved == 4 && g_inserts == 5 && g_refused == 1 && g_tree_ok);
        CHECK(types[1] - types[0] == 4 && memcmp(types[0], expect, sizeof expect) == 0 && types[2] - types[0] == 4);
        CHECK(TreeFreed() && (run ? Freed(old) == 1 : g_freed_count == 5));
    }
    SValue* types[3] = { old, old + 1, old + 1 };
    *(long**)(manager + 0x29c) = formats; g_grow = true; g_inserts = g_freed_count = g_asked = 0;
    Row(manager, 0, types);                                                       // no format: the old entries go all the same
    CHECK(g_asked == 0 && g_inserts == 0 && g_reserved == 0 && types[0] == types[1] && g_freed_count == 1);
    printf("009c05c0_TEST PASS\n");
    return 0;
}
