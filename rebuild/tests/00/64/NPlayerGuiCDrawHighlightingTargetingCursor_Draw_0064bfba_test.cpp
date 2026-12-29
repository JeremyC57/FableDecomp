// Behaviour test for 0x0064BFBA: NPlayerGui::CDrawHighlightingTargetingCursor::Draw(info) -- the glow of the targeted thing and the two borders beside it
// Drawn cases: no thing, the same one, another one; every kind of thing and of component that decides the cursor; glow steps; the borders for the three player modes and a switched-off profile. The copy of the lookup is called alone, too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#pragma warning(disable: 4101 4035)
static void LogF(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); if (strlen(g_log) + strlen(line) + 2 < sizeof g_log) Log(line); }
struct Text { char Chars[120]; }; static int g_strings;                   // the text object behind a CCharString; how many CCharStrings live
static void NewText(Text** self, const char* text) { Text* t = (Text*)malloc(sizeof(Text)); strcpy(t->Chars, text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free(*self); *self = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void* g_defTable[16]; static char g_defs[3][0xC0]; static long g_others;   // definitions by number; what others hold of each
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall DeleteDefinition(void* d) { LogF("gone%d", ((char*)d - g_defs[0]) / 0xC0); }
static void SetDefinitions(long others)
{
    int i; g_others = others; for (i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)DeleteDefinition; memset(g_defs, 0, sizeof g_defs);
    for (i = 0; i < 3; ++i) { At<void*>(g_defs[i], 0) = g_defTable; At<long>(g_defs[i], 4) = others; }
}
static bool DefinitionsFree() { for (int i = 0; i < 3; ++i) if (At<long>(g_defs[i], 4) != g_others) return false; return true; }

static char g_want[8192]; static void Want(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); strcat(g_want, line); strcat(g_want, " "); }

extern "C" void __fastcall Function(void* self, void*, void* info);
#pragma comment(linker, "/alternatename:@Function@12=?Draw@CDrawHighlightingTargetingCursor@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z")
struct Float2 { float X, Y; }; struct Box { float L, T, R, B; }; struct Size { long X, Y; }; struct Pointer { void* Table; char* Item; };
static char g_self[0x48], g_players[8], g_player[8], g_creature[0x60], g_targeting[8], g_gui[0x900], g_world[0x100], g_profile[0x140], g_bank[8], g_engine[8], g_info[0x40], g_handles[16], g_shop[8], g_manager[8];
static char g_things[2][0xA0]; static void* g_table[64]; static int g_mode, g_pointers, g_sprites; static char* g_target;
extern "C" { void* g_display; }
struct Component { long Type; char* Object; };                             // the components of a thing, in the order of their types
static Component g_components[3][12]; static char g_objects[3][12][0x90]; static long g_info1[1];
static char* Owner(int k) { return k == 2 ? g_creature : g_things[k]; }
static void SetComponents(int k) { At<Component*>(Owner(k), 0x44) = At<Component*>(Owner(k), 0x48) = g_components[k]; memset(g_objects[k], 0, sizeof g_objects[k]); }
static char* Add(int k, long type) { Component*& end = At<Component*>(Owner(k), 0x48); end->Type = type; return (end++)->Object = g_objects[k][end - g_components[k]]; }
static char* Find(int k, long type) { for (Component* c = g_components[k]; c != At<Component*>(Owner(k), 0x48); ++c) if (c->Type == type) return c->Object; return 0; }
static int Thing(const void* thing) { return thing == g_things[0] ? 0 : thing == g_things[1] ? 1 : thing == g_creature ? 2 : 9; }
extern "C" bool __fastcall Test(char* bits, void*, unsigned type) { int k = Thing(bits - 0x20); CHECK(k < 3); return Find(k, type) != 0; }
extern "C" void* __fastcall MainPlayer(void* players) { CHECK(players == g_players); return g_player; }
extern "C" void* __fastcall Controlled(void* player) { CHECK(player == g_player); return g_creature; }
extern "C" long __fastcall CurrentMode(void* player) { CHECK(player == g_player); return g_mode & 0xFF; }
extern "C" bool __fastcall HasMode(void* player, void*, long mode) { CHECK(player == g_player && mode == 2); return (g_mode & 0x100) != 0; }
extern "C" void* __fastcall Dimensions(void* display, void*, Size* result) { CHECK(display == g_manager); result->X = 800; result->Y = 600; return result; }
extern "C" void* __fastcall GetItem(const Pointer* pointer) { return pointer->Item; }
extern "C" void* __fastcall MakePointer(Pointer* self, void*, void* item) { self->Item = (char*)item; ++g_pointers; return self; }
extern "C" void* __fastcall AssignPointer(Pointer* self, void*, const Pointer* from) { self->Item = from->Item; return self; }
extern "C" void __fastcall FreePointer(Pointer*) { --g_pointers; }
extern "C" void* __fastcall GetGui() { return g_gui; }
extern "C" void* __fastcall GetProfile() { return g_profile; }
extern "C" unsigned char __fastcall ScaleAlpha(void* self, void*, unsigned char alpha) { CHECK(self == g_self && alpha == 0xFF); return 0x7B; }
extern "C" bool __fastcall HasInformation(void* thing) { return At<char>(thing, 0x9C) != 0; }
extern "C" bool __fastcall Vulnerable(void* thing, void* creature) { CHECK(creature == g_creature); return At<char>(thing, 0x9D) != 0; }
extern "C" bool __fastcall IsOfType(void* targeting, void*, long type) { CHECK(targeting == g_targeting && type == 1); return At<char>(targeting, 4) != 0; }
static void* __fastcall GetTarget(void* targeting) { CHECK(targeting == g_targeting); return g_target; }
static bool __fastcall InRange(void* targeting, void*, long kind) { CHECK(targeting == g_targeting && kind == 1); return At<char>(targeting, 5) != 0; }
extern "C" bool __fastcall Married(void* wife) { return At<char>(wife, 0x20) != 0; }
extern "C" bool __fastcall InLove(void* wife) { return At<char>(wife, 0x21) != 0; }
extern "C" bool __fastcall Offering(void* wife) { return At<char>(wife, 0x22) != 0; }
extern "C" void* __fastcall GetShop(void* keeper) { return At<char>(keeper, 0x20) ? g_shop : 0; }
extern "C" bool __fastcall ShopOpen(void* shop) { CHECK(shop == g_shop); return shop && g_shop[0]; }
extern "C" void* __fastcall DefName(void* thing, void*, long* result) { *result = At<char>(thing, 0x9E); return result; }
extern "C" bool __fastcall NameIs(const long* name, void*, const char* text) { return !strcmp(text, *name == 1 ? "CREATURE_DEMON_DOOR_FACE_01" : *name == 2 ? "CREATURE_NW_DEMON_DOOR_FACE_01" : "-"); }
extern "C" void __fastcall ClearGlow(void* appearance, void*, void* owner) { CHECK(owner == g_self); LogF("dark%d", Thing((char*)appearance - 0x64)); }
extern "C" void __fastcall SetGlow(void* appearance, void*, float world, float screen, const unsigned char* c, bool a, bool b, long priority, void* owner)
{
    CHECK(a && b && priority == 3 && owner == g_self); CHECK(c == (unsigned char*)g_self + 0x30); LogF("glow%d %d %d", Thing(appearance == Find(0, 0x5B) ? g_things[0] : g_things[1]), (int)(world * 100 + 0.5f), (int)(screen * 100 + 0.5f));
}
static bool g_noDoor;
static void* __fastcall PartInfo(void* def, void*, Text** name) { CHECK(def == g_defs[1] && !strcmp((*name)->Chars, "CDoorDef")); Log("part"); return g_info1[0] ? g_info1 : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 77); Log("door"); *result = 0; if (g_noDoor) return result; *result = g_defs[2]; ++At<long>(g_defs[2], 4); return result; }
static long __fastcall MaxWidth(void* bank, void*, long graphic) { CHECK(bank == g_bank && graphic == 501); return 64; }
static long __fastcall MaxHeight(void* bank, void*, long graphic) { CHECK(bank == g_bank && graphic == 501); return 96; }
struct Sprite { long Type, Set; char Theme[4]; Box Where; long Layer, Graphic, Frame; float Start, End; long Blend; unsigned char Colour[4], IsPos; long Flags; void* Texture; Float2 From, To; };
static int Round(float f) { return (int)(f * 10 + 0.5f); }
static void __fastcall SetPrimitive(void* engine, void*, char* handle, const Sprite* s, long flags) { CHECK(engine == g_engine && flags == 0xC0 && s->Type == 0x22 && s->Set == 0 && s->Layer == 0x43 && s->Frame == 0 && s->Start == 0 && s->End == 0 && s->Blend == 2 && s->Colour[0] == 0xFF && s->Colour[1] == 0xFF && s->Colour[2] == 0xFF && s->Colour[3] == 0x7B && !s->IsPos && s->Flags == 2 && !s->Texture && s->From.X == 0 && s->From.Y == 0 && s->To.X == 0 && s->To.Y == 0); LogF("sprite%d %d [%d %d %d %d]", (handle - g_handles) / 8, s->Graphic, Round(s->Where.L), Round(s->Where.T), Round(s->Where.R), Round(s->Where.B)); }
class CEnginePrimitiveHandle; class CThing; class CBaseObject; template<class T> class CIntelligentPointer;
template<class T> bool __fastcall operator!=(const CBaseObject* item, const CIntelligentPointer<T>& pointer);
template<> bool __fastcall operator!=(const CBaseObject* item, const CIntelligentPointer<CThing>& pointer) { return (const char*)item != ((const Pointer*)&pointer)->Item; }
class CEnginePrimitiveHandle { public: void Clear(); char Data[8]; };
namespace std { template<class R, class T> class mem_fun_ref_t { public: mem_fun_ref_t(R (T::*f)()) : F(f) { } R (T::*F)(); }; template<class I, class F> F __fastcall for_each(I first, I last, F f); 
template<> mem_fun_ref_t<void, CEnginePrimitiveHandle> __fastcall for_each(CEnginePrimitiveHandle* first, CEnginePrimitiveHandle* last, mem_fun_ref_t<void, CEnginePrimitiveHandle> f) { CHECK((char*)first == g_handles && (char*)last == g_handles + 16 && f.F == &CEnginePrimitiveHandle::Clear); Log("clear"); return f; } }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Test@12")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetRenderTargetDimensions@CDisplayManager@@QAE?BVC2DExtentsI@@XZ=@Dimensions@12")
#pragma comment(linker, "/alternatename:?GPDisplayManager@@3PAVCDisplayManager@@A=_g_display")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")
#pragma comment(linker, "/alternatename:?ScaleAlpha@CDrawBase@NPlayerGui@@QBEEE@Z=@ScaleAlpha@12")
#pragma comment(linker, "/alternatename:?HasMode@CPlayer@@QBE_NW4EPlayerMode@@@Z=@HasMode@12")
#pragma comment(linker, "/alternatename:?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ=@CurrentMode@4")
#pragma comment(linker, "/alternatename:?Get@CUserProfileManager@@SIAAV1@XZ=@GetProfile@0")
#pragma comment(linker, "/alternatename:?SetAsHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXMMABVCRGBColour@@_N1W4EAppearanceMeshEffectPriority@2@PAX@Z=@SetGlow@36")
#pragma comment(linker, "/alternatename:??8CDefString@@QBE_NPBD@Z=@NameIs@12")
#pragma comment(linker, "/alternatename:?GetDefName@CThing@@QBE?AVCDefString@@XZ=@DefName@12")
#pragma comment(linker, "/alternatename:?IsOfferingSex@CTCWife@@QBE_NXZ=@Offering@4")
#pragma comment(linker, "/alternatename:?IsInLoveWithHero@CTCWife@@QBE_NXZ=@InLove@4")
#pragma comment(linker, "/alternatename:?IsMarriedToThePlayer@CTCWife@@QBE_NXZ=@Married@4")
#pragma comment(linker, "/alternatename:?IsShopKeeperAvailable@CTCShop@@QBE_NXZ=@ShopOpen@4")
#pragma comment(linker, "/alternatename:?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ=@GetShop@4")
#pragma comment(linker, "/alternatename:?GetHasInformation@CThingAICreature@@QBE_NXZ=@HasInformation@4")
#pragma comment(linker, "/alternatename:?IsThingVulnerableToMeleeStrikesFromThing@NTargeting@@YI_NABVCThing@@0@Z=@Vulnerable@8")
#pragma comment(linker, "/alternatename:?IsTargetedThingOfType@CTCTargetingBase@@QBE_NW4ETargetingType@@@Z=@IsOfType@12")
#pragma comment(linker, "/alternatename:??4?$CIntelligentPointer@VCThing@@@@QAEAAV0@ABV0@@Z=@AssignPointer@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@MakePointer@12")
#pragma comment(linker, "/alternatename:?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z=@ClearGlow@12")
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@GetGui@0")
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@Controlled@4")
class CDoorDef; template<class T> class CDefPointer; class CDefClassBase { public: template<class T> bool GetSubDef(CDefPointer<const T>* out) const; };
static void Lookup()                                                       // the row's own copy of GetSubDef<CDoorDef>(out), with an empty handle, one of another definition, one of the same
{
    for (int i = 0; i < 24; ++i) {
        SetDefinitions(i & 1); g_defTable[14] = (void*)PartInfo; At<void*>(g_defs[1], 0x1C) = g_manager; bool known = (i & 2) != 0; g_noDoor = i >= 12; g_info1[0] = known ? 77 : 0; int kind = (i >> 2) % 3; char* before = kind == 0 ? 0 : kind == 1 ? g_defs[0] : g_defs[2]; if (before) ++At<long>(before, 4); void* out = before;
        CHECK(((CDefClassBase*)g_defs[1])->GetSubDef((CDefPointer<const CDoorDef>*)&out) == known); CHECK(out == (!known ? before : g_noDoor ? 0 : g_defs[2])); EXPECT(!known ? "part " : kind && !g_others && (kind == 1 || g_noDoor) ? kind == 1 ? "part door gone0 " : "part door gone2 " : "part door ");
        if (out) --At<long>(out, 4); CHECK(DefinitionsFree() && g_strings == 0);
    }
    g_noDoor = false;
}
static unsigned g_seed = 777; static int Draw(int count) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16 & 0x7FFF) % count); }
static unsigned char g_from[5][4], g_to[5][4]; static float g_worldFrom[5], g_worldTo[5], g_screenFrom[5], g_screenTo[5]; static long g_steps[5];
int main()
{
    int i, j, k; for (i = 0; i < 64; ++i) g_table[i] = (void*)Wrong; g_table[33] = (void*)GetTarget; g_table[38] = (void*)InRange; At<void*>(g_targeting, 0) = g_table;
    static void* bankTable[32]; static void* engineTable[32]; for (i = 0; i < 32; ++i) bankTable[i] = engineTable[i] = (void*)Wrong; bankTable[23] = (void*)MaxWidth; bankTable[24] = (void*)MaxHeight; engineTable[23] = (void*)SetPrimitive; At<void*>(g_bank, 0) = bankTable; At<void*>(g_engine, 0) = engineTable;
    Lookup(); At<void*>(g_info, 0x34) = g_engine; g_display = g_manager;
    for (i = 0; i < 5; ++i) { for (j = 0; j < 4; ++j) { g_from[i][j] = (unsigned char)(i * 37 + j * 61 + 5); g_to[i][j] = (unsigned char)(200 - i * 45 + j * 13); } g_worldFrom[i] = 1.0f + i; g_worldTo[i] = 3.0f + i * 2; g_screenFrom[i] = 10.0f * i; g_screenTo[i] = 10.0f * i + 8; g_steps[i] = 1 << i & 7 ? 4 : 2; }
    At<void*>(g_gui, 0x86C) = g_from; At<void*>(g_gui, 0x878) = g_to; At<void*>(g_gui, 0x884) = g_worldFrom; At<void*>(g_gui, 0x890) = g_worldTo; At<void*>(g_gui, 0x89C) = g_screenFrom; At<void*>(g_gui, 0x8A8) = g_screenTo; At<void*>(g_gui, 0x8B4) = g_steps;
    At<long>(g_gui, 0x7D0) = 501; At<Float2>(g_gui, 0x7D4).X = 20; At<Float2>(g_gui, 0x7D4).Y = 30; At<long>(g_gui, 0x7DC) = 502; At<Float2>(g_gui, 0x7E0).X = 40; At<Float2>(g_gui, 0x7E0).Y = 50;
    for (k = 0; k < 20000; ++k) {
        SetDefinitions(Draw(2)); g_defTable[14] = (void*)PartInfo; At<void*>(g_defs[1], 0x1C) = g_manager; ++At<long>(g_defs[1], 4); g_info1[0] = Draw(2) ? 77 : 0; memset(g_things, 0, sizeof g_things);
        for (i = 0; i < 3; ++i) SetComponents(i); Add(2, 8); At<Component*>(g_creature, 0x44)->Object = g_targeting; char* charge = Draw(2) ? Add(2, 0xA8) : 0;
        g_targeting[4] = (char)(Draw(3) == 0); g_targeting[5] = (char)Draw(2);
        static const long types[10] = { 9, 0xD, 0x4E, 0x5B, 0x6B, 0x90, 0xC2, 0xD2, 0xD4, 0xD7 };
        for (i = 0; i < 2; ++i) {
            char* t = g_things[i]; At<void*>(t, 0x70) = g_defs[1]; At<void*>(t, 0x64) = Draw(4) ? t + 0x64 : 0; t[0x10] = (char)(Draw(4) ? 1 : 2); t[0x91] = (char)(Draw(5) ? 0xFE : 1); t[0x9C] = (char)(Draw(5) == 0); t[0x9D] = (char)(Draw(5) == 0); t[0x9E] = (char)(Draw(4) ? 0 : 1 + Draw(2));
            for (j = 0; j < 10; ++j) if (Draw(j == 2 || j == 4 ? 5 : 2) == 0) { char* c = Add(i, types[j]); c[0x10] = (char)Draw(2); c[0x11] = (char)Draw(2); At<void*>(c, 0xC) = Draw(2) ? c : 0; if (types[j] == 0xC2) c[0xC] = (char)Draw(2); c[0x20] = (char)Draw(2); c[0x21] = (char)Draw(2); c[0x22] = (char)Draw(2); }
        }
        int now = Draw(4), before = Draw(3); if (now > 2) now = before; char* thing = now < 2 ? g_things[now] : 0; char* old = before < 2 ? g_things[before] : 0; g_target = thing;
        g_shop[0] = (char)Draw(2); At<char>(g_world, 0xDA) = (char)Draw(2); if (charge) { charge[0x88] = (char)Draw(2); At<void*>(charge, 0x10) = Draw(2) ? g_things[0] : g_things[1]; }
        g_mode = Draw(2) ? 2 : Draw(3) ? 0x28 : 7; if (Draw(2)) g_mode |= 0x100; g_profile[0xC] = (char)Draw(2); g_profile[0x6C] = (char)(Draw(3) != 0); g_profile[0x134] = (char)(Draw(3) != 0);
        memset(g_self, 0, sizeof g_self); At<void*>(g_self, 8) = g_players; At<void*>(g_self, 0xC) = g_world; At<void*>(g_self, 0x14) = g_bank; At<void*>(g_self, 0x1C) = g_handles; At<void*>(g_self, 0x20) = g_handles + 16; At<void*>(g_self, 0x2C) = old;
        long cursor = Draw(5), step = Draw(5); float world = 5.0f, screen = 6.0f; unsigned char colour[4] = { 11, 22, 33, 44 };
        At<long>(g_self, 0x44) = cursor; At<long>(g_self, 0x3C) = step; At<float>(g_self, 0x38) = world; At<float>(g_self, 0x34) = screen; memcpy(g_self + 0x30, colour, 4);
        // what has to happen
        g_want[0] = 0; if (thing != old) { if (old && !(old[0x91] & 1) && At<void*>(old, 0x64)) Want("dark%d", before); cursor = 0; }
        long kind = 0; bool door = false;
        if (thing) {
            char* c;
            if (g_targeting[4]) kind = g_targeting[5]; else if (thing[0x9D]) kind = 2;
            else {
                Want("part"); if (g_info1[0]) { Want("door"); door = true; }
                if (!door && Find(now, 0x4E)) kind = 2;
                else { kind = 3; if (thing[0x10] == 1 && (thing[0x9C] || ((c = Find(now, 0x90)) != 0 && c[0x20] && g_shop[0]) || ((c = Find(now, 0xD2)) != 0 && At<void*>(c, 0xC)) || ((c = Find(now, 0xD7)) != 0 && (c[0x20] ? c[0x22] : c[0x21])))) kind = 4; }
            }
            if (!(thing[0x91] & 1)) {
                if (Find(now, 0x6B)) kind = g_world[0xDA] ? 1 : 0; else if (thing[0x9E]) kind = 1; else if (charge && charge[0x88] && At<char*>(charge, 0x10) == thing) kind = 2;
            }
            if (kind == 1) { if ((c = Find(now, 0xD)) != 0) { if (!c[0x10]) kind = 0; } else if ((c = Find(now, 0xC2)) != 0 && !c[0xC]) kind = 0; }
            if (kind != cursor) { cursor = kind; memcpy(colour, g_from[kind], 4); world = g_worldFrom[kind]; screen = g_screenFrom[kind]; step = 0; }
            if (step < g_steps[cursor]) {
                world += (g_worldTo[cursor] - g_worldFrom[cursor]) / g_steps[cursor]; screen += (g_screenTo[cursor] - g_screenFrom[cursor]) / g_steps[cursor]; for (j = 0; j < 4; ++j) colour[j] = (unsigned char)(colour[j] + (g_to[cursor][j] - g_from[cursor][j]) / g_steps[cursor]);
                if (Find(now, 0x5B) && (!(c = Find(now, 9)) || c[0x11])) Want("glow%d %d %d", now, (int)(world * 100 + 0.5f), (int)(screen * 100 + 0.5f)); ++step;
            }
            if (g_profile[g_profile[0xC] ? 0x134 : 0x6C] && cursor == 2 && ((g_mode & 0xFF) == 2 || g_mode == 0x128)) Want("sprite0 501 [200 2400 1000 3600] sprite1 502 [7000 2400 7800 3600]"); else Want("clear");
            if (door && !g_others) Want("gone2");
        }
        Function(g_self, 0, g_info); EXPECT(g_want); CHECK(At<char*>(g_self, 0x2C) == thing && g_self[0x18] == (thing != 0) && At<long>(g_self, 0x44) == cursor && At<long>(g_self, 0x3C) == step && !memcmp(g_self + 0x30, colour, 4));
        CHECK(At<float>(g_self, 0x38) == world && At<float>(g_self, 0x34) == screen && --At<long>(g_defs[1], 4) == g_others && DefinitionsFree() && g_strings == 0 && g_pointers == 0); if (g_fails > 20) break;
    }
    printf(g_fails ? "0064bfba_TEST FAIL\n" : "0064bfba_TEST PASS\n");
    return g_fails ? 1 : 0;
}
