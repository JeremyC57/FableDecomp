// Links the row's object: CTCSolidToThing::RemoveThingNotSolidTo. The pointers to the thing are taken out of NotSolidToThings (+0xC): the others move forward in their order and the rest
// goes to erase(first, last), bound here with the members of CBaseIntelligentPointer; the pointer made for the comparison is destroyed at the end.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { char *first, *last, *end; };
static int g_made = 0, g_set = 0, g_gone = 0, g_deleted = 0; static void* g_baseTable[4]; static const void* g_lastGone = 0;
extern "C" void* PointerTable[]; 
extern "C" Ptr* __fastcall BaseMake(Ptr* self, int) { ++g_made; self->Table = g_baseTable; self->Item = 0; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(self->Table == PointerTable); ++g_set; self->Item = item; }
extern "C" void __fastcall BaseGone(Ptr* self, int) { ++g_gone; g_lastGone = self; self->Table = 0; }
static void* Thing(int i) { return (void*)(0x1000 + i * 0x10); }
static bool Is(const Ptr& p, void* item) { return p.Table == PointerTable && p.Item == item; }
extern "C" void __fastcall Row(void* self, int, void* thing);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?RemoveThingNotSolidTo@CTCSolidToThing@@QAEXPBVCThing@@@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?erase@?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@$$CBVCThing@@@@PAV3@0@Z=@EraseRange@16")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")
static int g_erased = 0; static const void *g_self, *g_first, *g_last;
extern "C" Ptr* __fastcall EraseRange(Vec* self, int, Ptr* first, Ptr* last) { ++g_erased; g_self = self; g_first = first; g_last = last; CHECK(g_gone == 0); return first; }
int main()
{
    int bits, i, n;
    for (n = 0; n <= 5; ++n) for (bits = 0; bits < (1 << n); ++bits) {                       // every choice of places that hold the thing
        static unsigned long self[64]; Ptr e[6]; Vec* v = (Vec*)((char*)self + 12); int kept = 0; std::memset(self, 0x5A, sizeof(self));
        for (i = 0; i < 6; ++i) { e[i].Table = PointerTable; e[i].Item = i < n && (bits >> i & 1) ? Thing(50) : Thing(i); }
        v->first = (char*)e; v->last = (char*)(e + n); v->end = (char*)(e + 6); g_made = g_set = g_gone = g_erased = 0;
        Row(self, 0, Thing(50));
        for (i = 0; i < n; ++i) if (!(bits >> i & 1)) { CHECK(e[kept].Item == Thing(i)); ++kept; }
        CHECK(g_erased == 1 && g_self == v && g_first == e + kept && g_last == e + n); CHECK(g_made == g_gone && g_lastGone != 0 && e[5].Item == Thing(5));
        CHECK(v->first == (char*)e && v->last == (char*)(e + n) && v->end == (char*)(e + 6));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00770f20_TEST PASS\n");
    return 0;
}
