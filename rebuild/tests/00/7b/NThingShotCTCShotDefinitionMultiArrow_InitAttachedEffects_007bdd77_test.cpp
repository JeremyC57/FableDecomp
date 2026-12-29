// Links the row's object: NThingShot::CTCShotDefinitionMultiArrow::InitAttachedEffects. The definition of the shot gives the trail effect (+0x44); one that is not 0 is
// created at the place of the thing, and when it lives it goes into PEffect (+0xC) and its emitter is attached to the thing at the helper "weapon_pos_a".
// The reference of the definition is given back. The functions of the engine are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
struct Ptr { void* Table; void* Item; };
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?InitAttachedEffects@CTCShotDefinitionMultiArrow@NThingShot@@MAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerGone@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z=@Attach@28")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@PointerMake@12")
#pragma comment(linker, "/alternatename:?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z=@Create@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Position@8")
static Def g_shot, g_arrow; static long g_index = 4711; static bool g_known; static int g_creates, g_attached, g_pointers, g_pointersGone; static unsigned char g_effect[0x100], g_self[0x60]; static void* g_created; static char g_thing, g_emitter, g_position, g_manager;
static long* __fastcall FindSub(Def* self, int, const char** name) { CHECK(self == &g_shot && std::strcmp(*name, "CThingMultiArrowShotDef") == 0); return g_known ? &g_index : 0; }
extern "C" Def** __fastcall DefOf(void* self, int, Def** result, long index) { CHECK(self == &g_manager && index == 4711); ++g_arrow.References; *result = &g_arrow; return result; }
extern "C" const void* __fastcall Position(void* self, int) { CHECK(self == &g_thing); return &g_position; }
extern "C" void* __fastcall Create(long effect, const void* position, bool flag) { CHECK(effect == g_arrow.Fill[0] + 900 && position == &g_position && !flag); ++g_creates; return g_created; }
extern "C" Ptr* __fastcall PointerMake(Ptr* self, int, void* item) { ++g_pointers; self->Table = 0; self->Item = item; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK((unsigned char*)self == g_self + 0xC && g_pointersGone == 0); self->Item = item; }
extern "C" void __fastcall PointerGone(Ptr*, int) { ++g_pointersGone; }
extern "C" void __fastcall Attach(void* self, int, void* thing, long kind, const char** helper, long a, float b) { CHECK(self == &g_emitter && thing == &g_thing && kind == 0x3C && std::strcmp(*helper, "weapon_pos_a") == 0 && a == 0 && b == 0 && g_strings == g_stringsGone + 1 && g_pointersGone == 1); ++g_attached; }
int main()
{
    void* table[24]; int c, i; for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub;
    g_known = true;
    for (c = 0; c < 16; ++c) {                                       // an effect or none; created: none, dead, alive; the definition kept by somebody else or not
        bool wanted = (c & 1) != 0, held = (c & 2) != 0; int state = c >> 2; bool live = wanted && state >= 2; unsigned char was[0x60];
        std::memset(&g_shot, 0, sizeof(g_shot)); std::memset(&g_arrow, 0, sizeof(g_arrow)); g_shot.Table = g_arrow.Table = table; g_shot.References = 5; g_shot.Manager = &g_manager; g_arrow.References = held; g_arrow.Fill[0] = c; At<long>(&g_arrow, 0x44) = wanted ? 900 + c : 0;
        std::memset(g_effect, 0x5A, sizeof(g_effect)); g_effect[0x91] = state == 1 ? 0xFF : 0xFE; At<unsigned long>(g_effect, 0x28) = 0x800; At<void*>(g_effect, 0x5C) = &g_emitter; g_created = state ? g_effect : 0;
        std::memset(g_self, 0x5A, sizeof(g_self)); At<void*>(g_self, 4) = &g_thing; At<void*>(g_self, 0x38) = &g_shot; std::memcpy(was, g_self, sizeof(was)); if (live) At<void*>(was, 0x10) = g_effect;
        g_creates = g_attached = g_pointers = g_pointersGone = g_deletes = g_strings = g_stringsGone = 0;
        Row(g_self, 0);
        CHECK(std::memcmp(was, g_self, sizeof(was)) == 0); CHECK(g_creates == wanted && g_attached == live && g_pointers == live && g_pointersGone == live); CHECK(g_strings == 1 + live && g_stringsGone == g_strings);
        CHECK(g_arrow.References == held && g_deletes == !held && (held || g_deletedDef == &g_arrow) && g_shot.References == 5);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007bdd77_TEST PASS\n");
    return 0;
}
