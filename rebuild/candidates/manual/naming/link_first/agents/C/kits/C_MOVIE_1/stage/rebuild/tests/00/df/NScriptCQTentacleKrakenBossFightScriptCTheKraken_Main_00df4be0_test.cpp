// Behaviour test of 0x00DF4BE0 CTheKraken::Main, linked with the row's own object: the waits, the cutscene block and the end of every local, in order.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Row@8=?Main@CTheKraken@CQ_TentacleKrakenBossFightScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:_g_filterTable=??_7CIsThingConscious@NScript@@6B@")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingEnd@8")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseEnd@8")
#pragma comment(linker, "/alternatename:??1?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ=@MapEnd@8")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z=@MapAt@12")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@Macro@24")
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=@HandleSet@12")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingConscious@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingConscious@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingConscious@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Thing { void** Table; const char** Data; Block* Info; };                                  // engine/CScriptThing.h, 12 bytes; Data: a stand-in body {its own table, name}
struct Handle { void* Table; void* Pointer; const char* Data; Block* Info; };                    // the scripted and the movie handle, 16 bytes
struct Text { const char* Chars; };
struct Node { bool Color; Node* Parent; Node* Left; Node* Right; char Value[0x14]; };            // stlport/fable_map.h
struct Map { Node* Header; long Count; };
static char g_log[4096];
static void Log(const char* format, const char* a = "", const char* b = "", const char* c = "") { char t[256]; std::sprintf(t, format, a, b, c); if (std::strlen(g_log) + std::strlen(t) < sizeof g_log) std::strcat(g_log, t); }
static const char* Bool(int b) { return (b & 0xFF) ? "1" : "0"; }
static void* g_freed[16]; static int g_frees;
void operator delete(void* p) { if (g_frees < 16) g_freed[g_frees++] = p; else Unexpected(); }
static void __fastcall Die(void* data) { Log("die %s;", static_cast<const char*>(data)); }
static Block g_heroBlock, g_movieBlock;
static void Fill(Handle* h, Block* b, const char* name) { if (h->Data || h->Info) Unexpected(); b->Count = 1; b->Delete = &Die; b->Data = const_cast<char*>(name); h->Data = name; h->Info = b; }
// script things: a body is {table, name}
static void* g_thingTable[79]; static void* g_bodyTable[79];
struct Body { void** Table; const char* Name; };
static Body g_meBody = { g_bodyTable, "Me" }, g_heroBody = { g_bodyTable, "Hero" }, g_keyBody = { g_bodyTable, "Key" }, g_siteBody = { g_bodyTable, "Site" };
static int g_things;
static const char* Name(const Thing* t) { return reinterpret_cast<const Body*>(t->Data)->Name; }
static Thing* Give(Thing* to, Body* b) { to->Table = g_thingTable; to->Data = reinterpret_cast<const char**>(b); to->Info = 0; ++g_things; return to; }
extern "C" Thing* __fastcall ThingCopy(Thing* to, int, const Thing* from) { Log("copy %s;", Name(from)); *to = *from; ++g_things; return to; }
extern "C" void __fastcall ThingEnd(Thing* t, int) { Log("~%s;", Name(t)); --g_things; }
static int g_texts;
extern "C" Text* __fastcall TextMake(Text* t, int, const char* s, long n) { if (n != -1) Unexpected(); t->Chars = s; ++g_texts; return t; }
extern "C" void __fastcall TextEnd(Text* t, int) { if (!t->Chars) Unexpected(); t->Chars = 0; --g_texts; }
// handles: numbered in the order they are made
static Handle* g_handle[4]; static int g_handles, g_alive;
static const char* Number(const void* h) { static const char* n[4] = { "1", "2", "3", "4" }; for (int i = 0; i < g_handles; ++i) if (g_handle[i] == h) return n[i]; return "?"; }
extern "C" void* __fastcall BaseMake(Handle* h, int) { if (g_handles == 4) Unexpected(); g_handle[g_handles++] = h; ++g_alive; h->Pointer = 0; h->Data = "not set"; h->Info = &g_heroBlock; Log("+%s;", Number(h)); return h; }
extern "C" void __fastcall BaseEnd(Handle* h, int) { --g_alive; Log("-%s;", Number(h)); }
// the entity script
static union { unsigned char Raw[0x20]; void* Align; } g_self;
static void* g_gameTable[480]; static void** g_game = g_gameTable;
static int g_checks, g_termAt, g_maps; static Map* g_map; static Handle g_slot;
extern "C" bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); return ++g_checks >= g_termAt; }
extern "C" void* g_filterTable[];   // the table of the predicate class this row is to use
extern "C" void __fastcall SetPredicate(void* self, int, void** p) { if (self != g_self.Raw || p[0] != g_filterTable) Unexpected(); Log("predicate %s;", Name(reinterpret_cast<Thing*>(p + 1))); }
static void Game(const void* g) { if (g != &g_game) Unexpected(); }
static void __fastcall Trap(void*) { Unexpected(); }
static void __fastcall Frame(void* g) { Game(g); Log("frame;"); }
static Thing g_hero;
static Thing* __fastcall GetHero(void* g) { Game(g); return &g_hero; }
static bool __fastcall Start(void* g, int, const Thing* t, Handle* h, int priority) { Game(g); if (priority != 4) Unexpected(); Log("start %s %s;", Name(t), Number(h)); Fill(h, &g_heroBlock, "hero handle"); return true; }
static void __fastcall Movie(void* g, int, const Text* t, Handle* h) { Game(g); Log("movie '%s' %s;", t->Chars, Number(h)); Fill(h, &g_movieBlock, "movie handle"); }
static void __fastcall PauseAll(void* g, int, int b) { Game(g); Log("pause %s;", Bool(b)); }
extern "C" Handle* __fastcall MapAt(Map* m, int, const Text* key)
{
    Node* n = m->Header; if (!n || n->Color || n->Parent || n->Left != n || n->Right != n || m->Count) Unexpected();
    ++g_maps; g_map = m; Log("cast %s;", key->Chars); return &g_slot;
}
extern "C" void __fastcall MapEnd(Map* m, int) { if (m != g_map) Unexpected(); --g_maps; Log("~cast;"); std::free(m->Header); }
extern "C" void __fastcall Macro(const Text* name, Map* cast, void* flags, void* args, int a, int b)
{
    if (cast != g_map || flags || args) Unexpected();
    Log("macro %s %s;", name->Chars, g_slot.Data); Log("%s%s;", Bool(a), Bool(b));
}
extern "C" void __fastcall Row(void*, int);
static void Run(int termAt)
{
    g_log[0] = 0; g_frees = g_things = g_texts = g_handles = g_alive = g_checks = g_maps = 0; g_termAt = termAt; g_map = 0; g_slot.Data = "nobody"; g_slot.Info = 0;
    *reinterpret_cast<void***>(g_self.Raw + 4) = reinterpret_cast<void**>(&g_game); Give(reinterpret_cast<Thing*>(g_self.Raw + 8), &g_meBody); Give(&g_hero, &g_heroBody); g_things = 0;
    Row(g_self.Raw, 0);
}
static bool Whole(int frees) { return !g_things && !g_texts && !g_alive && !g_maps && g_frees == frees && (!frees || (g_freed[0] == &g_movieBlock && g_freed[1] == &g_heroBlock)); }   // every object ended, every block freed once
static void Tables()
{
    int i; for (i = 0; i < 480; ++i) g_gameTable[i] = &Trap; for (i = 0; i < 79; ++i) g_thingTable[i] = g_bodyTable[i] = &Trap;
    g_gameTable[7] = &Frame; g_gameTable[8] = &Start; g_gameTable[70] = &GetHero; g_gameTable[370] = &Movie; g_gameTable[379] = &PauseAll;
}
#define CHECK(x) if (!(x)) { std::printf("00df4be0_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
extern "C" Handle* __fastcall HandleSet(Handle* to, int, const Handle* from) { if (to != &g_slot) Unexpected(); Log("cast = %s;", Number(from)); to->Data = from->Data; return to; }
static const float* g_health;
static float __fastcall GetHealth(void* g, int, const Thing* t) { Game(g); Log("health %s;", Name(t)); return *g_health++; }
int main()
{
    Tables(); g_gameTable[264] = &GetHealth;
    static const float dead[] = { 0.0f }, two[] = { 50.0f, 0.25f, 0.0f }, below[] = { -1.0f }, alive[] = { 9.0f, 9.0f, 9.0f, 9.0f };
#define BEGIN "copy Me;predicate Me;~Me;frame;"
#define SCENE "+2;start Hero 2;cast Hero;cast = 2;+3;movie '' 3;pause 1;macro CS_KRAKEN_OUTRO hero handle;01;pause 0;die movie handle;-3;~cast;die hero handle;-2;"
    g_health = dead; Run(1); CHECK(!std::strcmp(g_log, BEGIN) && Whole(0));                                     // the thread ends after the first frame: no handle was made
    g_health = dead; Run(4); CHECK(!std::strcmp(g_log, BEGIN "+1;health Me;" SCENE "frame;frame;-1;") && Whole(2));
    g_health = two; Run(5); CHECK(!std::strcmp(g_log, BEGIN "+1;health Me;frame;health Me;frame;health Me;" SCENE "frame;-1;") && Whole(2));
    g_health = below; Run(3); CHECK(!std::strcmp(g_log, BEGIN "+1;health Me;" SCENE "frame;-1;") && Whole(2));
    g_health = alive; Run(3); CHECK(!std::strcmp(g_log, BEGIN "+1;health Me;frame;health Me;frame;-1;") && Whole(0));   // ended while the kraken lives
    g_health = dead; Run(2); CHECK(!std::strcmp(g_log, BEGIN "+1;health Me;-1;") && Whole(0));                          // ended when it is dead: no cutscene
    std::printf("00df4be0_TEST PASS\n");
    return 0;
}
