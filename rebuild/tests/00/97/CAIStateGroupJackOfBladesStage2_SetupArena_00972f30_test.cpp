// Behaviour test for 0x00972F30 CAIStateGroup_JackOfBladesStage2::SetupArena with the searches it uses, linked with the row's object: after the arena of the base class the markers jack_pillar1, 2, .. are kept (+0x34) until
// one is missing or dead, then the pillars (+0x40) and the marker to look at (+0x4c); the camera gets the set for the fight when it has a manager, and the definition is let go.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static bool g_testing = false; static char g_heap[1 << 19]; static unsigned int g_heapAt = 0; static int g_blocks = 0;            // memory without reuse: each block is given back once, and what is given back is spoiled
extern "C" void* __cdecl malloc(unsigned int n) { char* p = g_heap + g_heapAt + 16; g_heapAt += (n + 31) & ~15; if (g_heapAt > sizeof g_heap) exit(4); Put(p, -4, (long)n + 1); if (g_testing) { memset(p, 0x5a, n); ++g_blocks; } return p; }
extern "C" void __cdecl free(void* block) { char* p = (char*)block; if (!p || !g_testing) return; if (p < g_heap || p >= g_heap + g_heapAt || !AT(long, p, -4)) { Word("free?; "); return; } memset(p, 0x5b, AT(long, p, -4) - 1); Put(p, -4, 0L); --g_blocks; }
extern "C" { unsigned long NoLookups, NoThingsScanned, SearchID; long MaxLayers; long LayerInfo[2][4]; }
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_NoLookups")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_NoThingsScanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_SearchID")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_MaxLayers")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_LayerInfo")
// the rough map: two maps of 16 by 16 beside each other from (100, 100), each with a layer of cells of 2 and one of cells of 8; a node holds an entry (+4 its thing, +0x4c the last search that saw it)
struct SNode { char* Entry; SNode* Next; };
static SNode* g_cells[2][2][64]; static SNode** g_layers[2][2][3]; static long g_sizes[2][2][5]; static char g_maps[2][0x34], g_tools[0x40]; static void* g_mapList[2]; static SNode g_nodes[64]; static int g_nodeCount;
static char g_things[8][0xc0], g_entries[8][0x60]; static long g_area[4]; static int g_asked;
static void NewMaps()
{
    memset(g_cells, 0, sizeof g_cells); memset(g_things, 0x5a, sizeof g_things); memset(g_entries, 0, sizeof g_entries); memset(g_tools, 0x5a, sizeof g_tools); g_nodeCount = 0; MaxLayers = 2; LayerInfo[0][1] = 1; LayerInfo[1][1] = 3; g_mapList[0] = g_maps[0]; g_mapList[1] = g_maps[1];
    for (int m = 0; m < 2; ++m) { memset(g_maps[m], 0x5a, 0x34); Put(g_maps[m], 4, (void*)g_sizes[m]); Put(g_maps[m], 0x14, (void*)g_layers[m]); for (int l = 0; l < 2; ++l) { g_sizes[m][l][1] = l ? 2 : 8; g_layers[m][l][0] = g_cells[m][l]; } }
    for (int t = 0; t < 8; ++t) Put(g_entries[t], 4, (void*)g_things[t]);
}
static void Stand(int thing, int x, int y, int layer)                                                       // the thing goes in front of the others in the cell with this place of the world
{
    int m = x >= 116, s = layer ? 3 : 1; x -= m ? 116 : 100; y -= 100; SNode*& first = g_cells[m][layer][(y >> s) * (16 >> s) + (x >> s)]; SNode* n = g_nodes + g_nodeCount++; n->Entry = g_entries[thing]; n->Next = first; first = n;
}
static int Thing(const void* thing) { int at = (const char*)thing - g_things[0]; return at >= 0 && at < (int)sizeof g_things && at % 0xc0 == 0 ? at / 0xc0 : -1; }
extern "C" void __fastcall MapsInArea(const void* tools, int, const long* area, void*** maps) { if (tools != g_tools || (char*)maps != g_tools + 0xc) Word("maps?; "); memcpy(g_area, area, 16); long x = 111 - g_asked % 5, y = -74 + g_asked % 3; const long want[4] = { x, y, x + 200, y + 200 }; if (memcmp(area, want, 16)) Word("area?; "); maps[0] = g_mapList; maps[1] = maps[2] = g_mapList + 2; }
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@MapsInArea@16")
extern "C" long* __fastcall ToLocal(const void* tools, int, long* local, const char* map, const long* area)
{
    if (tools != g_tools || memcmp(area, g_area, 16)) Word("area?; "); long left = map == g_maps[1] ? 116 : 100;
    for (int i = 0; i < 4; ++i) { long v = area[i] - (i & 1 ? 100 : left); local[i] = v < 0 ? 0 : v > 16 ? 16 : v; } return local;
}
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@ToLocal@20")
static bool Searched(int times) { return NoLookups == (unsigned long)times && SearchID == (unsigned long)(40 + times) && AT(void*, g_tools, 0xc) == (void*)g_mapList && AT(void*, g_tools, 0x10) == (void*)g_mapList; }     // the maps of the last search are forgotten
static void NewSearch() { NoLookups = 0; SearchID = 40; NoThingsScanned = 7; }
static char g_group[0x60], g_brain[0x20];
extern "C" const void* __fastcall Tools(const void* group) { Word(group == g_group ? "" : "group?; "); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
static float g_place[3];
extern "C" const void* __fastcall Place(const void* thing) { Word(thing == g_things[0] ? "" : "place?; "); ++g_asked; g_place[0] = 211.5f - g_asked % 5; g_place[1] = 26.75f + g_asked % 3; return g_place; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Place@4")
static int g_alive; static char g_defs[4], g_camera[4], g_cameraManager[4], g_world[0x40]; static long g_def[2]; static bool g_hasManager; static const char* g_scripts[8];
struct SText { char Text[40]; }; static SText g_texts[64]; static int g_textCount;
extern "C" void* __fastcall MakeText(const char** self, int, const char* text, long n) { if (n != -1) Word("text?; "); if (g_textCount == 64) exit(5); strcpy(g_texts[g_textCount].Text, text); *self = g_texts[g_textCount++].Text; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void* __fastcall CopyText(const char** self, int, const char* const* from) { *self = *from; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" void __fastcall Base(void* group) { Word(group == g_group ? "base; " : "base?; "); }
#pragma comment(linker, "/alternatename:?SetupArena@CAIStateGroup_JackOfBladesBase@@MAEXXZ=@Base@4")
extern "C" bool __fastcall HasScript(const char* const* filter, int, const void* thing) { const char* s = g_scripts[Thing(thing)]; return s && !strcmp(s, *filter); }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasScript@12")
extern "C" bool __fastcall HasDef(const long* filter, int, const void* thing) { Word(*filter == 777 ? "" : "filter?; "); return AT(long, thing, 0x10) == 777; }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasDefGlobalIndex@@QBE_NABVCThing@@@Z=@HasDef@12")
extern "C" void* __fastcall Definitions() { return g_defs; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
extern "C" const void* __fastcall DefinitionsOf(const void* group) { Word(group == g_group ? "" : "group?; "); return g_defs; }
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CAIStateGroupBase@@IBEABVCGameDefinitionManager@@XZ=@DefinitionsOf@4")
extern "C" long __fastcall IndexOf(const void* defs, int, const char* const* name) { Word(defs == g_defs ? "" : "defs?; "); return !strcmp(*name, "OBJECT_FRESCO_DOME_PILLAR_01") ? 777 : 1; }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
extern "C" void* __fastcall MakePointer(void** self) { self[1] = 0; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" const void* g_pointerSlots[];
#pragma comment(linker, "/alternatename:_g_pointerSlots=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void __fastcall DropPointer(void** self) { if (self[0] != (void*)g_pointerSlots) Word("table?; "); self[1] = (void*)1; --g_alive; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void* __fastcall ItemOf(void* const* self) { return self[1]; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ItemOf@4")
extern "C" void __fastcall SetItem(void** self, int, void* item) { self[1] = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
static bool __fastcall ManagerOf(void* camera, int, void** result) { Word(camera == g_camera ? "camera; " : "camera?; "); if (g_hasManager) *result = g_cameraManager; return g_hasManager; }
extern "C" void* __fastcall WorldOf(const void* group) { Word(group == g_group ? "" : "group?; "); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@WorldOf@4")
static bool g_hasDef;
class CCharString; class CCameraManagerSetDef; template <class T> class CDefPointer;
class CDefinitionManager { public: template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* result) const; };
template <> bool CDefinitionManager::GetDef<CCameraManagerSetDef>(const CCharString& name, CDefPointer<const CCameraManagerSetDef>* result) const
{
    Word((const void*)this == g_defs && !*(void**)result ? "definition " : "definition? "); Word(*(const char* const*)&name); Word("; "); if (g_hasDef) { *(void**)result = g_def; ++g_def[1]; } return g_hasDef;
}
extern "C" void __fastcall SetDef(void* manager, int, void* const* def) { Word(manager == g_cameraManager && *def == (g_hasDef ? g_def : 0) ? "set; " : "set?; "); }
#pragma comment(linker, "/alternatename:?SetCameraManagerSetDef@CGameCameraManager@@QAEXABV?$CDefPointer@$$CBVCCameraManagerSetDef@@@@@Z=@SetDef@12")
static void __fastcall DeleteDef(void* def) { Word(def == g_def ? "delete; " : "delete?; "); }
extern "C" void __fastcall SetupArena(void* group);
#pragma comment(linker, "/alternatename:@SetupArena@4=?SetupArena@CAIStateGroup_JackOfBladesStage2@@MAEXXZ")
struct SPointer { const void* Slots; const void* Item; };
static bool Kept(int at, const char* want) { char got[20]; int n = 0; SPointer* end = AT(SPointer*, g_group, at + 4); for (SPointer* p = AT(SPointer*, g_group, at); p != end && n < 19; ++p) { if (p->Slots != (const void*)g_pointerSlots) return false; int t = Thing(p->Item); got[n++] = t < 0 ? '?' : (char)('0' + t); } got[n] = 0; Word("["); Word(got); Word("]"); return !strcmp(got, want); }

int main()
{
    static void *camera[0x10], *def[2] = { (void*)UnusedSlot, (void*)DeleteDef }; for (int t = 0; t < 0x10; ++t) camera[t] = (void*)UnusedSlot; camera[0x24 / 4] = (void*)ManagerOf; Put(g_camera, 0, (void*)camera); g_def[0] = (long)def; Put(g_world, 0x34, (void*)g_camera); g_testing = true;
    for (int c = 0; c < 32; ++c) {
        NewMaps(); NewSearch(); memset(g_group, 0x5a, sizeof g_group); memset(g_brain, 0x5a, sizeof g_brain); Put(g_group, 4, (void*)g_brain); Put(g_brain, 0x18, (void*)g_things[0]); g_place[0] = 211.5f; g_place[1] = 26.75f; memset((void*)g_scripts, 0, sizeof g_scripts);
        g_scripts[1] = "jack_pillar1"; g_scripts[2] = "jack_pillar2"; g_scripts[3] = c & 1 ? "jack_pillar3" : "jack_pillar4"; g_scripts[4] = c & 2 ? "JACK_TO_LOOK" : "other"; Put(g_things[5], 0x10, 777L); Put(g_things[6], 0x10, 777L); Put(g_things[3], 0x10, 777L);
        Stand(1, 118, 113, 0); Stand(2, 112, 105, 0); Stand(3, 121, 103, 1); Stand(4, 113, 112, 1); Stand(5, 125, 113, 0); Stand(6, 111, 109, 0); Stand(1, 105, 101, 0);
        for (int t2 = 1; t2 < 7; ++t2) g_things[t2][0x91] = 0x7e, g_things[t2][0x95] = 0x7f; g_things[2][0x91] = c & 4 ? 0x7f : 0x7e; g_hasManager = (c & 8) != 0; g_hasDef = (c & 16) != 0; g_def[1] = c & 1; g_alive = 0; g_blocks = 0; g_textCount = 0; g_words[0] = 0;
        for (int at = 0x34; at < 0x4c; at += 12) { char* v = c & 1 ? (char*)malloc(80) : 0; Put(g_group, at, (void*)v); Put(g_group, at + 4, (void*)v); Put(g_group, at + 8, (void*)(v ? v + (c & 8 ? 8 : 80) : v)); } Put(g_group, 0x50, (void*)g_things[7]); ++g_alive;
        Dirty(); SetupArena(g_group); char want[200]; sprintf(want, "base; camera; %s%s", g_hasManager ? "definition CAMERA_MANAGER_SET_JACK_BOSS_FIGHT; set; " : "", g_hasManager && g_hasDef && !(c & 1) ? "delete; " : ""); CHECK(strcmp(g_words, want) == 0);
        int markers = c & 4 ? 1 : c & 1 ? 3 : 2; CHECK(Kept(0x34, markers == 1 ? "1" : markers == 2 ? "12" : "123") && Kept(0x40, "653") && AT(void*, g_group, 0x50) == (void*)g_things[c & 2 ? 4 : 7] && g_blocks == 2 && g_alive == 1 + markers + 3 && g_def[1] == (c & 1));
        CHECK((c & 2 ? NoLookups == (unsigned long)(markers + 3) && AT(void*, g_tools, 0x10) == (void*)(g_mapList + 2) : Searched(markers + 3)) );
        for (int k = 0x34; k < 0x4c; k += 12) CHECK(AT(char*, g_group, k + 4) <= AT(char*, g_group, k + 8));
    }
    puts("00972f30_TEST PASS");
    return 0;
}
