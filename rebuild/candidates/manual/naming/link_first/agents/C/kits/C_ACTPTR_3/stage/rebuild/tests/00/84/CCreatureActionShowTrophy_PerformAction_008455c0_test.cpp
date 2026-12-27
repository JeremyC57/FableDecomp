// Behaviour test for 0x008455C0: CCreatureAction_ShowTrophy::PerformAction() -- while the trophy is alive: kills a living emitter, starts the effect SHOW_TROPHY_HELD_ALOFT at the weapon dummy of
// It links the row's own object. Expected from the code of Fable.exe: nothing without a living trophy; else a living emitter is killed, the effect SHOW_TROPHY_HELD_ALOFT starts at the weapon dummy, becomes PEmitter and is attached, and the component of the trophy is told.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* action);
#pragma comment(linker, "/alternatename:@Function@4=?PerformAction@CCreatureAction_ShowTrophy@@UAEXXZ")
// Pointers to things: here the pointer holds the thing itself. Temporary ones are counted, and each has to carry the right class table when it is filled.
struct Pointer { void** Table; void* Item; }; static int g_temporary; static Pointer* g_last;
extern "C" void* PointerTable[];
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall PointerCreated(Pointer* p) { ++g_temporary; g_last = p; p->Table = 0; p->Item = 0; return p; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCreated@4")
extern "C" void __fastcall PointerDestroyed(Pointer* p) { --g_temporary; CHECK(p == g_last); p->Item = (void*)0xDDDDDDDD; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroyed@4")
extern "C" void* __fastcall GetPItem(const Pointer* p) { return p->Item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
extern "C" void __fastcall SetPItem(Pointer* p, void*, void* item) { if (p == g_last && g_temporary) CHECK(p->Table == PointerTable); p->Item = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
// A thing: the bits of its components at +0x20, the sorted list of them at +0x44, the flag of the dead at +0x91.
struct Entry { long type; void* component; };
struct Thing { char Head[0x20]; unsigned long Bits[9]; Entry* First; Entry* Last; char Rest[0x400 - 0x4C]; Entry Entries[8]; };
static void Clear(Thing& thing) { memset(&thing, 0, sizeof thing); thing.First = thing.Last = thing.Entries; }
static void Add(Thing& thing, long type, void* component) { thing.Bits[type >> 5] |= 1UL << (type & 31); Entry* e = thing.Last++; for (; e > thing.First && e[-1].type > type; --e) *e = e[-1]; e->type = type; e->component = component; }
static void Kill(Thing& thing) { At<char>(&thing, 0x91) |= 1; }
static void __fastcall Wrong(void*) { CHECK(false); }
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::_Rb_tree<unsigned long, std::pair<const unsigned long, long>, std::_Select1st<std::pair<const unsigned long, long> >, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, long> > > EffectTree;
// The effect that the definition knows or not: the map finds a node with the value 77 behind the key, or its end.
static bool g_known; static void* g_end[8]; static struct { void* Tree[4]; unsigned long Key; long Value; } g_node = { { 0 }, 4711, 77 };
template<> EffectTree::const_iterator EffectTree::find(const unsigned long& key) const { Log("find"); CHECK(key == 4711 && *(void* const*)this == g_end); EffectTree::const_iterator result; *(void**)&result = g_known ? (void*)&g_node : (void*)g_end; return result; }
// Texts: the first word of a CCharString points to the characters and their number.
struct Chars { const char* Text; long Length; }; static Chars g_chars[8]; static int g_texts, g_live; static const char* g_effectName;
extern "C" void* __fastcall TextCreated(Chars** text, void*, const char* source, long length) { CHECK(length == -1); Chars* c = &g_chars[g_texts++ & 7]; c->Text = source; c->Length = strlen(source); *text = c; ++g_live; return text; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextCreated@16")
extern "C" char NullText = 0;
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NullText")
extern "C" void __fastcall TextDestroyed(Chars** text) { --g_live; *text = 0; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextDestroyed@4")
extern "C" unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long length) { Log((const char*)data); CHECK(seed == 0 && length == strlen(g_effectName) && !strcmp((const char*)data, g_effectName)); return 4711; }
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@Calc@12")
// The definition of the creature, which gives the one of its effects, or none.
struct Definition { void** Table; long References; char Rest[0x40]; }; static Definition g_base, g_effects; static char g_manager[4]; static long g_index = 12; static bool g_has;
static long* __fastcall GetSubDefIndex(void* def, void*, Chars** name) { Log("index"); CHECK(def == &g_base && !strcmp((*name)->Text, "CSpecialEffectsDef")); return g_has ? &g_index : 0; }
extern "C" void* __fastcall GetFromGlobalIndex(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 12); *result = &g_effects; ++g_effects.References; return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetFromGlobalIndex@16")
static void* g_defTable[24]; static float g_position[3] = { 1.5f, -2.25f, 300.0f };
extern "C" const float* __fastcall GetPos(void* thing) { Log("pos"); return g_position; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
static Thing g_creature, g_effect; static char g_emitter[4], g_action[0x120]; static bool g_created;
static void Prepare()
{
    for (int i = 0; i < 24; ++i) g_defTable[i] = (void*)Wrong; g_defTable[14] = (void*)GetSubDefIndex; g_base.Table = g_effects.Table = g_defTable; g_base.References = g_effects.References = 1;
    At<void*>(&g_base, 0x1C) = g_manager; At<void*>(&g_effects, 0x28) = g_end; g_texts = g_live = 0; g_log[0] = 0;
    memset(g_action, 0, sizeof g_action); Clear(g_creature); Clear(g_effect); At<void*>(&g_creature, 0x70) = &g_base; At<Pointer>(g_action, 8).Item = &g_creature;
}
static void After() { CHECK(g_live == 0 && g_temporary == 0 && g_base.References == 1 && g_effects.References == 1); }                 // every text, pointer and reference is given back
static Thing g_trophy; static char g_component[4], g_graphic[4]; static float g_dummy[3] = { 7.0f, 8.0f, 9.0f };
extern "C" const Chars* WeaponDummy; static const Chars g_weapon = { "the weapon dummy", 16 }; const Chars* WeaponDummy = &g_weapon;
#pragma comment(linker, "/alternatename:?PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME@@3VCCharString@@B=_WeaponDummy")
extern "C" bool __fastcall GetDummyObject(void* graphic, void*, Chars** name, long index, unsigned long flags, float* position, float* axes, float scale)
{
    Log("dummy"); CHECK(graphic == g_graphic && !strcmp((*name)->Text, "WEAPON_FOCUS_01") && index == 0 && flags == 0 && !memcmp(position, g_position, 12) && scale == 1.0f); memcpy(position, g_dummy, 12); memset(axes, 0, 24); return true;
}
#pragma comment(linker, "/alternatename:?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z=@GetDummyObject@32")
extern "C" void* __fastcall CreateEmitter(long effect, const float* position, bool last) { Log("create"); CHECK(effect == 77 && !memcmp(position, g_dummy, 12) && !last); return g_created ? &g_effect : 0; }     // at the dummy
#pragma comment(linker, "/alternatename:?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z=@CreateEmitter@12")
extern "C" void __fastcall Attach(void* emitter, void*, void* thing, long type, const Chars** helper, long index, float offset) { Log("attach"); CHECK(emitter == g_emitter && thing == &g_creature && type == 10 && helper == &WeaponDummy && index == 0 && offset == 0.0f); }
#pragma comment(linker, "/alternatename:?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z=@Attach@28")
extern "C" void __fastcall Show(void* component, void*, void* creature) { Log("show"); CHECK(component == g_component && creature == &g_creature); }
#pragma comment(linker, "/alternatename:?OnShowTrophyPerformAction@CTCTrophy@@QAEXAAVCThing@@@Z=@Show@12")
static Thing g_former;
extern "C" void __fastcall KillThing(void* thing, void*, bool silent) { Log("kill"); CHECK(thing == &g_former && silent); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@KillThing@12")
int main()
{
    g_effectName = "SHOW_TROPHY_HELD_ALOFT";
    for (int former = 0; former < 3; ++former) for (int k = 0; k < 64; ++k) {                          // no emitter, a dead one, a living one
        Prepare(); g_has = (k & 1) != 0; g_known = (k & 2) != 0; g_created = (k & 4) != 0; bool driver = (k & 8) != 0; int trophy = k >> 4 & 3;             // no trophy, a dead one, a living one
        Clear(g_trophy); Add(g_trophy, 0x39, g_component); if (trophy == 1) Kill(g_trophy); if (trophy == 3) continue; At<Pointer>(g_action, 0xA8).Item = trophy ? &g_trophy : 0; if (driver) Add(g_effect, 75, g_emitter);
        At<void*>(&g_creature, 0x64) = g_graphic;
        Clear(g_former); if (former == 1) Kill(g_former); void* before = former ? &g_former : 0; At<Pointer>(g_action, 0xB5).Item = before; Function(g_action); After(); char want[256], effect[256]; sprintf(effect, "index %s%s%s", g_has ? "SHOW_TROPHY_HELD_ALOFT find " : "", g_has && g_known ? "pos dummy create " : "", g_has && g_known && g_created && driver ? "attach " : "");
        if (trophy == 2) sprintf(want, "%s%sshow ", former == 2 ? "kill " : "", effect); else want[0] = 0; EXPECT(want);
        CHECK(At<Pointer>(g_action, 0xB5).Item == (trophy == 2 && g_has && g_known && g_created ? (void*)&g_effect : before));
    }
    printf(g_fails ? "008455c0_TEST FAIL\n" : "008455c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
