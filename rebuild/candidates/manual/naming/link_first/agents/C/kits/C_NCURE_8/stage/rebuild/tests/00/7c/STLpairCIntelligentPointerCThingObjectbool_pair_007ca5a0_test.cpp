// Links the row's object: std::pair<CIntelligentPointer<CThingObject>, bool>(const first&, const second&). The pointer is made (base constructor, its own table, the item
// of the source), then the bool is copied to +8. The three members of CBaseIntelligentPointer and the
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
extern "C" void* __fastcall Row(void* self, int, const Ptr* first, const bool* second);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@16=??0?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@QAE@ABV?$CIntelligentPointer@VCThingObject@@@@AB_N@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=@PointerDelete@12")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingObject@@@@6B@")
int main()
{
    int i; for (i = 0; i < 4; ++i) {
        unsigned char out[16]; Ptr source = { 0, i & 1 ? Thing(i) : 0 }; bool flags[2]; flags[0] = i >= 2; flags[1] = i < 2; std::memset(out, 0xCD, sizeof(out)); g_made = g_set = 0;
        CHECK(Row(out, 0, &source, flags) == out); CHECK(Is(*(Ptr*)out, source.Item) && out[8] == (i >= 2) && out[9] == 0xCD && g_made == 1 && g_set == 1 && g_gone == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007ca5a0_TEST PASS\n");
    return 0;
}
