// Behaviour test for 0x00EE2DB0: NScript::CV_TravellingHeroesScript::PlayCutscene(CCharString)
// It links the row's own object. The game interface, the text class, CBaseObject, the cast map and RunCutsceneMacro are stand-ins of the test that write down every call; the handles' counted
// blocks are real, and their release goes through operator delete, which the test defines itself. Expected from the code of Fable.exe: the hero is put under scripted control with priority 4 and enters the cast as HERO, the handles at +0x48, +0x58 and +0x68 as
// RIVAL, GIRL and BOY; the cut-scene runs in a movie sequence, paused and with the camera fixed; the argument map at +0x80 is cleared; every handle is released once.
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_trace[600];
static void Trace(const char* what) { if (strlen(g_trace) + strlen(what) < 590) { strcat(g_trace, what); strcat(g_trace, " "); } }
struct Counted { unsigned long count; void (__fastcall* release)(void*); void* data; bool deleted; };
struct Handle { void* table; void* pointers; void* data; Counted* info; };
struct Text { const char* text; };
static Counted g_heroBlock, g_movieBlock, g_blocks[3], g_oldBlocks[4];
static int g_released[9], g_heroThing, g_texts, g_bases, g_paused, g_fixed;
static bool g_heroRefused, g_movieEmpty, g_noBlocks, g_oldEntries;
extern "C" void Unused() { printf("a function was called that the row does not use\n"); ++g_fails; }
static void __fastcall Release(void* data) { int which = (int*)data - g_released; CHECK(which >= 0 && which < 9); if (which >= 0 && which < 9) ++g_released[which]; }
void operator delete(void* block)
{
    Counted* all[] = { &g_heroBlock, &g_movieBlock, g_blocks, g_blocks + 1, g_blocks + 2, g_oldBlocks, g_oldBlocks + 1, g_oldBlocks + 2, g_oldBlocks + 3 }; int found = 0;
    for (int i = 0; i < 9; ++i) if (block == all[i]) { ++found; CHECK(all[i]->count == 0 && !all[i]->deleted && g_released[i] == 1); all[i]->deleted = true; }
    CHECK(found == 1);
}
static void Fill(Counted& block, int which) { block.count = 1; block.release = Release; block.data = &g_released[which]; block.deleted = false; g_released[which] = 0; }
extern "C" Handle* __fastcall BaseConstruct(Handle* object, int) { object->table = 0; object->pointers = 0; ++g_bases; return object; }
extern "C" void __fastcall BaseDestroy(Handle*, int) { --g_bases; }
extern "C" Handle* __fastcall BaseAssign(Handle* object, int, const Handle*) { return object; }
extern "C" Text* __fastcall TextConstruct(Text* object, int, const char* text, long length) { CHECK(length == -1); object->text = text; ++g_texts; return object; }
extern "C" void __fastcall TextDestroy(Text* object, int) { CHECK(object->text != 0); object->text = 0; --g_texts; }
static void* g_interface[500]; static void** g_game = g_interface;     // the script holds a reference to the interface, whose first word is its table
static unsigned long g_script[64]; static void* g_cast; static Handle g_entries[5]; static const char* g_keys[5]; static int g_entryCount;
extern "C" Handle* __fastcall CastIndex(void* cast, int, const Text* key)
{
    CHECK(!g_cast || g_cast == cast); g_cast = cast; Trace(key->text); CHECK(g_entryCount < 5); if (g_entryCount == 5) --g_entryCount;
    if (!g_entryCount) { void** tree = (void**)cast; void** top = (void**)tree[0]; CHECK(tree[1] == 0 && !*(char*)top && !top[1] && top[2] == top && top[3] == top); tree[1] = (void*)1; ((void**)tree[0])[1] = (void*)0x1234; }   // the count and the root of the tree
    g_keys[g_entryCount] = key->text; Handle* entry = &g_entries[g_entryCount++]; memset(entry, 0, sizeof *entry);
    if (g_oldEntries) { int old = g_entryCount - 1; entry->data = &g_released[5 + old]; entry->info = &g_oldBlocks[old]; Fill(g_oldBlocks[old], 5 + old); }   // an entry that has a handle already
    return entry;
}
static void DropEntries() { for (int i = 0; i < g_entryCount; ++i) if (g_entries[i].info && !--g_entries[i].info->count) { g_entries[i].info->release(g_entries[i].info->data); operator delete(g_entries[i].info); } g_entryCount = 0; }
static void* __fastcall GetHero(void* game, int) { CHECK(game == &g_game); Trace("hero"); return &g_heroThing; }
static bool __fastcall StartScripting(void* game, int, void* thing, Handle* hero, int priority)
{
    CHECK(game == &g_game && thing == &g_heroThing && priority == 4 && !hero->data && !hero->info); Trace("script"); if (g_heroRefused) return false;
    hero->data = &g_heroThing; hero->info = &g_heroBlock; Fill(g_heroBlock, 0); return true;
}
static void __fastcall StartMovie(void* game, int, const Text* name, Handle* movie)
{
    CHECK(game == &g_game && !*name->text && !movie->data && !movie->info); Trace("movie"); if (g_movieEmpty) return;
    movie->data = &g_released[1]; movie->info = &g_movieBlock; Fill(g_movieBlock, 1);
}
static void __fastcall FixCamera(void* game, int, bool fix) { CHECK(game == &g_game && g_fixed == !fix); g_fixed = fix; Trace(fix ? "fix" : "unfix"); }
static void __fastcall Pause(void* game, int, bool pause) { CHECK(game == &g_game && g_paused == !pause); g_paused = pause; Trace(pause ? "pause" : "unpause"); }
extern "C" void __fastcall ArgumentsClear(void* arguments, int) { CHECK(arguments == (char*)g_script + 0x80); Trace("clear"); }
extern "C" void __fastcall CastErase(void* cast, int, void* root) { CHECK(cast == g_cast && root == (void*)0x1234); Trace("erase"); DropEntries(); }
static const char* const g_expected[] = { "HERO", "RIVAL", "GIRL", "BOY" };
extern "C" void __fastcall RunCutscene(const Text* name, void* cast, void* flags, void* arguments, bool a5, bool a6)
{
    CHECK(!strcmp(name->text, "CS_NAME") && cast == g_cast && !flags && arguments == (char*)g_script + 0x80 && !a5 && a6); CHECK(g_paused && g_fixed && g_entryCount == 4); Trace("run");
    CHECK(!g_heroRefused ? g_heroBlock.count == 2 && g_entries[0].data == &g_heroThing && g_entries[0].info == &g_heroBlock : !g_entries[0].data && !g_entries[0].info);
    for (int k = 0; k < 4; ++k) CHECK(!g_oldEntries || g_released[5 + k] == 1 && g_oldBlocks[k].deleted);
    for (int i = 0; i < 4; ++i) CHECK(!strcmp(g_keys[i], g_expected[i]));
    { const Handle* member = (const Handle*)((char*)g_script + 0x48); if (g_noBlocks) CHECK(g_entries[1].data == (g_oldEntries ? member->data : 0) && !g_entries[1].info); else CHECK(g_entries[1].data == member->data && g_entries[1].info == member->info && member->info->count == 2); }   // the assignment compares the blocks: no block, no copy
    { const Handle* member = (const Handle*)((char*)g_script + 0x58); if (g_noBlocks) CHECK(g_entries[2].data == (g_oldEntries ? member->data : 0) && !g_entries[2].info); else CHECK(g_entries[2].data == member->data && g_entries[2].info == member->info && member->info->count == 2); }   // the assignment compares the blocks: no block, no copy
    { const Handle* member = (const Handle*)((char*)g_script + 0x68); if (g_noBlocks) CHECK(g_entries[3].data == (g_oldEntries ? member->data : 0) && !g_entries[3].info); else CHECK(g_entries[3].data == member->data && g_entries[3].info == member->info && member->info->count == 2); }   // the assignment compares the blocks: no block, no copy
}
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unused")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unused")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_Unused")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z=@CastErase@12")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseDestroy@8")
#pragma comment(linker, "/alternatename:?clear@?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAEXXZ=@ArgumentsClear@8")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@RunCutscene@24")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextDestroy@8")
#pragma comment(linker, "/alternatename:??4CBaseObject@@IAEAAV0@ABV0@@Z=@BaseAssign@12")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z=@CastIndex@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextConstruct@16")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseConstruct@8")
extern "C" void __fastcall Function(void* script, int, Text name);
#pragma comment(linker, "/alternatename:@Function@12=?PlayCutscene@CV_TravellingHeroesScript@NScript@@QAEXVCCharString@@@Z")
int main()
{
    for (int i = 0; i < 500; ++i) g_interface[i] = (void*)Unused;
    g_interface[8] = (void*)StartScripting; g_interface[70] = (void*)GetHero; g_interface[370] = (void*)StartMovie; g_interface[371] = (void*)FixCamera; g_interface[379] = (void*)Pause;
    for (int variant = 0; variant < 16; ++variant)
    {
        g_heroRefused = (variant & 1) != 0; g_movieEmpty = (variant & 2) != 0; g_noBlocks = (variant & 4) != 0; g_oldEntries = (variant & 8) != 0;
        memset(g_script, 0x5A, sizeof g_script); g_script[0x40 / 4] = (unsigned long)&g_game; g_trace[0] = 0; g_cast = 0; g_entryCount = g_texts = g_bases = g_paused = g_fixed = 0; memset(g_released, 0, sizeof g_released);
        { Handle* member = (Handle*)((char*)g_script + 0x48); member->data = &g_released[2]; member->info = g_noBlocks ? 0 : &g_blocks[0]; Fill(g_blocks[0], 2); }
        { Handle* member = (Handle*)((char*)g_script + 0x58); member->data = &g_released[3]; member->info = g_noBlocks ? 0 : &g_blocks[1]; Fill(g_blocks[1], 3); }
        { Handle* member = (Handle*)((char*)g_script + 0x68); member->data = &g_released[4]; member->info = g_noBlocks ? 0 : &g_blocks[2]; Fill(g_blocks[2], 4); }
        const char* want = "hero script HERO RIVAL GIRL BOY movie pause fix run unfix clear unpause erase ";
        unsigned long before[64]; memcpy(before, g_script, sizeof before); Text name; name.text = "CS_NAME"; ++g_texts;
        Function(g_script, 0, name);
        CHECK(!strcmp(g_trace, want)); if (strcmp(g_trace, want)) printf("%s\n", g_trace);
        CHECK(!memcmp(before, g_script, sizeof before) && !g_texts && !g_bases && !g_paused && !g_fixed && !g_entryCount);
        CHECK(g_heroRefused ? !g_released[0] : g_released[0] == 1 && g_heroBlock.deleted); CHECK(g_movieEmpty ? !g_released[1] : g_released[1] == 1 && g_movieBlock.deleted);
        if (!g_noBlocks) CHECK(g_blocks[0].count == 1 && !g_blocks[0].deleted && !g_released[2]);
        if (!g_noBlocks) CHECK(g_blocks[1].count == 1 && !g_blocks[1].deleted && !g_released[3]);
        if (!g_noBlocks) CHECK(g_blocks[2].count == 1 && !g_blocks[2].deleted && !g_released[4]);
    }
    printf(g_fails ? "00ee2db0_TEST FAIL\n" : "00ee2db0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
