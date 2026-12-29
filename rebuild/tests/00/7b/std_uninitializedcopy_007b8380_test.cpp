// Links the row's object: std::__uninitialized_copy over CIntelligentPointer<CThingObject>. Every pointer is made in raw memory in order: the base constructor, its
// own table, then the item of the source; the end of the copies is returned. The three members of CBaseIntelligentPointer and the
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
extern "C" Ptr* __fastcall Row(Ptr* first, Ptr* last, Ptr* result, const void* tag);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@16=??$__uninitialized_copy@PAV?$CIntelligentPointer@VCThingObject@@@@PAV1@@std@@YIPAV?$CIntelligentPointer@VCThingObject@@@@PAV1@00ABU__false_type@0@@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=@PointerDelete@12")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingObject@@@@6B@")
int main()
{
    Ptr source[4], out[5]; int i; char tag = 0;
    std::memset(out, 0xCD, sizeof(out)); for (i = 0; i < 4; ++i) { source[i].Table = 0; source[i].Item = i == 2 ? 0 : Thing(i); }
    CHECK(Row(source, source, out, &tag) == out && g_made == 0);
    CHECK(Row(source, source + 4, out, &tag) == out + 4 && g_made == 4 && g_set == 4 && g_gone == 0 && g_deleted == 0);
    for (i = 0; i < 4; ++i) CHECK(Is(out[i], source[i].Item) && source[i].Item == (i == 2 ? 0 : Thing(i)) && source[i].Table == 0);
    CHECK(out[4].Table == (void**)0xCDCDCDCD && out[4].Item == (void*)0xCDCDCDCD);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007b8380_TEST PASS\n");
    return 0;
}
