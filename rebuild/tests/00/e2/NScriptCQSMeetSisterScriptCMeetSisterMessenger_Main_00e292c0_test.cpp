// Behaviour test of 0x00E292C0 CMeetSisterMessenger::Main, linked with the row's own object: the wait for the region, the hold on the messenger and the hero, the cast, the
// cutscene and the end of every local, in order.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Row@8=?Main@CMeetSisterMessenger@CQS_MeetSisterScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseEnd@8")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=@HandleSet@12")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@Valid@8")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@LetGo@8")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z=@MapAt@12")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z=@MapErase@12")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@Macro@24")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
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

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Thing { void** Table; struct Body* Data; Block* Info; };                                  // engine/CScriptThing.h, 12 bytes; Data: a stand-in body
struct Body { const char* Name; bool Alive; };
struct Handle { void* Table; void* Pointer; const char* Data; Block* Info; };                    // the scripted and the movie handle, 16 bytes
struct Text { const char* Chars; };
static char g_log[4096];
static void Log(const char* format, const char* a = "", const char* b = "", const char* c = "") { char t[256]; std::sprintf(t, format, a, b, c); if (std::strlen(g_log) + std::strlen(t) < sizeof g_log) std::strcat(g_log, t); }
static const char* Bool(int b) { return (b & 0xFF) ? "1" : "0"; }
static Block* g_freed[16]; static int g_frees;
void operator delete(void* p) { for (int i = 0; i < g_frees; ++i) if (g_freed[i] == p) Unexpected(); if (g_frees < 16) g_freed[g_frees++] = static_cast<Block*>(p); else Unexpected(); }
static void __fastcall Die(void* data) { Log("die %s;", static_cast<const char*>(data)); }
static Block* Hold(Block* b, const char* name) { b->Count = 1; b->Delete = &Die; b->Data = const_cast<char*>(name); return b; }
static void* g_thingTable[79];
static int g_texts;
extern "C" Text* __fastcall TextMake(Text* t, int, const char* s, long n) { if (n != -1) Unexpected(); t->Chars = s; ++g_texts; return t; }
extern "C" void __fastcall TextEnd(Text* t, int) { if (!t->Chars) Unexpected(); t->Chars = 0; --g_texts; }
static Handle* g_handle[4]; static int g_handles, g_alive;                                       // handles are numbered in the order they are made
static const char* Number(const void* h) { static const char* n[4] = { "1", "2", "3", "4" }; for (int i = 0; i < g_handles; ++i) if (g_handle[i] == h) return n[i]; return "?"; }
extern "C" void* __fastcall BaseMake(Handle* h, int) { static Block wrong; if (g_handles == 4) Unexpected(); g_handle[g_handles++] = h; ++g_alive; h->Pointer = 0; h->Data = "not set"; h->Info = &wrong; Log("+%s;", Number(h)); return h; }
extern "C" void __fastcall BaseEnd(Handle* h, int) { --g_alive; Log("-%s;", Number(h)); }
static void Fill(Handle* h, Block* b, const char* name) { if (h->Data || h->Info) Unexpected(); h->Info = Hold(b, name); h->Data = name; }
static void* g_gameTable[480]; static void** g_game = g_gameTable; static Block g_movieBlock;
static void Game(const void* g) { if (g != &g_game) Unexpected(); }
static void __fastcall Trap(void*) { Unexpected(); }
static void __fastcall Movie(void* g, int, const Text* t, Handle* h) { Game(g); Log("movie '%s' %s;", t->Chars, Number(h)); Fill(h, &g_movieBlock, "movie handle"); }
static void __fastcall PauseAll(void* g, int, int b) { Game(g); Log("pause %s;", Bool(b)); }
static void __fastcall Remove(void* g, int, const Thing* t, int a, int b) { Game(g); Log("remove %s %s%s;", t->Data->Name, Bool(a), Bool(b)); }
static int g_checks, g_termAt;
#define CHECK(x) if (!(x)) { std::printf("00e292c0_TEST FAIL line %d [%s]\n", __LINE__, g_log); return 1; }
struct Node { bool Color; Node* Parent; Node* Left; Node* Right; char Value[0x14]; };            // stlport/fable_map.h
struct Map { Node* Header; long Count; };
static union { unsigned char Raw[0x20]; void* Align; } g_self;
static Body g_me = { "Me", true }, g_heroBody = { "Hero", true }; static Thing g_hero; static Block g_meBlock, g_heroBlock;
static int g_regionAt, g_regions, g_startAt, g_starts, g_valid, g_erased; static Map* g_map; static Handle g_slot[2]; static Node g_root;
extern "C" bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); return ++g_checks >= g_termAt; }
static void __fastcall Frame(void* g) { Game(g); Log("frame;"); }
static bool __fastcall Region(void* g, int, const Text* t) { Game(g); if (std::strcmp(t->Chars, "ArenaExterior")) Unexpected(); Log("region;"); return ++g_regions >= g_regionAt; }
static Thing* __fastcall GetHero(void* g) { Game(g); return &g_hero; }
static bool __fastcall Start(void* g, int, const Thing* t, Handle* h, int priority)
{
    Game(g); if (priority != 4) Unexpected(); Log("start %s %s;", t->Data->Name, Number(h));
    if (t == &g_hero) { Fill(h, &g_heroBlock, "hero handle"); return false; }                    // the row does not read the answer for the hero
    if (++g_starts < g_startAt) return false; Fill(h, &g_meBlock, "messenger handle"); return true;
}
extern "C" bool __fastcall Valid(const Handle* h, int) { Log("valid %s;", Number(h)); return g_valid != 0; }
extern "C" void __fastcall LetGo(Handle* h, int) { Log("let go %s;", Number(h)); }
extern "C" Handle* __fastcall MapAt(Map* m, int, const Text* key)
{
    Node* n = m->Header; if (!m->Count) { if (!n || n->Color || n->Parent || n->Left != n || n->Right != n) Unexpected(); g_map = m; n->Parent = &g_root; } else if (m != g_map) Unexpected();
    Log("cast %s;", key->Chars); return &g_slot[m->Count++];
}
extern "C" Handle* __fastcall HandleSet(Handle* to, int, const Handle* from) { if (to != &g_slot[0] && to != &g_slot[1]) Unexpected(); Log("cast = %s;", Number(from)); to->Data = from->Data; return to; }
extern "C" void __fastcall MapErase(Map* m, int, Node* root) { if (m != g_map || root != &g_root || root != m->Header->Parent) Unexpected(); ++g_erased; Log("~cast;"); }
extern "C" void __fastcall Macro(const Text* name, Map* cast, void* flags, void* args, int a, int b)
{
    if (cast != g_map || cast->Count != 2 || flags || args) Unexpected();
    Log("macro %s %s, %s", name->Chars, g_slot[0].Data, g_slot[1].Data); Log(" %s%s;", Bool(a), Bool(b));
}
extern "C" void __fastcall Row(void*, int);
static void Go(int termAt, int regionAt, int startAt, int valid)
{
    g_log[0] = 0; g_frees = g_texts = g_handles = g_alive = g_checks = g_regions = g_starts = g_erased = 0; g_map = 0; g_termAt = termAt; g_regionAt = regionAt; g_startAt = startAt; g_valid = valid;
    *reinterpret_cast<void***>(g_self.Raw + 4) = reinterpret_cast<void**>(&g_game); Thing* me = reinterpret_cast<Thing*>(g_self.Raw + 8); me->Table = g_hero.Table = g_thingTable; me->Data = &g_me; g_hero.Data = &g_heroBody;
    Row(g_self.Raw, 0);
}
static bool Whole(int frees) { return !g_texts && !g_alive && g_erased == (g_map != 0) && g_frees == frees && (frees < 1 || g_freed[0] == (frees == 1 ? &g_meBlock : &g_movieBlock)) && (frees < 3 || (g_freed[1] == &g_heroBlock && g_freed[2] == &g_meBlock)); }
int main()
{
    int i; for (i = 0; i < 480; ++i) g_gameTable[i] = &Trap; for (i = 0; i < 79; ++i) g_thingTable[i] = &Trap;
    g_gameTable[7] = &Frame; g_gameTable[8] = &Start; g_gameTable[12] = &Region; g_gameTable[70] = &GetHero; g_gameTable[108] = &Remove; g_gameTable[370] = &Movie; g_gameTable[379] = &PauseAll;
#define SCENE "start Hero 2;cast Hero;cast = 2;cast Messenger;cast = 1;+3;movie '' 3;pause 1;macro CS_ARENA_LEAVE_THERESA_01 hero handle, messenger handle 01;remove Me 01;pause 0;die movie handle;-3;die hero handle;-2;die messenger handle;-1;~cast;"
    Go(99, 1, 1, 0); CHECK(!std::strcmp(g_log, "region;+1;+2;valid 1;start Me 1;" SCENE) && Whole(3));
    Go(99, 3, 3, 1); CHECK(!std::strcmp(g_log, "region;frame;region;frame;region;+1;+2;valid 1;let go 1;start Me 1;frame;start Me 1;frame;start Me 1;" SCENE) && Whole(3));
    Go(2, 9, 1, 0); CHECK(!std::strcmp(g_log, "region;frame;region;frame;") && Whole(0) && !g_handles);                                              // ended while the region loads
    Go(1, 1, 1, 0); CHECK(!std::strcmp(g_log, "region;") && Whole(0) && !g_handles);                                                                 // ended when it is loaded
    Go(3, 1, 9, 0); CHECK(!std::strcmp(g_log, "region;+1;+2;valid 1;start Me 1;frame;start Me 1;frame;-2;-1;") && Whole(0));                         // ended while the messenger is not free
    Go(2, 1, 1, 0); CHECK(!std::strcmp(g_log, "region;+1;+2;valid 1;start Me 1;-2;die messenger handle;-1;") && Whole(1));                           // ended when it is held
    std::printf("00e292c0_TEST PASS\n");
    return 0;
}
