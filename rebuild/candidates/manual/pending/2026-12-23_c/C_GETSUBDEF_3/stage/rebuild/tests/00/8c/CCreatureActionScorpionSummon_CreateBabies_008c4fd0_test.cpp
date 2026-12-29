// Behaviour test for 0x008C4FD0: CCreatureAction_ScorpionSummon::CreateBabies() -- the scorpion king calls the young that are still missing, each to a random valid position
// 0, 1 and 5 positions, no position but storage for some, 1 to 4 young in the family, 0 to 4 of them living, a family that is unknown, young that are not made or dead at once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }
struct Text { const char* Chars; unsigned long Length; }; static int g_strings; static void* g_manager[64];
static void NewText(Text** self, const char* text) { Text* t = new Text; t->Chars = _strdup(text); t->Length = strlen(text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free((void*)(*self)->Chars); delete *self; *self = 0; --g_strings; }
extern "C" void* __fastcall GetGame() { return g_manager; }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GetGame@0")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }

static void* g_storage; static int g_freed; extern "C" void __cdecl free(void* block) { if (block && block == g_storage) ++g_freed; }            // the storage of the positions is given back by the row
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?CreateBabies@CCreatureAction_ScorpionSummon@@AAEXXZ")
static void* g_worldTable[16]; static void* g_world[16]; static char g_worldMap[4], g_tools[4], g_self[0x20], g_king[0xC0], g_boss[4], g_young[8][0xC0]; static void* g_defTable[4]; static char g_def[0x60]; static bool g_room; static int g_positions, g_living, g_made, g_kind, g_built; static bool g_known; static unsigned long g_seed; static void* g_actionFor;
extern "C" void* __fastcall CopyString(Text** self, void*, Text** other) { NewText(self, (*other)->Chars); return self; }
extern "C" void* __fastcall SetString(Text** self, void*, const char* text) { FreeString(self); NewText(self, text); return self; }
extern "C" long __fastcall GetIndex(void* manager, void*, Text** name) { CHECK(manager == g_manager && !strcmp((*name)->Chars, "KING_SCORPION_SUMMON_FAMILY")); return 0x777; }
extern "C" void** __fastcall GetFamily(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 0x777); *result = g_known ? g_def : 0; if (g_known) ++At<long>(g_def, 4); return result; }
static void __fastcall DeleteDef(void* d) { CHECK(d == g_def); Log("def-gone"); }
extern "C" void* __fastcall GetItem(void** pointer) { CHECK((char*)pointer == g_self + 8); return pointer[1]; }
extern "C" void* __fastcall GetWorld(void* self) { CHECK(self == g_self); return g_world; }
static void* __fastcall GetWorldMap(void* world) { CHECK(world == g_world); return g_worldMap; }
extern "C" const float* __fastcall GetPos(const void* thing) { static const float pos[3] = { 1.5f, 2.5f, 3.5f }; CHECK(thing == g_king); return pos; }
extern "C" void __fastcall GetPositions(float** positions, void* map, void* tools, const float* pos, float distance, bool b, void* shapes) { CHECK(map == g_worldMap && tools == g_tools && pos[0] == 1.5f && distance == 3.0f && !b && shapes == 0 && positions[0] == 0); if (g_positions || g_room) { float* p = (float*)malloc(12 * g_positions + 36); g_storage = p; for (int i = 0; i < 3 * g_positions; ++i) p[i] = (float)i; positions[0] = p; positions[1] = p + 3 * g_positions; positions[2] = p + 3 * g_positions + (g_room ? 9 : 0); } Log("look"); }
extern "C" long __fastcall CountLiving(void* boss) { CHECK(boss == g_boss); return g_living; }
extern "C" unsigned long* __fastcall GetSeed(void* world) { CHECK(world == g_world); return &g_seed; }
extern "C" unsigned long __fastcall Rotate(unsigned long v) { return v >> 13 | v << 19; }
extern "C" void* __fastcall Create(long def, const float* pos, long player, void** init) { int i = g_made++; CHECK(player == 4 && init[0] == 0 && init[1] == 0 && !memcmp(init + 4, "\0\1\1\0\0\0\0\0\0\0\0", 12) && pos[1] == pos[0] + 1 && pos[2] == pos[0] + 2 && !strcmp(((Text*)init[2])->Chars, "SUMMONED_CREATURE") && !((Text*)init[3])->Chars[0]); LogF("%d@%g", def, pos[0] / 3); return g_kind == 1 ? 0 : g_young[i]; }
extern "C" void* __fastcall MakeAction(void* self, void*, void* creature) { ++g_built; g_actionFor = creature; return self; }
extern "C" bool __fastcall SetAction(void* creature, void*, void* action) { CHECK(creature == g_actionFor && g_built == 1); Log("rise"); return true; }
extern "C" void __fastcall FreeAction(void*) { --g_built; }
extern "C" void __fastcall SetHelper(void* boss, void*, void* creature) { CHECK(boss == g_boss && creature == g_young[g_made - 1]); Log("help"); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@SetString@12")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetIndex@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetFamily@16")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetValidPositions@NCreatureHiding@@YIXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@ABVCWorldMap@@ABVCThingSearchTools@@ABVC3DVector@@M_NPBVCTCShapeManager@@@Z=@GetPositions@28")
#pragma comment(linker, "/alternatename:?CountLivingHelpers@CTCBoss@@QAEJXZ=@CountLiving@4")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
#pragma comment(linker, "/alternatename:?Create@CThingAICreature@@SIPAV1@JABVC3DVector@@JABVCThingAICreatureInit@@@Z=@Create@16")
#pragma comment(linker, "/alternatename:??0CCreatureAction_RiseUp@@QAE@AAVCThingCreatureBase@@@Z=@MakeAction@12")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@FreeAction@4")
#pragma comment(linker, "/alternatename:?SetHelperCreature@CTCBoss@@QAEXAAVCThingAICreature@@@Z=@SetHelper@12")
int main()
{
    int i; for (i = 0; i < 16; ++i) g_worldTable[i] = (void*)Wrong; g_worldTable[12] = (void*)GetWorldMap; g_world[0] = g_worldTable; g_world[8] = g_tools; g_defTable[0] = (void*)Wrong; g_defTable[1] = (void*)DeleteDef; long list[4] = { 501, 502, 503, 504 }; Part parts[3] = { { 0x46, 0 }, { 0xAB, g_tools }, { 0xAD, g_boss } }; static const int positions[3] = { 0, 1, 5 };
    for (int k = 0; k < 720; ++k) {
        g_positions = positions[k % 3]; g_room = k % 2 != 0; g_kind = k / 3 % 3; int family = 1 + k / 9 % 4; g_living = k / 36 % 5; g_known = k / 180 % 2 == 0; int others = k / 360; unsigned long seed = g_seed = 77 + k * 13; g_made = 0; g_storage = 0; g_freed = 0; memset(g_young, 0, sizeof g_young); if (g_kind == 2) for (i = 0; i < 8; ++i) At<char>(g_young[i], 0x91) = 1;
        At<void*>(g_self, 0xC) = g_king; SetParts(g_king, parts, 3); At<void*>(g_def, 0) = g_defTable; At<long>(g_def, 4) = others; At<long*>(g_def, 0x3C) = list; At<long*>(g_def, 0x40) = list + family;
        char want[400] = "look "; if (g_positions && g_known) { int n = family - g_living; if (n < 1) n = 1; for (i = 0; i < n; ++i) { seed = Rotate(seed * 0x24A1 + 0x24DF); sprintf(want + strlen(want), "%d@%d %s", list[i], seed % g_positions, g_kind == 0 ? "rise help " : ""); } if (!others) strcat(want, "def-gone "); }
        Function(g_self); EXPECT(want); CHECK(g_strings == 0 && g_built == 0 && At<long>(g_def, 4) == others && g_seed == seed && g_freed == (g_positions != 0 || g_room));
    }
    printf(g_fails ? "008c4fd0_TEST FAIL\n" : "008c4fd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
