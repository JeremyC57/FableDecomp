// Links the row's object: CTCTavernTable::OnInitialActivate. For every free action point "DUMMY_POINT_TANKARD_" the number behind the name (+0x54 its length)
// gives the seat; the four lists grow when the seat is new; a table that sets tankards out (byte +0x25 of its definition) gets one made at the point, with its
// orientation, creator and owner, else the pointer is emptied; then the seat is free and nobody sits. The engine is bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { char *first, *last, *end; };
static int g_made = 0, g_set = 0, g_gone = 0, g_deleted = 0; static void* g_baseTable[4]; static const void* g_lastGone = 0;
extern "C" void* PointerTable[]; extern "C" void* ThingTable[];
extern "C" Ptr* __fastcall BaseMake(Ptr* self, int) { ++g_made; self->Table = g_baseTable; self->Item = 0; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(self->Table == PointerTable || self->Table == ThingTable); ++g_set; self->Item = item; }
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
struct Text { const char* Data; long Length; }; struct Turned { float V[6]; };
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?OnInitialActivate@CTCTavernTable@@UAEXXZ")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z=@PointerDelete@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextFrom@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextMake@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z=@FillBool@20")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@QAEXPAPAVCThingAICreature@@IABQAV3@@Z=@FillOccupants@20")
#pragma comment(linker, "/alternatename:?SetPOwner@CTCOwnedEntity@@QAEXPAVCThing@@@Z=@SetOwner@12")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
#pragma comment(linker, "/alternatename:?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z=@Create@24")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@MainPlayer@8")
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@PlayersOf@8")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
#pragma comment(linker, "/alternatename:?GetTankardName@CTCTavernTable@@QAE?AVCCharString@@XZ=@TankardName@12")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:?resize@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXI@Z=@Resize@12")
#pragma comment(linker, "/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=@ToNumber@4")
#pragma comment(linker, "/alternatename:?GetSubString@CCharString@@QBE?AV1@KK@Z=@SubString@20")
#pragma comment(linker, "/alternatename:?GetName@CTCNamedUserActionPoints@@QAEXJAAVCCharString@@@Z=@NameOf@16")
#pragma comment(linker, "/alternatename:?GetFreeNamedActionPoint@CTCNamedUserActionPoints@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@VCCharString@@AAJJ_N@Z=@FreePoint@36")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingObject@@@@6B@")
#pragma comment(linker, "/alternatename:_ThingTable=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")
enum { SEATS = 8 }; static unsigned char g_self[0x60], g_thing[0x100], g_tankards[SEATS][0x100], g_seats[SEATS + 4]; static Ptr g_tankardRoom[SEATS + 2], g_foodRoom[SEATS + 2]; static void* g_occupants[SEATS + 2]; static char g_points, g_manager, g_players; static void* g_world[8]; static long g_player[16];
static long g_parts[SEATS + 1][3][2]; static unsigned char g_tankardParts[SEATS][0x40], g_created[SEATS][0x20]; static char g_owned[SEATS]; static void* g_physics[SEATS][2]; static int g_round, g_rounds, g_seatOf[SEATS], g_makes, g_owners, g_turns, g_adds, g_live; static Def g_base, g_table; static long g_index = 4711; static Text g_texts[SEATS]; static char g_names[SEATS][32]; static long g_defsAsked;
static float At3(int i, int k) { return 10.0f * i + k; } static Text g_defName = { "BeerTankard", 11 };
static long* __fastcall FindSub(Def* self, int, const char** name) { CHECK(self == &g_base && std::strcmp(*name, "CTavernTableDef") == 0); return &g_index; }
extern "C" Def** __fastcall DefOf(void* self, int, Def** result, long index) { CHECK(self == &g_manager && index == 4711); ++g_table.References; *result = &g_table; return result; }
extern "C" Text** __fastcall TextMake(Text** self, int) { ++g_live; *self = 0; return self; }
extern "C" void __fastcall TextGone(void* self, int) { --g_live; At<void*>(self, 0) = 0; }
extern "C" void* __fastcall TextFrom(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_live; *self = text; return self; }
extern "C" bool __fastcall FreePoint(void* self, int, void* thing, float* pos, Turned* turned, const char* name, long* index, long after, bool reserve)
{
    int k; CHECK(self == &g_points && thing == g_thing && std::strcmp(name, "DUMMY_POINT_TANKARD_") == 0 && after == 0 && !reserve); --g_live; CHECK(g_live == 0); if (g_round == g_rounds) return false;
    for (k = 0; k < 3; ++k) pos[k] = At3(g_round, k); for (k = 0; k < 6; ++k) turned->V[k] = At3(g_round, k) + 100; *index = 70 + g_round++; return true;
}
extern "C" void __fastcall NameOf(void* self, int, long index, Text** name) { int i = index - 70; CHECK(self == &g_points && i == g_round - 1 && *name == 0); std::strcpy(g_names[i], "DUMMY_POINT_TANKARD_"); g_names[i][20] = (char)('1' + g_seatOf[i]); g_names[i][21] = 0; g_texts[i].Data = g_names[i]; g_texts[i].Length = 21; *name = g_texts + i; }
extern "C" const char** __fastcall SubString(Text* const* self, int, const char** result, unsigned long from, unsigned long to) { CHECK(from == 20 && to == 21); ++g_live; *result = (*self)->Data + from; return result; }
extern "C" long __fastcall ToNumber(const char* const* text) { CHECK((*text)[1] == 0); return **text - '0'; }
extern "C" void __fastcall Resize(Vec* self, int, unsigned int count) { Ptr* p = (Ptr*)self->last; CHECK((void*)self == g_self + 0x1C || (void*)self == g_self + 0x28); while (p < (Ptr*)self->first + count) { p->Table = PointerTable; p->Item = Thing(9); ++p; } self->last = (char*)((Ptr*)self->first + count); }
extern "C" void __fastcall FillBool(Vec* self, int, char* at, unsigned int count, const bool* value) { CHECK((void*)self == g_self + 0x34 && at == self->last && !*value); std::memset(at, 0, count); self->last += count; }
extern "C" void __fastcall FillOccupants(Vec* self, int, void** at, unsigned int count, void* const* value) { CHECK((void*)self == g_self + 0x10 && (char*)at == self->last && *value == 0); std::memset(at, 0, count * 4); self->last += 4 * count; }
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(self == g_self); return g_world; }
extern "C" void* __fastcall TankardName(void* self, int, Text** result) { CHECK(self == g_self); ++g_live; *result = &g_defName; return result; }
extern "C" long __fastcall IndexOf(void* self, int, Text* const* name) { CHECK(self == &g_manager && *name == &g_defName); return 555; }
extern "C" void* __fastcall PlayersOf(void* self, int) { CHECK(self == g_self); return &g_players; }
extern "C" void* __fastcall MainPlayer(void* self, int) { CHECK(self == &g_players); return g_player; }
extern "C" void* __fastcall Create(long def, const float* pos, long player, const void* turned, unsigned long flags, const char* const* name) { int k; CHECK(def == 555 && player == 33 && turned == 0 && flags == 0 && **name == 0); for (k = 0; k < 3; ++k) CHECK(pos[k] == At3(g_round - 1, k)); ++g_makes; return g_tankards[g_round - 1]; }
extern "C" void* __fastcall AddTC(void* self, int, const char* const* name, bool flag, const void* params)
{ bool owned = std::strcmp(*name, "CTCOwnedEntity") == 0; int i = g_round - 1; CHECK(self == g_tankards[i] && !flag && params == 0 && (owned ? g_adds % 2 == 1 : g_adds % 2 == 0 && std::strcmp(*name, "CTCCreatedEntity") == 0)); ++g_adds; if (!owned) g_tankards[i][0x26] |= 4; return owned ? (void*)(g_owned + i) : g_created[i]; }
extern "C" void __fastcall SetOwner(void* self, int, void* thing) { CHECK(self == g_owned + g_round - 1 && thing == g_thing); ++g_owners; }
static void __fastcall Turn(void* self, int, const Turned* turned) { int k; CHECK(self == g_physics[g_round - 1]); for (k = 0; k < 6; ++k) CHECK(turned->V[k] == At3(g_round - 1, k) + 100); ++g_turns; }
int main()
{
    void *table[24], *physics[96], *parts[3]; static const long own[2] = { 0x2E, 0x90 }, theirs[3] = { 5, 0x32, 0xBA }; static const int orders[5][4] = { { 0, 1, 2, 3 }, { 3, 2, 1, 0 }, { 2, 0, 3, 1 }, { 1, 1, 0, 6 }, { 5, 0, 5, 2 } }; int c, i, k;
    for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; for (i = 0; i < 96; ++i) physics[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub; physics[0x12C / 4] = (void*)Turn; g_world[4] = &g_manager; g_player[0x28 / 4] = 33;
    for (c = 0; c < 5 * 5 * 2 * 3 * 2; ++c) {
        int order = c % 5, before = c / 25 % 2 ? 0 : c / 5 % 3, most = 0, first = c / 50 % 3; bool out = c / 150 % 2 != 0, plain = c % 3 == 0; g_rounds = c / 5 % 5; int last[SEATS]; if (g_rounds && before > orders[order][0]) before = orders[order][0];       // a list that kept its seats would be written past the emptied ones
        std::memset(g_self, 0x5A, sizeof(g_self)); std::memset(g_thing, 0x5A, sizeof(g_thing)); parts[0] = &g_points; parts[1] = &g_manager; Interface(g_thing, g_parts[SEATS], 2, own, parts); At<void*>(g_thing, 0x70) = &g_base; At<void*>(g_self, 4) = g_thing; At<long>(g_self, 0x54) = 20;
        std::memset(&g_base, 0, sizeof(Def)); std::memset(&g_table, 0, sizeof(Def)); g_base.Table = g_table.Table = table; g_base.References = 5; g_base.Manager = &g_manager; g_table.References = first; At<char>(&g_table, 0x25) = out;
        for (i = 0; i < SEATS + 2; ++i) { g_tankardRoom[i].Table = g_foodRoom[i].Table = i < before ? PointerTable : 0; g_tankardRoom[i].Item = g_foodRoom[i].Item = Thing(20 + i); g_occupants[i] = (void*)0x5A5A5A5A; g_seats[i] = 1; last[i % SEATS] = -1; }
        At<Ptr*>(g_self, 0x1C) = g_tankardRoom; At<Ptr*>(g_self, 0x20) = g_tankardRoom + before; At<Ptr*>(g_self, 0x28) = g_foodRoom; At<Ptr*>(g_self, 0x2C) = g_foodRoom + before; At<void*>(g_self, 0x34) = g_seats; At<void*>(g_self, 0x38) = g_seats + before; At<void**>(g_self, 0x10) = g_occupants; At<void**>(g_self, 0x14) = g_occupants + before;
        for (i = 0; i < SEATS; ++i) { std::memset(g_tankards[i], 0x5A, 0x100); std::memset(g_tankardParts[i], 0x5A, 0x40); std::memset(g_created[i], 0, 0x20); At<void*>(g_created[i], 0xC) = ThingTable; parts[0] = &g_manager; parts[1] = g_created[i]; parts[2] = plain ? 0 : g_tankardParts[i]; Interface(g_tankards[i], g_parts[i], 3, theirs, parts); g_tankards[i][0x26] = 0; g_tankards[i][0x91] = 0x58; if (c % 7 == 0) g_tankards[i][0x37] = 0; g_physics[i][0] = physics; At<void*>(g_tankards[i], 0x60) = g_physics[i]; }
        for (i = 0; i < g_rounds; ++i) { g_seatOf[i] = orders[order][i]; last[g_seatOf[i]] = i; if (g_seatOf[i] >= most) most = g_seatOf[i] + 1; }
        g_round = g_makes = g_owners = g_turns = g_adds = g_live = g_made = g_set = g_gone = g_deleted = g_deletes = 0; g_strings = g_stringsGone = 0;
        Row(g_self, 0);
        CHECK(g_round == g_rounds && g_live == 0 && g_deleted + g_gone == g_made + before); CHECK(g_self[0xC] == 0 && At<long>(g_self, 0x40) == 0 && g_self[0xD] == 0x5A && At<long>(g_self, 0x44) == 0x5A5A5A5A); CHECK(g_makes == (out ? g_rounds : 0) && g_owners == g_makes && g_turns == g_makes && g_adds == 2 * g_makes); CHECK(g_table.References == first && g_deletes == (first ? 0 : g_rounds));
        k = most > before ? most : before; CHECK(At<unsigned char*>(g_self, 0x38) == g_seats + k && At<void**>(g_self, 0x14) == g_occupants + k); CHECK(At<Ptr*>(g_self, 0x20) == g_tankardRoom + (most > before ? most : 0));
        for (i = 0; i < SEATS; ++i) {
            int r = last[i]; if (r >= 0 && most > before) CHECK(Is(g_tankardRoom[i], out ? g_tankards[r] : 0) && Is(g_foodRoom[i], 0)); if (r >= 0) CHECK(g_seats[i] == 0 && g_occupants[i] == 0);
            if (r < 0 && most > before && i >= before && i < most) CHECK(Is(g_tankardRoom[i], Thing(9)) && Is(g_foodRoom[i], Thing(9)) && g_seats[i] == 0 && g_occupants[i] == 0);
            if (i < g_makes) { bool own_ = c % 7 != 0 && !plain; CHECK(At<void*>(g_created[i], 0x10) == g_thing && g_tankards[i][0x91] == 0x5A); for (k = 0; k < 6; ++k) if (own_) CHECK(At<float>(g_tankardParts[i], 0x10 + 4 * k) == At3(i, k) + 100); for (k = 0; k < 3; ++k) if (own_) CHECK(At<float>(g_tankardParts[i], 0x28 + 4 * k) == At3(i, k)); if (!own_) CHECK(At<long>(g_tankardParts[i], 0x10) == 0x5A5A5A5A && At<long>(g_tankardParts[i], 0x28) == 0x5A5A5A5A); }
        }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007b90f0_TEST PASS\n");
    return 0;
}
