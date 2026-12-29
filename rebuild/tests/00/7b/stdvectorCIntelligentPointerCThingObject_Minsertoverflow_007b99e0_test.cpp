// Links the row's object: std::vector<CIntelligentPointer<CThingObject> >::_M_insert_overflow. A new block for size + max(size, n) pointers takes the ones before
// the position, n copies of the value and, unless atEnd, the ones behind it; the old ones are destroyed through their table, the old block is freed.
// The three members of CBaseIntelligentPointer and the
// destructor are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { char *first, *last, *end; };
static int g_made = 0, g_set = 0, g_gone = 0, g_deleted = 0; static void* g_baseTable[4]; static const void* g_lastGone = 0;
extern "C" void* PointerTable[]; extern "C" void* __fastcall PointerDelete(Ptr* self, int, unsigned int flags);
extern "C" Ptr* __fastcall BaseMake(Ptr* self, int) { ++g_made; self->Table = g_baseTable; self->Item = 0; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(self->Table == PointerTable); ++g_set; self->Item = item; }
extern "C" void __fastcall BaseGone(Ptr* self, int) { ++g_gone; g_lastGone = self; self->Table = 0; }
extern "C" void* __fastcall PointerDelete(Ptr* self, int, unsigned int flags) { CHECK(flags == 0 && self->Table == PointerTable); ++g_deleted; self->Table = 0; return self; }
static void* Thing(int i) { return (void*)(0x1000 + i * 0x10); }
static bool Is(const Ptr& p, void* item) { return p.Table == PointerTable && p.Item == item; }
extern "C" void __fastcall Row(Vec* self, int, Ptr* position, const Ptr* value, const void* tag, unsigned int n, bool atEnd);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingObject@@@@ABV3@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=@PointerDelete@12")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingObject@@@@6B@")
int main()
{
    static const struct { int size, spare, at, n; bool atEnd; } cases[] = { { 3, 0, 1, 1, false }, { 3, 1, 2, 5, false }, { 4, 0, 4, 1, true }, { 4, 0, 0, 1, false }, { 0, 0, 0, 1, true }, { 3, 6, 1, 2, true }, { 0, 0, 0, 0, true } };
    int c, i; char tag = 0; Ptr value = { PointerTable, Thing(90) };
    for (c = 0; c < 7; ++c) {
        int size = cases[c].size, at = cases[c].at, n = cases[c].n, room = size + (size > n ? size : n), behind = cases[c].atEnd ? 0 : size - at, before = Live();
        Vec v = { 0, 0, 0 }; Ptr* e = 0;
        if (size) { e = (Ptr*)malloc((size + cases[c].spare) * sizeof(Ptr)); v.first = (char*)e; v.last = (char*)(e + size); v.end = (char*)(e + size + cases[c].spare); }
        for (i = 0; i < size; ++i) { e[i].Table = PointerTable; e[i].Item = Thing(i); }
        g_made = g_set = g_gone = g_deleted = 0;
        Row(&v, 0, e + at, &value, &tag, n, cases[c].atEnd);
        e = (Ptr*)v.first;
        CHECK(room ? IsBlock(e, room * sizeof(Ptr)) : e == 0); CHECK(v.last == (char*)(e + at + n + behind) && v.end == (char*)(e + room));
        for (i = 0; i < at; ++i) CHECK(Is(e[i], Thing(i)));
        for (i = 0; i < n; ++i) CHECK(Is(e[at + i], Thing(90)));
        for (i = 0; i < behind; ++i) CHECK(Is(e[at + n + i], Thing(at + i)));
        CHECK(g_made == at + n + behind && g_set == g_made && g_deleted + g_gone == size); CHECK(Live() == before + (room != 0) && g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007b99e0_TEST PASS\n");
    return 0;
}
