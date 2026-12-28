// Behaviour test of 0x00CE15E0 CTargetForKey::Main, linked with the row's own object: the removal, the wait for the hit, the cutscene block, the focal site and the end of
// every local, in order.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Row@8=?Main@CTargetForKey@CPersonalScript_GlobalThingsScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:_g_filterTable=??_7CIsThingAlive@NScript@@6B@")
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
#pragma comment(linker, "/alternatename:??4CBaseObject@@IAEAAV0@ABV0@@Z=@BaseSet@12")
#pragma comment(linker, "/alternatename:??4?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEAAV0@ABV0@@Z=@PointerSet@12")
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
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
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
#define CHECK(x) if (!(x)) { std::printf("00ce15e0_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
struct Pointer { const char* Data; Block* Info; };
extern "C" void* __fastcall BaseSet(void* to, int, const void* from) { if (to != &g_slot) Unexpected(); Log("cast = %s;", Number(from)); return to; }
extern "C" Pointer* __fastcall PointerSet(Pointer* to, int, const Pointer* from) { if (static_cast<void*>(to) != &g_slot.Data || from != static_cast<void*>(&g_handle[0]->Data)) Unexpected(); to->Data = from->Data; return to; }
static int g_quest, g_hitAt, g_hits; static bool& Done() { return *reinterpret_cast<bool*>(g_self.Raw + 0x1C); }
static bool __fastcall Hit(const Thing* t, int, const Text* name) { Log("hit %s '%s';", Name(t), name->Chars); return ++g_hits >= g_hitAt; }
static void __fastcall SetData(Body* b, int, const Text* t) { Log("data %s %s;", b->Name, t->Chars); }
static Thing* __fastcall ByName(void* g, int, Thing* to, const Text* name) { Game(g); Log("thing %s;", name->Chars); return Give(to, &g_siteBody); }
static Thing* __fastcall Nearest(void* g, int, Thing* to, const Thing* t, const Text* name) { Game(g); Log("nearest %s %s;", Name(t), name->Chars); return Give(to, &g_keyBody); }
static Body g_madeBody = { g_bodyTable, "Made" };
static Thing* __fastcall Create(void* g, int, Thing* to, const Text* what, const Thing* on, const Text* bone) { Game(g); Log("create %s %s '%s';", what->Chars, Name(on), bone->Chars); return Give(to, &g_madeBody); }
static void __fastcall Remove(void* g, int, const Thing* t, int a, int b) { Game(g); Log("remove %s %s%s;", Name(t), Bool(a), Bool(b)); Log("done %s;", Bool(Done())); }
static bool __fastcall Quest(void* g, int, const Text* name) { Game(g); Log("quest %s;", name->Chars); return g_quest != 0; }
static void __fastcall Pause(void* g, int, float s) { Game(g); if (s != 1.0f) Unexpected(); Log("wait 1;"); }
static void __fastcall Keep(void* g, int, const Thing* t, int b) { Game(g); Log("keep %s %s;", Name(t), Bool(b)); }
static void Go(int termAt, bool done, int quest, int hitAt) { Done() = done; g_quest = quest; g_hitAt = hitAt; g_hits = 0; Run(termAt); }
int main()
{
    Tables(); g_gameTable[72] = &ByName; g_gameTable[77] = &Nearest; g_gameTable[99] = &Create; g_gameTable[108] = &Remove; g_gameTable[284] = &Quest; g_gameTable[376] = &Pause; g_gameTable[477] = &Keep;
    g_thingTable[21] = &Hit; g_bodyTable[4] = &SetData;
#define BEGIN "copy Me;predicate Me;~Me;frame;"
#define SCENE "nearest Me GenerateKeyHere;+1;start Hero 1;create OBJECT_SILVER_KEY Key '';~Made;cast HERO;cast = 1;+2;movie '' 2;pause 1;wait 1;macro CS_STANDING_STONE hero handle;01;pause 0;die movie handle;-2;~cast;die hero handle;-1;" \
              "thing EndGameFocalSite;keep Site 1;data Site TXT_CLICK_NOTHING_STUCK;remove Me 01;done 1;~Site;~Key;"
    Go(1, false, 0, 1); CHECK(!std::strcmp(g_log, BEGIN) && Whole(0) && !Done());
    Go(99, false, 0, 3); CHECK(!std::strcmp(g_log, BEGIN "quest Q_MinionCamp;hit Me '';frame;hit Me '';frame;hit Me '';" SCENE) && Whole(2) && Done());
    Go(99, true, 0, 1); CHECK(!std::strcmp(g_log, BEGIN "remove Me 01;done 1;hit Me '';" SCENE) && Whole(2) && Done());              // done before: the quest is not asked, the rest runs again
    Go(99, false, 1, 1); CHECK(!std::strcmp(g_log, BEGIN "quest Q_MinionCamp;remove Me 01;done 0;hit Me '';" SCENE) && Whole(2) && Done());
    Go(2, false, 1, 1); CHECK(!std::strcmp(g_log, BEGIN "quest Q_MinionCamp;") && Whole(0) && !Done());                              // ended before the removal
    Go(3, false, 0, 9); CHECK(!std::strcmp(g_log, BEGIN "quest Q_MinionCamp;hit Me '';frame;hit Me '';frame;") && Whole(0) && !Done());   // ended while it waits
    Go(2, false, 0, 1); CHECK(!std::strcmp(g_log, BEGIN "quest Q_MinionCamp;hit Me '';") && Whole(0) && !Done());                    // ended when it was hit
    std::printf("00ce15e0_TEST PASS\n");
    return 0;
}
