// Links the row's object: CTCVillage::SetGuardFollowingPlayer. The creature goes into GuardFollowingPlayer at +0xBD through a pointer made on the stack (its own table, the item set),
// which is destroyed afterwards. The members of CBaseIntelligentPointer are bound here.
// The row is the file of OnReplace 0x0090C670; what only that function calls is bound to Never.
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
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(g_gone == 0 && self->Table == (g_set ? (void**)0x5A5A5A5A : PointerTable)); ++g_set; self->Item = item; }
extern "C" void __fastcall BaseGone(Ptr* self, int) { ++g_gone; g_lastGone = self; self->Table = 0; }
static void* Thing(int i) { return (void*)(0x1000 + i * 0x10); }
static bool Is(const Ptr& p, void* item) { return p.Table == PointerTable && p.Item == item; }
extern "C" void __fastcall Row(void* self, int, void* creature);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?SetGuardFollowingPlayer@CTCVillage@@QAEXPAVCThingAICreature@@@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_Never")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsNightTime@CTCVillage@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingAICreature@@@@6B@")
int main()
{
    static unsigned char self[256], was[256]; static void* creature; int i, c;   // static: the word above the argument on the stack is not the creature
    for (c = 0; c < 2; ++c) {
        if (c) creature = 0; else creature = Thing(3); std::memset(self, 0x5A, sizeof(self)); std::memset(was, 0x5A, sizeof(was)); g_made = g_set = g_gone = 0;
        Row(self, 0, creature); std::memcpy(was + 189 + 4, &creature, 4);
        for (i = 0; i < 256; ++i) CHECK(self[i] == was[i]);
        CHECK(g_made == 1 && g_set == 2 && g_gone == 1 && g_lastGone != self + 189);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0090c780_TEST PASS\n");
    return 0;
}
