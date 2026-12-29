// Links the row's object: CAIStateGroup_MinionGuardFollowPlayer::OnReplace. The village of the creature forgets the guard that follows the player (+0xBD) and lets the
// next one come (+0xC8) at the frame of the world plus FramesBetweenGuardSnoopNightShops (night, +0x100 of the definition) or FramesBetweenGuardSnoop (+0xFC); the
// reference of the definition is given back. The functions of the engine are bound here.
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
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
static long g_ifaces[8][2]; static int g_ifaceCount;
static void Interface(unsigned char* thing, long (*map)[2], int n, const long* types, void* const* components)      // the interface map (+0x44) of a thing and its bits (+0x20)
{
    int i; std::memset(thing + 0x20, 0, 0x24); At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = map + n;
    for (i = 0; i < n; ++i) { map[i][0] = types[i]; map[i][1] = (long)components[i]; thing[0x20 + types[i] / 8] |= 1 << (types[i] % 8); }
}
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?OnReplace@CAIStateGroup_MinionGuardFollowPlayer@@UAEXXZ")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:?IsNightTime@CTCVillage@@QBE_NXZ=@IsNight@8")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@VillageOf@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingAICreature@@@@6B@")
static unsigned char g_village[0x100], g_thing[0x100]; static char g_member, g_world; static long g_frame; static bool g_night;
extern "C" void* __fastcall VillageOf(void* self, int) { CHECK(self == &g_member); return g_village; }
extern "C" bool __fastcall IsNight(void* self, int) { CHECK(self == g_village && g_gone == 1); return g_night; }
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(*(long*)self == 0x5A5A5A5A && ((void**)self)[1] != 0); return &g_world; }
extern "C" long __fastcall Frame() { return g_frame; }
int main()
{
    static const long types[3][3] = { { 0x23, 0x24, 0x90 }, { 2, 0x23, 0x24 }, { 1, 9, 0x23 } }; void *table[4], *parts[3], *brain[8], *self[4]; long def[0x44]; int c, i; unsigned char was[0x100];
    for (i = 0; i < 4; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef;
    for (c = 0; c < 12; ++c) {
        int k = c >> 2; bool held = (c & 2) != 0; g_night = (c & 1) != 0; g_frame = 1000 + c; for (i = 0; i < 3; ++i) parts[i] = types[k][i] == 0x23 ? (void*)&g_member : (void*)&g_world;
        std::memset(g_thing, 0x5A, sizeof(g_thing)); Interface(g_thing, g_ifaces, 3, types[k], parts); for (i = 0; i < 8; ++i) brain[i] = 0; brain[6] = g_thing; for (i = 0; i < 4; ++i) self[i] = (void*)0x5A5A5A5A; self[1] = brain;
        for (i = 0; i < 0x44; ++i) def[i] = 100000 + i; def[0] = (long)table; def[1] = held; def[0xFC / 4] = 300; def[0x100 / 4] = 70;
        std::memset(g_village, 0x5A, sizeof(g_village)); At<void*>(g_village, 0x94) = def; std::memcpy(was, g_village, sizeof(was)); At<void*>(was, 0xC1) = 0; At<long>(was, 0xC8) = g_frame + (g_night ? 70 : 300);
        g_made = g_set = g_gone = g_deletes = 0; def[1] = held + 1;                      // the village holds one reference
        Row(self, 0);
        CHECK(std::memcmp(was, g_village, sizeof(was)) == 0); CHECK(g_made == 1 && g_set == 2 && g_gone == 1 && def[1] == held + 1 && g_deletes == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0090c670_TEST PASS\n");
    return 0;
}
