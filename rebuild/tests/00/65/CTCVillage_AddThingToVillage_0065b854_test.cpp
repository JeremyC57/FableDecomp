// Behaviour test for 0x0065B854: CTCVillage::AddThingToVillage
// Every kind of thing with every switch that counts: which list takes it, guards and limbo, doors and house lights by tavern, day and the hours of the definition, torches by day and night, tasks by the definition.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned long, unsigned long, unsigned long); static char* g_thing;          // above 16 MB, so that no byte of its address is 0
static char g_village[0xC0], g_wrong[0x20], g_def[0xE0], g_owner[0x10], g_member[4], g_light[4], g_physics[4], g_world[0x20], g_clock[4]; static void* g_table[64]; static void* g_physicsTable[96]; static void* g_defTable[4]; static void* g_objectTable[64];
extern "C" void __fastcall Function(void* self, void*, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=?AddThingToVillage@CTCVillage@@QAEXAAVCThing@@@Z")
struct Smart { void* Table; char* Item; }; struct Entry { long Type; void* Object; }; struct Counted { void* Data; void* Block; }; struct Node { Node* Next; Node* Prev; Smart Item; };
static void* g_current; static unsigned long g_bits, g_property; static bool g_script, g_day, g_between, g_noText; static int g_smart, g_counted; static Entry g_parts[10]; static char g_object[4][0x100]; static unsigned long g_objectBits[4]; static Node g_owned[5]; static const char* g_track = "patrol";
static void Has(char* thing, long type) { At<unsigned long>(thing, 0x20 + type / 32 * 4) |= 1ul << type % 32; }
extern "C" bool __fastcall Test(const unsigned long* bits, void*, unsigned int bit) { return bits[bit >> 5] >> (bit & 31) & 1; }
extern "C" void* __fastcall GetVillage(void* member) { CHECK(member == g_member); return g_current; }
extern "C" void __fastcall SetVillage(void* member, void*, void* village) { CHECK(member == g_member); g_current = village; Log("join"); }
extern "C" Smart* __fastcall MakeSmart(Smart* self, void*, char* item) { CHECK(item == g_thing); ++g_smart; self->Item = item; return self; }
extern "C" void __fastcall FreeSmart(Smart* self) { CHECK(self->Item == g_thing); --g_smart; self->Item = 0; }
extern "C" char* __fastcall Item(const Smart* self) { return self->Item; }
extern "C" void __fastcall PushThing(char* list, void*, const Smart* x) { CHECK(x->Item == g_thing); char b[20]; sprintf(b, "list%x", (int)(list - g_village)); Log(b); }
extern "C" void __fastcall PushTask(char* list, void*, const Counted* x) { CHECK(x->Data == g_owner); char b[20]; sprintf(b, "tasks%x", (int)(list - g_village)); Log(b); }
extern "C" Counted* __fastcall MakeCounted(Counted* self, void*, void* task) { ++g_counted; self->Data = task; return self; }
extern "C" void __fastcall FreeCounted(Counted* self) { CHECK(self->Data == g_owner); --g_counted; }
extern "C" void* __fastcall MakePatrol(void* self, void*, void* thing) { CHECK(thing == g_thing); Log("patrol"); return self; }
extern "C" void* __fastcall MakeCrops(void* self, void*, void* thing) { CHECK(thing == g_thing); Log("crops"); return self; }
static unsigned int g_newSize; void* __cdecl operator new(unsigned int size) { g_newSize = size; return g_owner; }
extern "C" char** __fastcall DefText(void* self, void*, const char** result) { CHECK(self == g_def + 0x34); *result = g_noText ? 0 : g_track; return (char**)result; }
extern "C" int __fastcall SameText(const char* self, void*, const char* x) { return 0x5500 | (int)!strcmp(self, x); }
static int g_texts; extern "C" void __fastcall FreeText(const char** text) { ++g_texts; CHECK(*text == (g_noText ? 0 : g_track)); }
extern "C" unsigned long __fastcall Property(void* self) { CHECK(self == g_thing); return g_property; }
extern "C" int __fastcall HasScript(void* self) { return 0x5500 | (int)g_script; }
extern "C" void __fastcall Limbo(void* self, void*, bool in) { CHECK(self == g_thing && in); Log("limbo"); }
extern "C" void __fastcall Doors(void* self, void*, bool lock, bool now) { CHECK(self == g_thing && lock && !now); CHECK((g_thing[0xD4] & 1) == 1); Log("doors"); }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_village); return g_world; }
extern "C" int __fastcall IsDay(void* clock) { CHECK(clock == g_clock); return 0x5500 | (int)g_day; }
extern "C" int __fastcall Between(void* clock, void*, long from, long to) { CHECK(clock == g_clock && from == 1900 && to == 600 && At<long>(g_def, 4) == 7); return 0x5500 | (int)g_between; }
extern "C" void __fastcall Light(char* light, void*, bool on) { char b[20]; sprintf(b, "%s%d", on ? "on" : "off", (int)(light - g_light)); Log(b); }
static void __fastcall Mesh(void* self) { CHECK(self == g_physics); Log("mesh"); }
static unsigned long __fastcall Bits(void* self) { return self == g_thing ? g_bits : g_objectBits[((char*)self - g_object[0]) / 0x100]; }
class CThing; template<class T> class CIntelligentPointer; template<class T> bool __fastcall IS_THING_ALIVE(const T&); template<> bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<CThing>& p) { return ((const Smart&)p).Table != 0; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@Test@12")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetVillage@4")
#pragma comment(linker, "/alternatename:?SetPVillage@CTCVillageMember@@QAEXPAVCTCVillage@@@Z=@SetVillage@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreeSmart@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:??BCDefString@@QBE?AVCCharString@@XZ=@DefText@12")
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NABV0@@Z=@SameText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeText@4")
#pragma comment(linker, "/alternatename:??0CVillageTaskPatrol@@QAE@ABVCThingTrackNode@@@Z=@MakePatrol@12")
#pragma comment(linker, "/alternatename:??0CVillageTaskPickCrops@@QAE@AAVCThingObject@@@Z=@MakeCrops@12")
#pragma comment(linker, "/alternatename:?GetProperty@CThingCreatureBase@@QBEKXZ=@Property@4")
#pragma comment(linker, "/alternatename:?HasScriptThing@CThing@@QBE_NXZ=@HasScript@4")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@Limbo@12")
#pragma comment(linker, "/alternatename:?LockAllDoors@CThingBuilding@@QAEX_N0@Z=@Doors@16")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@World@4")
#pragma comment(linker, "/alternatename:?IsDay@CGameTimeManager@@QBE_NXZ=@IsDay@4")
#pragma comment(linker, "/alternatename:?IsTimeBetween@CGameTimeManager@@QBE_NJJ@Z=@Between@16")
#pragma comment(linker, "/alternatename:?SetActive@CTCLight@@QAEX_N@Z=@Light@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThing@@@@QAE@PAVCThing@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z=@PushThing@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThingMarker@@@@QAE@PAVCThingMarker@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingMarker@@@@@Z=@PushThing@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThingTrackNode@@@@QAE@PAVCThingTrackNode@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingTrackNode@@@@@Z=@PushThing@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThingObject@@@@QAE@PAVCThingObject@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingObject@@@@@Z=@PushThing@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThingBuilding@@@@QAE@PAVCThingBuilding@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingBuilding@@@@@Z=@PushThing@12")
#pragma comment(linker, "/alternatename:??0?$CIntelligentPointer@VCThingAICreature@@@@QAE@PAVCThingAICreature@@@Z=@MakeSmart@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingAICreature@@@@@Z=@PushThing@12")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@PAVCVillageTaskPatrol@@@Z=@MakeCounted@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskPatrol@@@@@Z=@PushTask@12")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskPatrol@@@@QAEXXZ=@FreeCounted@4")
#pragma comment(linker, "/alternatename:??0?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@PAVCVillageTaskPickCrops@@@Z=@MakeCounted@12")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskPickCrops@@@@@Z=@PushTask@12")
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ=@FreeCounted@4")
static long g_tasks[6];
static void Setup(int type, int tasks)                           // tasks: which kinds the definition lists, as bits
{
    memset(g_village, 0, sizeof g_village); memset(g_thing, 0, 0x100); memset(g_def, 0, sizeof g_def); g_current = 0; g_bits = 0; g_property = 0; g_script = false; g_texts = 0; g_thing[0x10] = (char)type; At<void*>(g_thing, 0) = g_table; g_table[0xC0 / 4] = g_objectTable[0xC0 / 4] = (void*)Bits; At<void*>(g_thing, 0x60) = g_physics; At<void*>(g_physics, 0) = g_physicsTable; g_physicsTable[0x174 / 4] = (void*)Mesh;
    int n = 0; g_tasks[n++] = 9; g_tasks[n++] = 8; g_tasks[n++] = 7; g_tasks[n++] = 5; for (int i = 1; i < 3; ++i) if (tasks & i) g_tasks[n++] = i; At<void*>(g_village, 0x94) = g_def; At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = 5; At<long*>(g_def, 0x28) = g_tasks; At<long*>(g_def, 0x2C) = g_tasks + n; At<long>(g_def, 0xCC) = 1900; At<long>(g_def, 0xD0) = 600; At<void*>(g_world, 0x1C) = g_clock;
    Has(g_thing, 35); static const long near[] = { 32, 34, 35, 36, 38, 40 }; for (int k = 0; k < 6; ++k) { g_parts[k].Type = near[k]; g_parts[k].Object = k == 2 ? g_member : g_wrong; } At<Entry*>(g_thing, 0x44) = g_parts; At<Entry*>(g_thing, 0x48) = g_parts + 6;          // entries beside every kind that is looked up
}
static void Add(long type, void* object) { Entry* e = At<Entry*>(g_thing, 0x48)++; for (; e != g_parts && e[-1].Type > type; --e) *e = e[-1]; e->Type = type; e->Object = object; Has(g_thing, type); }          // sorted by kind
static void Run(const char* want) { Poison(); Function(g_village, 0, g_thing); char all[200] = "join "; strcat(all, want); EXPECT(all); CHECK(g_current == g_village && g_smart == 0 && g_counted == 0 && At<long>(g_def, 4) == 5); }
int main()
{
    int i, k; g_thing = (char*)VirtualAlloc((void*)0x7B5B0000, 0x1000, 0x3000, 4); if (!g_thing) g_thing = (char*)VirtualAlloc(0, 0x1000, 0x103000, 4); CHECK((unsigned long)g_thing >> 24); Setup(1, 3); g_current = g_village; Poison(); Function(g_village, 0, g_thing); EXPECT("");
    for (k = 0; k < 32; ++k) { Setup(1, 3); g_property = k & 1 ? 3 : 2; g_village[0xB3] = k >> 1 & 1; g_script = (k & 4) != 0; if (k & 8) Has(g_thing, 31); g_village[0x88] = 6; g_village[0xB2] = 1; bool limbo = (k & 2) && (k & 12) != 12; Run(limbo ? "list2c limbo " : "list2c "); CHECK(At<long>(g_village, 0x88) == (k & 1 ? 7 : 6) && g_thing[0x92] == (limbo ? 0x40 : 0)); }
    for (k = 0; k < 4; ++k) { Setup(11, k); Run("list70 "); Setup(13, k); Run(""); Setup(4, k); Run(""); Setup(4, k); Has(g_thing, 214); Run("list74 "); Setup(6, k); Has(g_thing, 214); Run("list74 "); }
    static char low[0x100]; char* high = g_thing; CHECK((unsigned long)low >> 24 == 0);
    for (int where = 0; where < 2; ++where) for (k = 0; k < 4; ++k) for (i = 0; i < 6; ++i) { g_thing = where ? low : high; Setup(10, k); g_noText = i == 5; static char other[] = "patrol"; g_thing[0xEC] = i != 0; At<const char*>(g_thing, 0xE8) = i == 2 ? other : i == 3 ? "path" : i == 4 ? 0 : g_track; Run(i == 0 || i > 2 || !(k & 1) ? "" : "list48 patrol tasks54 "); CHECK(g_texts == (i != 0)); if (k & 1 && i == 1) CHECK(g_newSize == 0x1C); }
    g_thing = high;
    static const struct { int Bit; const char* List; } kinds[] = { { 24, "list34 " }, { 28, "list38 " }, { 3, "list40 " }, { 14, "list44 " }, { 2, "" }, { 5, "" } };
    for (i = 0; i < 6; ++i) for (int more = i; more < 6; ++more) { Setup(5, 3); g_bits = 1ul << kinds[i].Bit | 1ul << kinds[more].Bit; Run(kinds[i].List); }
    for (k = 0; k < 4; ++k) { Setup(5, k); g_bits = 2 | 1ul << 24; Run(k & 2 ? "list3c crops tasks58 " : "list3c "); if (k & 2) CHECK(g_newSize == 0x18); }
    for (k = 0; k < 24; ++k) { Setup(5, 3); g_bits = k & 16 ? 0x100 : 0x202; g_day = k & 1; if (k & 2) Add(39, g_light); g_thing[0x91] = k & 4 ? 0x5B : 0x5A; Add(k & 8 ? 41 : 30, g_member); Run(!(k & 2) || (k & 4) ? "list30 " : g_day ? "list30 off0 " : "list30 on0 "); }
    for (k = 0; k < 64; ++k) {
        Setup(3, 3); g_day = k & 1; g_between = (k & 2) != 0; g_village[0xB3] = k >> 2 & 1; if (k & 8) Has(g_thing, 171); if (k & 16) Add(33, g_owner); static Entry parts[4][3]; g_owned[4].Next = g_owned; g_owned[4].Prev = g_owned + 3; At<Node*>(g_owner, 0xC) = &g_owned[4]; if (k & 32) g_owned[4].Next = &g_owned[4];
        for (i = 0; i < 4; ++i) { g_owned[i].Next = &g_owned[i + 1]; g_owned[i].Item.Table = i == 1 ? 0 : g_table; char* o = g_object[i]; memset(o, 0, 0x100); g_owned[i].Item.Item = o; At<void*>(o, 0) = g_objectTable; o[0x10] = 5; for (int near = 0; near < 3; ++near) { parts[i][near].Type = 38 + near; parts[i][near].Object = near == 1 ? g_light + i : g_wrong; } At<Entry*>(o, 0x44) = parts[i]; At<Entry*>(o, 0x48) = parts[i] + 3; Has(o, 39); g_objectBits[i] = i == 3 ? 0x200 : 0x100; }
        for (int spoil = 0; spoil < 4; ++spoil) { if (spoil) { At<void*>(g_village, 0x94) = g_def; g_current = 0; g_thing[0xD4] = 0; } if (spoil == 1) g_object[2][0x10] = 4; if (spoil == 2) { g_object[2][0x10] = 5; g_objectBits[2] = 0xFFFFFCFF; } if (spoil == 3) { g_objectBits[2] = 0x100; memset(g_object[2] + 0x20, 0, 36); }
            bool on = k & 8 ? !g_day : g_between; char want[100]; sprintf(want, "list28 mesh %s", k & 4 ? "doors " : ""); if ((k & 48) == 16) for (i = 0; i < 4; ++i) if (i != 1 && !(spoil && i == 2)) sprintf(want + strlen(want), "%s%d ", on ? "on" : "off", i); Run(want); CHECK((g_thing[0xD4] & 1) == (k >> 2 & 1)); }
    }
    printf(g_fails ? "0065b854_TEST FAIL\n" : "0065b854_TEST PASS\n");
    return g_fails ? 1 : 0;
}
