// Links the row's object: std::vector<CIntelligentPointer<CThingObject> >::push_back. Room in the block: the pointer is made behind the last one; no room:
// _M_insert_overflow(finish, value, tag, 1, true) (bound here). The three members of CBaseIntelligentPointer and the
// destructor are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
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
extern "C" void __fastcall Row(Vec* self, int, const Ptr* value);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?push_back@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingObject@@@@@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=@PointerDelete@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThingObject@@@@ABV3@ABU__false_type@2@I_N@Z=@Grow@28")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingObject@@@@6B@")
static int g_grown = 0; static const void *g_self, *g_at, *g_value; static unsigned int g_n; static bool g_atEnd;
extern "C" void __fastcall Grow(Vec* self, int, Ptr* position, const Ptr* value, const void*, unsigned int n, bool atEnd) { ++g_grown; g_self = self; g_at = position; g_value = value; g_n = n; g_atEnd = atEnd; }
int main()
{
    Ptr e[4]; Vec v; int i; std::memset(e, 0xCD, sizeof(e)); v.first = v.last = (char*)e; v.end = (char*)(e + 3);
    for (i = 0; i < 3; ++i) {
        Ptr value = { 0, Thing(i) }; Row(&v, 0, &value);
        CHECK(g_grown == 0 && g_made == i + 1 && g_set == i + 1 && Is(e[i], Thing(i)) && value.Item == Thing(i)); CHECK(v.first == (char*)e && v.last == (char*)(e + i + 1) && v.end == (char*)(e + 3));
    }
    { Ptr value = { 0, Thing(3) }; Row(&v, 0, &value); CHECK(g_grown == 1 && g_self == &v && g_at == e + 3 && g_value == &value && g_n == 1 && g_atEnd && g_made == 3); }
    CHECK(v.last == (char*)(e + 3) && e[3].Table == (void**)0xCDCDCDCD);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007bab60_TEST PASS\n");
    return 0;
}
