// Behaviour test of 0x00EA59E0 NScript::CV_LostTraderScript::CLostTraderBrother::Main(), linked with the row's own object.
// Every function outside and every virtual slot the row uses is a stand-in that writes its name and what it was given into a log and gives back the answer
// of the scenario; anything else ends the test. `F` = one frame passes (NewScriptFrame), `?` = the question whether the thread ends.
// The logs below were written down from runs of the row itself, whose bytes are those of Fable.exe: they hold the row to what retail does.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@Same@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextStart@16")
#pragma comment(linker, "/alternatename:??0CScriptGameResourceObjectMovieBase@@QAE@XZ=@HandleStart@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@ABV0@@Z=@ThingCopy@12")
#pragma comment(linker, "/alternatename:??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z=@E1@16")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@Nothing@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@8")
#pragma comment(linker, "/alternatename:??1CIsThingAlive@NScript@@UAE@XZ=@PredicateEnd@8")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectMovieBase@@UAE@XZ=@HandleEnd@8")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingEnd@8")
#pragma comment(linker, "/alternatename:??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z=@HandleAssign@12")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z=@E2@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=@TextPlus@12")
#pragma comment(linker, "/alternatename:?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z=@E3@16")
#pragma comment(linker, "/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@E4@8")
#pragma comment(linker, "/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=@E5@8")
#pragma comment(linker, "/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=@E6@8")
#pragma comment(linker, "/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=@GetScriptThing@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=@E7@12")
#pragma comment(linker, "/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=@E8@8")
#pragma comment(linker, "/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=@IsValid@8")
#pragma comment(linker, "/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=@E9@28")
#pragma comment(linker, "/alternatename:?NullCoord@CScriptThing@@1VC3DVector@@A=_g_nullCoord")
#pragma comment(linker, "/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=@HandleRelease@8")
#pragma comment(linker, "/alternatename:?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z=@E10@24")
#pragma comment(linker, "/alternatename:?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z=@SetPredicate@12")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=@E11@32")
#pragma comment(linker, "/alternatename:?WatchForQuestFailureState@CV_LostTraderScript@NScript@@QAEXVCScriptThing@@@Z=@E12@20")
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z=@E13@12")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_def")
#pragma comment(linker, "/alternatename:??1CSpawnedFuncBase@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??RCIsThingAlive@NScript@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_G?$CSpawnedFunc1@VCV_LostTraderScript@NScript@@VCScriptThing@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCIsThingAlive@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCPredicateBase@NScript@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInterrupted@CSpawnedFuncBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Restart@CSuspendableProcessMicrothread@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RunSuspendableProcess@CSuspendableProcessMicrothread@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SuspendableProcess@?$CSpawnedFunc1@VCV_LostTraderScript@NScript@@VCScriptThing@@@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:@Row@8=?Main@CLostTraderBrother@CV_LostTraderScript@NScript@@EAEXXZ")
#pragma comment(linker, "/alternatename:_g_aliveTable=??_7CIsThingAlive@NScript@@6B@")
#pragma comment(linker, "/alternatename:_g_consciousTable=_g_zero")

extern "C" void __cdecl Unexpected();
struct Chars { const char* Text; long Length; };                                                 // fable_string.h: the characters and their number stand first in the string data
struct Str { Chars* Data; };                                                                     // CCharString, 4 bytes; 0 = the empty text
struct Vec { float X, Y, Z; };                                                                   // engine/C3DVector.h
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Impl { void** Table; const char* Name; };                                                 // what a thing or a handle points to
struct Thing { void** Table; Impl* Data; Block* Info; };                                         // engine/CScriptThing.h, 12 bytes
struct Handle { void** Table; long References; Impl* Data; Block* Info; };                       // the scripted-thing and movie handles, 16 bytes
struct Rule { const char* Name; int From, To; long Value; };                                     // the answers number From to To to the question Name
static char g_log[20000]; static int g_logEnd;
static void Stop() { exit(2); }
static void Log(const char* text) { int n = (int)strlen(text); if (g_logEnd + n >= (int)sizeof g_log) Unexpected(); strcpy(g_log + g_logEnd, text); g_logEnd += n; }
extern "C" void __cdecl Unexpected() { printf("00ea59e0_TEST FAIL unexpected call after: %s\n", g_logEnd > 300 ? g_log + g_logEnd - 300 : g_log); Stop(); }
static void LogLong(long v) { char b[20]; sprintf(b, "%ld", v); Log(b); }
static void LogFloat(float v) { char b[40]; sprintf(b, "%.9g", v); Log(b); }
static Chars g_chars[60]; static int g_charsUsed;
static void Set(Str* s, const char* text) { int i; if (!*text) { s->Data = 0; return; } for (i = 0; i < g_charsUsed; ++i) if (!strcmp(g_chars[i].Text, text)) { s->Data = &g_chars[i]; return; } if (g_charsUsed == 60) Unexpected(); g_chars[g_charsUsed].Text = strcpy((char*)malloc(strlen(text) + 1), text); g_chars[g_charsUsed].Length = (long)strlen(text); s->Data = &g_chars[g_charsUsed++]; }
static const char* Text(const Str& s) { return s.Data ? s.Data->Text : ""; }
static void LogText(const char* t) { Log("'"); Log(t); Log("'"); }
static void LogBool(int v) { v &= 0xFF; if (v > 1) LogLong(v); else Log(v ? "true" : "false"); }
static void LogColour(unsigned long v) { char b[20]; sprintf(b, "#%08lx", v); Log(b); }
static void LogVec(const Vec& v) { LogFloat(v.X); Log("/"); LogFloat(v.Y); Log("/"); LogFloat(v.Z); }
static void* g_gameTable[918]; static void* g_thingTable[79]; static void* g_handleTable[30];
extern "C" { void** g_game = g_gameTable; void* g_dstGame = &g_game; bool g_physics; Vec g_nullCoord; Str g_nullText = { 0 }; int g_zero[64]; extern void* g_aliveTable[]; extern void* g_consciousTable[]; }
static union { unsigned char Raw[0x100]; void* Align; } g_self; static unsigned char g_parent[0x200], g_master[0x100], g_defData[0x1000]; extern "C" { void* g_def[2] = { g_defData, 0 }; }
static Block g_things, g_handle, g_movie; static Impl g_impl[40]; static int g_impls, g_strings, g_frames, g_checks, g_stopAt; static void* g_places[20]; static int g_placed;
static const Rule* g_rules; static int g_ruleCount; static struct { const char* Name; int Asked; } g_asked[60]; static int g_askedCount;
static void __fastcall Die(void*) { Unexpected(); }                                              // the test holds one reference to everything: no release is the last one
static Impl* Find(const char* name) { int i; for (i = 0; i < g_impls; ++i) if (!strcmp(g_impl[i].Name, name)) return &g_impl[i]; if (g_impls == 40) Unexpected(); g_impl[g_impls].Table = g_thingTable; g_impl[g_impls].Name = name; return &g_impl[g_impls++]; }
static void Make(Thing* t, const char* name) { t->Table = g_thingTable; t->Data = Find(name); t->Info = &g_things; ++g_things.Count; }
static void Drop(Thing* t) { if (t->Info) --t->Info->Count; t->Info = 0; t->Data = 0; }          // a thing given by value is ended by the function that takes it
static Impl g_bound; static Handle g_handlePool[4]; static Thing g_pool[16]; static unsigned char g_heap[4000]; static int g_heapEnd, g_heapLive;                  // a spawned function may hold things: it is counted where it lies
static long Held(const Block* b) { long n = 0; int i; for (i = 0; i < (int)sizeof g_self.Raw; i += 4) n += *(Block**)(g_self.Raw + i) == b; for (i = 0; i < (int)sizeof g_parent; i += 4) n += *(Block**)(g_parent + i) == b; for (i = 0; i < 16; ++i) n += g_pool[i].Info == b; for (i = 0; i < 4; ++i) n += g_handlePool[i].Info == b; for (i = 0; i < g_heapEnd; i += 4) n += *(Block**)(g_heap + i) == b; return n; }
static void* Hero() { static Thing hero; Make(&hero, "Hero"); --g_things.Count; return &hero; }
static void LogThing(const Thing* t) { Log(t->Data ? t->Data->Name : "none"); }
static void LogPlace(const void* p) { int i; if (!p) { Log("0"); return; } if (p == g_parent || p == g_self.Raw || p == g_master) { Log(p == g_parent ? "parent" : p == g_master ? "master" : "script"); return; } for (i = 0; i < g_placed && g_places[i] != p; ++i) { } if (i == 20) Unexpected(); if (i == g_placed) g_places[g_placed++] = (void*)p; Log("&"); LogLong(i); }
static long Answer(const char* name, long usual)
{
    int i, n; for (i = 0; i < g_askedCount && strcmp(g_asked[i].Name, name); ++i) { }
    if (i == 60) Unexpected(); if (i == g_askedCount) { g_asked[i].Name = name; g_asked[i].Asked = 0; ++g_askedCount; }
    n = ++g_asked[i].Asked; for (i = 0; i < g_ruleCount; ++i) if (!strcmp(g_rules[i].Name, name) && n >= g_rules[i].From && n <= g_rules[i].To) return g_rules[i].Value;
    return usual;
}
static unsigned char g_before[sizeof g_parent + sizeof g_self.Raw + sizeof g_master];
static void Put(const char* where, long value)
{
    char* end; long at = strtol(where + 2, &end, 16); int n = *end == 'l' ? 4 : 1; unsigned char* old = g_before + (where[0] == 'P' ? 0 : where[0] == 'S' ? sizeof g_parent : sizeof g_parent + sizeof g_self.Raw);
    if (*end == 'v') {                                                                            // "P+54v": a vector of value & 15 things with room for value >> 4
        static const char* const names[] = { "one", "two", "three", "four", "five" }; int k; Thing** v = (Thing**)((where[0] == 'P' ? g_parent : g_self.Raw) + at); for (k = 0; k < (value & 15); ++k) Make(&g_pool[k], names[k]);
        v[0] = g_pool; v[1] = g_pool + (value & 15); v[2] = g_pool + (value >> 4); memcpy(old + at, v, 12); return;
    }
    if (*end == 'q') { unsigned char** v = (unsigned char**)(g_defData + at); v[0] = g_defData + 0xC00; v[1] = v[2] = v[0] + 4 * value; return; }   // "D+744q": a vector of so many texts in the definition
    if (*end == 't') { Make((Thing*)(g_self.Raw + at), "Exit"); memcpy(old + at, g_self.Raw + at, 12); return; }                      // "S+1ct": the thing Exit
    if (*end == 'k') { Handle* h = (Handle*)(g_parent + at); g_bound.Table = g_handleTable; h->Table = g_handleTable; h->Data = &g_bound; h->Info = &g_handle; ++g_handle.Count; memcpy(old + at, h, 16); return; }   // "P+58k": a handle that holds something
    if (*end == 'h') { Handle** v = (Handle**)(g_parent + at); v[0] = g_handlePool; v[1] = v[2] = g_handlePool + value; memcpy(old + at, v, 12); return; }   // "P+7ch": a vector of so many empty handles
    memcpy((where[0] == 'P' ? g_parent : where[0] == 'S' ? g_self.Raw : where[0] == 'M' ? g_master : g_defData) + at, &value, n); if (where[0] != 'D') memcpy(old + at, &value, n);
}
static void Later() { int i; for (i = 0; i < g_ruleCount; ++i) if (g_rules[i].Name[1] == '+' && g_rules[i].From == g_frames) Put(g_rules[i].Name, g_rules[i].Value); }   // "P+4b": the byte +0x4b of the parent script is set in frame From ("S" the script itself, "M" the master data, "D" the definition; an l behind it: a long)
static void Begin(const char* what, const void* on) { if (on) { const Impl* d = (const Impl*)on; if (d >= g_impl && d < g_impl + 40) Log(d->Name); else if (*(void***)on == g_thingTable) LogThing((const Thing*)on); else LogPlace(on); Log("."); } Log(what); Log("("); }
static void End() { Log(") "); }
static void Bind(void* handle, Block* block) { Handle* h = (Handle*)handle; if (!h->Table) h->Table = g_handleTable; if (h->Info) Unexpected(); g_bound.Table = g_handleTable; h->Data = &g_bound; h->Info = block; ++block->Count; }
// the map of a cut scene's cast: name -> handle; its header block {.., count at +4} is the row's own
static struct { const char* Name; Handle H; } g_cast[4]; static int g_castSize;
static void* MapAt(void* map, const char* name) { int i; for (i = 0; i < g_castSize && strcmp(g_cast[i].Name, name); ++i) { } if (i == 4) Unexpected(); if (i == g_castSize) { memset(&g_cast[i], 0, sizeof g_cast[i]); g_cast[i].Name = name; ++g_castSize; ++((long*)map)[1]; } return &g_cast[i].H; }
static void MapEnd() { int i; for (i = 0; i < g_castSize; ++i) if (g_cast[i].H.Info) --g_cast[i].H.Info->Count; g_castSize = 0; }
// a spawned function (engine/CSpawnedFunc.h): the member function at +0x34, its object at +0x38; one with an argument holds the thing at +0x3c. The first kind is run at once
static void Spawn(char* f, bool plain) { --g_heapLive; if (plain) { Log("runs "); (*(void (__fastcall**)(void*, int))(f + 0x34))(*(void**)(f + 0x38), 0); return; } Log("on "); LogPlace(*(void**)(f + 0x38)); Log(" with "); LogThing((Thing*)(f + 0x3c)); Log(" "); }
extern "C" {
void* __fastcall TextStart(Str* s, int, const char* text, long length) { if (length != -1) Unexpected(); Set(s, text); ++g_strings; return s; }
void* __fastcall TextCopy(Str* s, int, const Str* other) { s->Data = other->Data; ++g_strings; return s; }
void* __fastcall TextNone(Str* s, int) { s->Data = 0; ++g_strings; return s; }
void __fastcall TextEnd(Str*, int) { --g_strings; }
void* __fastcall TextAssign(Str* s, int, const Str* other) { s->Data = other->Data; return s; }
void* __fastcall TextSet(Str* s, int, const char* text) { Set(s, text); return s; }
const char* __fastcall TextChars(const Str* s, int) { return Text(*s); }
void* __fastcall TextPlus(Str* result, const Str* a, const Str* b) { char t[200]; strcpy(t, Text(*a)); strcat(t, Text(*b)); Set(result, t); ++g_strings; return result; }
void* __fastcall TextPlusChars(Str* result, const char* a, const Str* b) { char t[200]; strcpy(t, a); strcat(t, Text(*b)); Set(result, t); ++g_strings; return result; }
void* __fastcall TextOfLong(Str* result, long v) { char t[20]; sprintf(t, "%ld", v); Set(result, t); ++g_strings; return result; }
long __fastcall CompareChars(const char* a, const char* b) { return strcmp(a, b); }
void* __fastcall DefinitionText(const void* s, int, Str* result) { char t[20]; sprintf(t, "D+%x", (int)((const unsigned char*)s - g_defData)); Set(result, t); ++g_strings; return result; }
void __fastcall Nothing(void*, int) { }
void* __fastcall Same(void* p, int) { return p; }
void* __fastcall SameOf(void* p, int, const void*) { return p; }
void* __fastcall ThingCopy(Thing* t, int, const Thing* other) { t->Table = g_thingTable; t->Data = other->Data; t->Info = other->Info; if (t->Info) ++t->Info->Count; return t; }
void* __fastcall ThingAssign(Thing* t, int, const Thing* other) { if (other->Info) ++other->Info->Count; if (t->Info) --t->Info->Count; t->Data = other->Data; t->Info = other->Info; return t; }
void* __fastcall ThingNone(Thing* t, int) { t->Table = g_thingTable; t->Data = 0; t->Info = 0; return t; }
void __fastcall ThingEnd(Thing* t, int) { Drop(t); }
void* __fastcall ThingDelete(Thing* t, int, int flags) { if (flags & 1) Unexpected(); Drop(t); return t; }                // slot 0, as a vector ends its things
void* __fastcall HandleStart(Handle* h, int) { h->Table = g_handleTable; h->Data = 0; h->Info = 0; return h; }
void* __fastcall HandleCopy(Handle* h, int, const Handle* other) { h->Table = g_handleTable; h->Data = other->Data; h->Info = other->Info; if (h->Info) ++h->Info->Count; return h; }
void* __fastcall HandleAssign(Handle* h, int, const Handle* other) { if (other->Info) ++other->Info->Count; if (h->Info) --h->Info->Count; h->Data = other->Data; h->Info = other->Info; return h; }
void __fastcall HandleEnd(Handle* h, int) { if (h->Info) --h->Info->Count; }
void __fastcall PointerEnd(Handle* h, int) { if (((Block**)h)[1]) --((Block**)h)[1]->Count; }
bool __fastcall IsValid(const Handle* h, int) { Begin("IsValid", h); End(); return Answer("IsValid", h->Data != 0) != 0; }
void __fastcall HandleRelease(Handle* h, int) { Begin("Release", h); End(); if (h->Info) --h->Info->Count; h->Data = 0; h->Info = 0; }
void* __fastcall GetScriptThing(const Handle* h, int, Thing* result) { Begin("GetScriptThing", h); End(); Make(result, "Scripted"); return result; }
bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); Log("? "); return ++g_checks == g_stopAt; }
void __fastcall SetPredicate(void* self, int, void** p)                                          // the tables stand in front of the things: And And Alive thing Alive thing ..
{
    int tables = 0; if (self != g_self.Raw) Unexpected(); Log("Predicate(");
    while (p[tables] != (void*)g_thingTable && p[tables] != 0 && tables < 8 && (void**)p[tables] != g_aliveTable && (void**)p[tables] != g_consciousTable) ++tables;
    for (p += tables; ; p += 4) { Log((void**)p[0] == g_consciousTable ? "conscious " : (void**)p[0] == g_aliveTable ? "alive " : "other "); LogThing((Thing*)(p + 1)); if (!tables--) break; Log(", "); }
    End();
}
void __fastcall PredicateEnd(void** p, int) { Thing* t = (Thing*)(p + 1); Drop(t); }
}
void* operator new(unsigned int size) { unsigned* p = (unsigned*)(g_heap + g_heapEnd); size = (size + 7) & ~7; g_heapEnd += size + 8; if (g_heapEnd > (int)sizeof g_heap) Unexpected(); *p = size; ++g_heapLive; return p + 2; }
void operator delete(void* p) { if (!p) return; if (p < (void*)g_heap || p >= (void*)(g_heap + g_heapEnd)) Unexpected(); memset(p, 0, ((unsigned*)p)[-2]); --g_heapLive; }
extern "C" int __cdecl rand() { Begin("rand", 0); End(); return Answer("rand", 0); }
static void __fastcall G7(void* self, int) { if (self != &g_game) Unexpected(); Log("F "); if (++g_frames > 400) Unexpected(); Later(); }
static bool __fastcall G8(void* self, int, const Thing& a0, void* a1, long a2) { if (self != &g_game) Unexpected(); Begin("StartScriptingEntity", 0); LogThing(&a0); Log(", "); LogPlace(a1); Log(", "); LogLong(a2); End(); if (!Answer("StartScriptingEntity", 1)) return false; Bind(a1, &g_handle); return true; }
static bool __fastcall G10(void* self, int) { if (self != &g_game) Unexpected(); Begin("IsActiveThreadTerminating", 0); End(); return Answer("IsActiveThreadTerminating", 0) != 0; }
static void* __fastcall G70(void* self, int) { if (self != &g_game) Unexpected(); Begin("GetHero", 0); End(); return Hero(); }
static void* __fastcall G72(void* self, int, void* result, const Str& a0) { if (self != &g_game) Unexpected(); Begin("GetThingWithScriptName", 0); LogText(Text(a0)); End(); Make((Thing*)result, Text(a0)); return result; }
static void __fastcall G108(void* self, int, const Thing& a0, int a1, int a2) { if (self != &g_game) Unexpected(); Begin("RemoveThing", 0); LogThing(&a0); Log(", "); LogBool(a1); Log(", "); LogBool(a2); End(); }
static void __fastcall G156(void* self, int, float a0) { if (self != &g_game) Unexpected(); Begin("GiveHeroMorality", 0); LogFloat(a0); End(); }
static float __fastcall G264(void* self, int, const Thing& a0) { if (self != &g_game) Unexpected(); Begin("GetHealth", 0); LogThing(&a0); End(); return (float)Answer("GetHealth", 10); }
static void __fastcall G281(void* self, int, const Str& a0, long a1) { if (self != &g_game) Unexpected(); Begin("DeactivateQuestLater", 0); LogText(Text(a0)); Log(", "); LogLong(a1); End(); }
static void __fastcall G288(void* self, int, const Str& a0, int a1, int a2, int a3) { if (self != &g_game) Unexpected(); Begin("SetQuestAsCompleted", 0); LogText(Text(a0)); Log(", "); LogBool(a1); Log(", "); LogBool(a2); Log(", "); LogBool(a3); End(); }
static void __fastcall G309(void* self, int, const Str& a0, int a1, int a2) { if (self != &g_game) Unexpected(); Begin("KickOffQuestStartScreen", 0); LogText(Text(a0)); Log(", "); LogBool(a1); Log(", "); LogBool(a2); End(); }
static void __fastcall G350(void* self, int, const Thing& a0, const Str& a1) { if (self != &g_game) Unexpected(); Begin("MiniMapAddMarker", 0); LogThing(&a0); Log(", "); LogText(Text(a1)); End(); }
static void __fastcall G361(void* self, int, const Thing& a0) { if (self != &g_game) Unexpected(); Begin("ClearThingHasInformation", 0); LogThing(&a0); End(); }
static long __fastcall G364(void* self, int, const Thing& a0, int a1, int a2) { if (self != &g_game) Unexpected(); Begin("AddNewConversation", 0); LogThing(&a0); Log(", "); LogBool(a1); Log(", "); LogBool(a2); End(); return Answer("AddNewConversation", 0); }
static void __fastcall G365(void* self, int, long a0, const Thing& a1) { if (self != &g_game) Unexpected(); Begin("AddPersonToConversation", 0); LogLong(a0); Log(", "); LogThing(&a1); End(); }
static void __fastcall G366(void* self, int, long a0, const Str& a1, int a2, const Thing& a3, const Thing& a4) { if (self != &g_game) Unexpected(); Begin("AddLineToConversation", 0); LogLong(a0); Log(", "); LogText(Text(a1)); Log(", "); LogBool(a2); Log(", "); LogThing(&a3); Log(", "); LogThing(&a4); End(); }
static void __fastcall G370(void* self, int, const Str& a0, void* a1) { if (self != &g_game) Unexpected(); Begin("StartMovieSequence", 0); LogText(Text(a0)); Log(", "); LogPlace(a1); End(); Bind(a1, &g_movie); }
static void __fastcall G371(void* self, int, int a0) { if (self != &g_game) Unexpected(); Begin("FixMovieSequenceCamera", 0); LogBool(a0); End(); }
static void __fastcall G374(void* self, int) { if (self != &g_game) Unexpected(); Begin("FadeScreenIn", 0); End(); }
static void __fastcall G376(void* self, int, float a0) { if (self != &g_game) Unexpected(); Begin("Pause", 0); LogFloat(a0); End(); }
static void __fastcall G379(void* self, int, int a0) { if (self != &g_game) Unexpected(); Begin("PauseAllNonScriptedEntities", 0); LogBool(a0); End(); }
static void __fastcall G448(void* self, int, const Thing& a0, const Thing& a1) { if (self != &g_game) Unexpected(); Begin("SetThingHomeBuilding", 0); LogThing(&a0); Log(", "); LogThing(&a1); End(); }
static void __fastcall G475(void* self, int, const Thing& a0, const Thing& a1, int a2) { if (self != &g_game) Unexpected(); Begin("EntitySetFacingAngleTowardsThing", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogBool(a2); End(); }
static void* __fastcall G655(void* self, int, void* result) { if (self != &g_game) Unexpected(); Begin("GetActiveQuestName", 0); End(); Set((Str*)result, "GetActiveQuestName"); ++g_strings; return result; }
static void __fastcall G749(void* self, int, const Thing& a0, const Str& a1) { if (self != &g_game) Unexpected(); Begin("AddCreatureScriptedMode", 0); LogThing(&a0); Log(", "); LogText(Text(a1)); End(); }
static void* __fastcall T6(void* self, int) { Begin("GetPos", self); End(); static Vec place = { 4, 5, 6 }; return (void*)&place; }
static bool __fastcall T27(void* self, int, const Str& a0) { Begin("MsgIsTalkedToBy", self); LogText(Text(a0)); End(); return Answer("MsgIsTalkedToBy", 0) != 0; }
static void __fastcall H4(void* self, int, const Vec& a0, float a1, long a2, int a3, int a4) { Begin("MoveToPosition", self); LogVec(a0); Log(", "); LogFloat(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); End(); }
static void __fastcall H10(void* self, int) { Begin("ClearCommands", self); End(); }
static void* __fastcall H12(void* self, int, void* result) { Begin("GetScriptThing", self); End(); Make((Thing*)result, "GetScriptThing"); return result; }
static void __fastcall H13(void* self, int, const Thing& a0, const char* a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogText(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
static void __fastcall H14(void* self, int, const Thing& a0, long a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogLong(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
static void __fastcall H21(void* self, int) { Begin("ClearAllActions", self); End(); }
static bool __fastcall H26(void* self, int) { Begin("IsPerformingScriptTask", self); End(); return Answer("IsPerformingScriptTask", 0) != 0; }
extern "C" void* __fastcall E1(void* self, int, const Str& a0, long a1) { Begin("CSpawnedFuncBase ctor", self); LogText(Text(a0)); Log(", "); LogLong(a1); End(); return self; }
extern "C" void* __fastcall E2(void* self, int, const Str& a0) { Begin("operator[]", self); LogText(Text(a0)); End(); return MapAt(self, Text(a0)); }
extern "C" void __fastcall E3(void* self, int, void* a0, const Str& a1) { Begin("AddSpawnedFunction", self); LogPlace(a0); Log(", "); LogText(Text(a1)); End(); Spawn((char*)a0, false); }
extern "C" void __fastcall E4(void* self, int) { Begin("ClearAllActions", self); End(); }
extern "C" void __fastcall E5(void* self, int) { Begin("ClearCommands", self); End(); }
extern "C" float __fastcall E6(const Thing& a0, const Thing& a1) { Begin("GetDistanceBetweenThings", 0); LogThing(&a0); Log(", "); LogThing(&a1); End(); return (float)Answer("GetDistanceBetweenThings", 0); }
extern "C" bool __fastcall E7(const Thing& a0, const Thing& a1, float a2) { Begin("IsDistanceBetweenThingsUnder", 0); LogThing(&a0); Log(", "); LogThing(&a1); Log(", "); LogFloat(a2); End(); return Answer("IsDistanceBetweenThingsUnder", 0) != 0; }
extern "C" bool __fastcall E8(void* self, int) { Begin("IsPerformingScriptTask", self); End(); return Answer("IsPerformingScriptTask", 0) != 0; }
extern "C" void __fastcall E9(void* self, int, const Vec& a0, float a1, long a2, int a3, int a4) { Begin("MoveToPosition", self); LogVec(a0); Log(", "); LogFloat(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); End(); }
extern "C" void __fastcall E10(const Str& a0, void* a1, void* a2, void* a3, int a4, int a5) { Begin("RunCutsceneMacro", 0); LogText(Text(a0)); Log(", "); LogPlace(a1); Log(", "); LogPlace(a2); Log(", "); LogPlace(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
extern "C" void __fastcall E11(void* self, int, const Thing& a0, const char* a1, long a2, int a3, int a4, int a5) { Begin("Speak", self); LogThing(&a0); Log(", "); LogText(a1); Log(", "); LogLong(a2); Log(", "); LogBool(a3); Log(", "); LogBool(a4); Log(", "); LogBool(a5); End(); }
extern "C" void __fastcall E12(void* self, int, Thing a0) { Begin("WatchForQuestFailureState", self); LogThing(&a0); Drop(&a0); End(); }
extern "C" void __fastcall E13(void* self, int, void* a0) { Begin("_M_erase", self); LogPlace(a0); End(); MapEnd(); }
extern "C" void __fastcall Row(void*, int);
// one run: the thread ends at the question number stopAt
static void Run(const Rule* rules, int count, int stopAt)
{
    int i;
    for (i = 0; i < 918; ++i) g_gameTable[i] = (void*)&Unexpected; for (i = 0; i < 79; ++i) g_thingTable[i] = (void*)&Unexpected; for (i = 0; i < 30; ++i) g_handleTable[i] = (void*)&Unexpected;
    g_thingTable[0] = (void*)&ThingDelete;
    g_gameTable[7] = (void*)&G7;
    g_gameTable[8] = (void*)&G8;
    g_gameTable[10] = (void*)&G10;
    g_gameTable[70] = (void*)&G70;
    g_gameTable[72] = (void*)&G72;
    g_gameTable[108] = (void*)&G108;
    g_gameTable[156] = (void*)&G156;
    g_gameTable[264] = (void*)&G264;
    g_gameTable[281] = (void*)&G281;
    g_gameTable[288] = (void*)&G288;
    g_gameTable[309] = (void*)&G309;
    g_gameTable[350] = (void*)&G350;
    g_gameTable[361] = (void*)&G361;
    g_gameTable[364] = (void*)&G364;
    g_gameTable[365] = (void*)&G365;
    g_gameTable[366] = (void*)&G366;
    g_gameTable[370] = (void*)&G370;
    g_gameTable[371] = (void*)&G371;
    g_gameTable[374] = (void*)&G374;
    g_gameTable[376] = (void*)&G376;
    g_gameTable[379] = (void*)&G379;
    g_gameTable[448] = (void*)&G448;
    g_gameTable[475] = (void*)&G475;
    g_gameTable[655] = (void*)&G655;
    g_gameTable[749] = (void*)&G749;
    g_thingTable[6] = (void*)&T6;
    g_thingTable[27] = (void*)&T27;
    g_handleTable[4] = (void*)&H4;
    g_handleTable[10] = (void*)&H10;
    g_handleTable[12] = (void*)&H12;
    g_handleTable[13] = (void*)&H13;
    g_handleTable[14] = (void*)&H14;
    g_handleTable[21] = (void*)&H21;
    g_handleTable[26] = (void*)&H26;
    memset(g_pool, 0, sizeof g_pool); memset(g_handlePool, 0, sizeof g_handlePool); memset(g_heap, 0, sizeof g_heap); g_heapEnd = g_heapLive = g_castSize = 0; g_log[0] = 0; g_logEnd = g_impls = g_strings = g_frames = g_checks = g_placed = g_askedCount = 0; g_rules = rules; g_ruleCount = count; g_stopAt = stopAt;
    g_things.Count = g_handle.Count = g_movie.Count = 1; g_things.Delete = g_handle.Delete = g_movie.Delete = &Die; memset(g_self.Raw, 0, sizeof g_self.Raw); memset(g_parent, 0, sizeof g_parent); memset(g_master, 0, sizeof g_master); for (i = 0; i < (int)sizeof g_defData / 4; ++i) ((float*)g_defData)[i] = (float)(i * 4);   // a number of the definition is its own offset
    *(void**)(g_self.Raw + 4) = &g_game; Make((Thing*)(g_self.Raw + 8), "Me"); *(void**)(g_self.Raw + 0x14) = g_parent; *(void**)(g_self.Raw + 0x18) = g_master; *(void**)(g_parent + 0x40) = &g_game; *(void**)(g_parent + 0x44) = g_master;
    memcpy(g_before, g_parent, sizeof g_parent); memcpy(g_before + sizeof g_parent, g_self.Raw, sizeof g_self.Raw); memcpy(g_before + sizeof g_parent + sizeof g_self.Raw, g_master, sizeof g_master); Later();
    Row(g_self.Raw, 0);
    for (i = 0; i < (int)sizeof g_before; ++i) {                                                    // what the script changed in the parent, in itself and in the master data
        int in = i < (int)sizeof g_parent ? 0 : i < (int)(sizeof g_parent + sizeof g_self.Raw) ? 1 : 2; int at = i - (in ? sizeof g_parent : 0) - (in == 2 ? sizeof g_self.Raw : 0); unsigned char now = (in == 0 ? g_parent : in == 1 ? g_self.Raw : g_master)[at];
        if (!(i & 3)) {
            void* p = *(void**)((in == 0 ? g_parent : in == 1 ? g_self.Raw : g_master) + at); char b[40];
            if (p != *(void**)(g_before + i) && (p == &g_things || p == &g_handle || p == &g_movie)) { sprintf(b, "%c+%x=%s ", "PSM"[in], at, p == &g_things ? "thing" : p == &g_handle ? "handle" : "movie"); Log(b); }
            if (p >= (void*)g_pool && p <= (void*)(g_pool + 16)) { if (p != *(void**)(g_before + i)) { sprintf(b, "%c+%x=place %d ", "PSM"[in], at, (int)((Thing*)p - g_pool)); Log(b); } i += 3; continue; }
            if (p == &g_things || p == &g_handle || p == &g_movie || p == &g_bound || p == g_thingTable || p == g_handleTable || (p >= (void*)g_impl && p < (void*)(g_impl + 40))) { i += 3; continue; }
        }
        if (now != g_before[i]) { char b[40]; sprintf(b, "%c+%x=%d ", "PSM"[in], at, now); Log(b); }
    }
    if (g_pool[0].Table) { Log("vector: "); for (i = 0; i < 16 && g_pool[i].Table; ++i) { LogThing(&g_pool[i]); Log(" "); } }
    for (i = 0; i < 4; ++i) if (g_handlePool[i].Info) { Log("handle in place "); LogLong(i); Log(" "); }
    // nothing is left behind: the only references are the test's own and those that stand in the script and its parent, and every text has ended
    if (g_things.Count != 1 + Held(&g_things) || g_handle.Count != 1 + Held(&g_handle) || g_movie.Count != 1 + Held(&g_movie) || g_strings || g_heapLive || (g_stopAt && g_checks > g_stopAt)) { char b[120]; sprintf(b, "LEFT things %ld handles %ld movies %ld texts %d blocks %d questions %d ", g_things.Count, g_handle.Count, g_movie.Count, g_strings, g_heapLive, g_checks); Log(b); }
}
struct Tail { int From, To; const char* Log; };                                                 // what follows when the thread ends at the questions From to To
// the whole log; then for every earlier end of the thread: the same log up to that question and only its tail behind it
static int Go(const char* what, const Rule* rules, int count, int stopAt, const char* want, const Tail* tails)
{
    static char full[sizeof g_log]; int k, i, t = 0;
    Run(rules, count, stopAt);
    if (strcmp(g_log, want)) { for (i = 0; g_log[i] && g_log[i] == want[i]; ++i) { } printf("00ea59e0_TEST FAIL %s at %d\n  ran      %.300s\n  expected %.300s\n", what, i, g_log + (i > 60 ? i - 60 : 0), want + (i > 60 ? i - 60 : 0)); return 1; }
    strcpy(full, g_log);
    for (k = 1; k < stopAt; ++k) {
        int seen = 0; for (i = 0; full[i] && seen < k; ++i) if (full[i] == '?') ++seen;
        if (seen < k) break;
        while (tails[t].To < k) ++t;
        Run(rules, count, k); if (full[i] == ' ') ++i;
        if (strncmp(g_log, full, i) || g_checks != k || strcmp(g_log + i, tails[t].Log)) { printf("00ea59e0_TEST FAIL %s, thread ends at question %d: %.300s, expected %.300s\n", what, k, g_log + i, tails[t].Log); return 1; }
    }
    return 0;
}
int main()
{
    static const Rule Rules1[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "P+4c", 4, 0, 1 } };
    static const Tail Tails1[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 15, "S+1c=4 S+20=1 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 1", Rules1, 2, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) ? GetHero() StartScriptingEntity(Hero, &5, 4) "
        "StartScriptingEntity(LostTraderTrader, &6, 4) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? &3.operator[]('TRADER') "
        "&3.operator[]('LOST') &3.operator[]('HERO') StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) "
        "RunCutsceneMacro('CS_LOST_TRADER_WON', &3, 0, 0, false, true) FixMovieSequenceCamera(false) PauseAllNonScriptedEntities(false) &3._M_erase(0) "
        "GetActiveQuestName() SetQuestAsCompleted('GetActiveQuestName', true, true, false) GetActiveQuestName() DeactivateQuestLater('GetActiveQuestName', 0) "
        "GiveHeroMorality(1792) FadeScreenIn() GetThingWithScriptName('LostTraderTrader') RemoveThing(LostTraderTrader, false, true) RemoveThing(Me, false, "
        "true) S+1c=4 S+20=1 S+28=1 ", Tails1)) return 1;
    static const Rule Rules2[] = { { "GetDistanceBetweenThings", 1, 1, -1 }, { "AddNewConversation", 1, 1, 9 } };
    static const Tail Tails2[] = { { 1, 3, "" }, { 4, 23, "S+1c=3 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 2", Rules2, 2, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() "
        "GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? &0.ClearCommands() &0.ClearAllActions() ? GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(9, Hero) GetHero() "
        "AddLineToConversation(9, 'TEXT_QST_042_TRADERBROTHER_FOLLOW_ME', false, Me, Hero) Pause(1) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? "
        "GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? &0.ClearCommands() TomHomePos.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) "
        "IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, "
        "TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? "
        "GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) "
        "GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) ? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? S+1c=3 S+28=1 ", Tails2)) return 1;
    static const Rule Rules3[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "S+1cl", 0, 0, 4 }, { "MsgIsTalkedToBy", 1, 99, 1 } };
    static const Tail Tails3[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+28=1 " }, { 10, 12, "S+20=1 S+28=1 " }, { 13, 13, "PauseAllNonScriptedEntities(false) S+20=1 S+28=1 " }, { 14, 14, "S+20=1 S+28=1 " }, { 15, 17, "S+20=1 S+24=1 S+28=1 " }, { 18, 18, "PauseAllNonScriptedEntities(false) S+20=1 S+24=1 S+28=1 " }, { 19, 19, "S+20=1 S+24=1 S+28=1 " }, { 20, 22, "S+20=1 S+24=2 S+28=1 " }, { 23, 23, "PauseAllNonScriptedEntities(false) S+20=1 S+24=2 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 3", Rules3, 3, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &7) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? S+20=1 S+24=2 S+28=1 ", Tails3)) return 1;
    static const Rule Rules4[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+24l", 0, 0, 3 } };
    static const Tail Tails4[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 15, "S+1c=4 S+20=1 S+28=1 " }, { 16, 16, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+28=1 " }, { 17, 17, "S+1c=4 S+20=1 S+28=1 " }, { 18, 20, "S+1c=4 S+20=1 S+24=4 S+28=1 " }, { 21, 21, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+24=4 S+28=1 " }, { 22, 22, "S+1c=4 S+20=1 S+24=4 S+28=1 " }, { 23, 23, "S+1c=4 S+20=1 S+24=5 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 4", Rules4, 3, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_REPEAT_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? S+1c=4 "
        "S+20=1 S+24=5 S+28=1 ", Tails4)) return 1;
    static const Rule Rules5[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "S+20", 0, 0, 1 } };
    static const Tail Tails5[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 23, "S+1c=4 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 5", Rules5, 2, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? S+1c=4 S+28=1 ", Tails5)) return 1;
    static const Rule Rules6[] = { { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "P+4c", 4, 0, 1 } };
    static const Tail Tails6[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 12, "S+1c=4 S+28=1 " }, { 13, 23, "S+1c=4 S+20=1 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 6", Rules6, 2, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) ? ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, "
        "'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? "
        "MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? S+1c=4 S+20=1 S+28=1 ", Tails6)) return 1;
    static const Rule Rules7[] = { { "GetDistanceBetweenThings", 1, 1, -1 }, { "StartScriptingEntity", 1, 99, 0 } };
    static const Tail Tails7[] = { { 1, 23, "" }, { 999, 999, "" } };
    if (Go("scenario 7", Rules7, 2, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, "
        "4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F "
        "? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? "
        "StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? ", Tails7)) return 1;
    static const Rule Rules8[] = { { "GetDistanceBetweenThings", 1, 1, -1 }, { "AddNewConversation", 1, 1, 20 }, { "IsDistanceBetweenThingsUnder", 2, 2, 1 } };
    static const Tail Tails8[] = { { 1, 3, "" }, { 4, 23, "S+1c=3 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 8", Rules8, 3, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() "
        "GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) "
        "? ? &0.ClearCommands() TomHomePos.GetPos() &0.MoveToPosition(4/5/6, 1, 0, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? "
        "GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? &0.ClearCommands() TomHomePos.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) "
        "IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, "
        "TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? "
        "GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) "
        "GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) ? S+1c=3 S+28=1 ", Tails8)) return 1;
    static const Rule Rules9[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "StartScriptingEntity", 3, 3, 0 } };
    static const Tail Tails9[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 16, "S+1c=4 S+20=1 S+28=1 " }, { 17, 17, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+28=1 " }, { 18, 18, "S+1c=4 S+20=1 S+28=1 " }, { 19, 21, "S+1c=4 S+20=1 S+24=1 S+28=1 " }, { 22, 22, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+24=1 S+28=1 " }, { 23, 23, "S+1c=4 S+20=1 S+24=1 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 9", Rules9, 3, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) "
        "&0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) "
        "&0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? "
        "S+1c=4 S+20=1 S+24=2 S+28=1 ", Tails9)) return 1;
    static const Rule Rules10[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "IsPerformingScriptTask", 1, 99, 1 } };
    static const Tail Tails10[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 15, "S+1c=4 S+20=1 S+28=1 " }, { 16, 23, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 10", Rules10, 3, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 "
        "S+28=1 ", Tails10)) return 1;
    static const Rule Rules11[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "IsPerformingScriptTask", 2, 2, 1 } };
    static const Tail Tails11[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 15, "S+1c=4 S+20=1 S+28=1 " }, { 16, 16, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+28=1 " }, { 17, 17, "S+1c=4 S+20=1 S+28=1 " }, { 18, 20, "S+1c=4 S+20=1 S+24=1 S+28=1 " }, { 21, 22, "PauseAllNonScriptedEntities(false) S+1c=4 S+20=1 S+24=1 S+28=1 " }, { 23, 23, "S+1c=4 S+20=1 S+24=1 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 11", Rules11, 3, 24,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? S+1c=4 S+20=1 S+24=2 S+28=1 ", Tails11)) return 1;
    static const Rule Rules12[] = { { "IsDistanceBetweenThingsUnder", 1, 2, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+20", 4, 0, 1 }, { "S+20", 1, 0, 1 }, { "P+4c", 7, 0, 2 }, { "StartScriptingEntity", 1, 1, 0 }, { "GetHealth", 5, 5, 1 }, { "P+50l", 5, 0, 1 }, { "rand", 2, 2, 2 }, { "IsPerformingScriptTask", 3, 3, 1 }, { "rand", 1, 1, 7 }, { "AddNewConversation", 6, 6, 8 }, { "MsgIsTalkedToBy", 1, 100, 1 } };
    static const Tail Tails12[] = { { 1, 4, "" }, { 5, 6, "S+1c=3 S+28=1 " }, { 7, 11, "S+1c=4 S+28=1 " }, { 12, 12, "PauseAllNonScriptedEntities(false) S+1c=4 S+28=1 " }, { 13, 13, "S+1c=4 S+28=1 " }, { 14, 16, "S+1c=4 S+24=1 S+28=1 " }, { 17, 17, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=1 S+28=1 " }, { 18, 18, "S+1c=4 S+24=1 S+28=1 " }, { 19, 21, "S+1c=4 S+24=2 S+28=1 " }, { 22, 23, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=2 S+28=1 " }, { 24, 24, "S+1c=4 S+24=2 S+28=1 " }, { 25, 27, "S+1c=4 S+24=3 S+28=1 " }, { 28, 28, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=3 S+28=1 " }, { 29, 29, "S+1c=4 S+24=3 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 12", Rules12, 13, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase "
        "ctor('ParentClass.WatchForQuestFailureState', 0) parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) "
        "&3.operator[]('TRADER') &3.operator[]('HERO') StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) "
        "RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, true) FixMovieSequenceCamera(false) GetActiveQuestName() "
        "KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, 'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? "
        "GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) "
        "IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, "
        "true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &7) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, "
        "true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_TALK_REPEAT_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? ? S+1c=4 S+24=4 S+28=1 ", Tails12)) return 1;
    static const Rule Rules13[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+1cl", 4, 0, 0 }, { "StartScriptingEntity", 8, 8, 0 }, { "StartScriptingEntity", 1, 1, 1 }, { "IsActiveThreadTerminating", 2, 2, 0 }, { "rand", 8, 8, 3 }, { "IsPerformingScriptTask", 4, 103, 1 }, { "S+20", 4, 0, 1 } };
    static const Tail Tails13[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 11, "S+1c=4 S+20=1 S+28=1 " }, { 12, 15, "S+28=1 " }, { 16, 16, "PauseAllNonScriptedEntities(false) S+28=1 " }, { 17, 17, "S+28=1 " }, { 18, 20, "S+24=1 S+28=1 " }, { 21, 21, "PauseAllNonScriptedEntities(false) S+24=1 S+28=1 " }, { 22, 22, "S+24=1 S+28=1 " }, { 23, 25, "S+24=2 S+28=1 " }, { 26, 26, "PauseAllNonScriptedEntities(false) S+24=2 S+28=1 " }, { 27, 28, "S+24=2 S+28=1 " }, { 29, 31, "S+24=3 S+28=1 " }, { 32, 39, "PauseAllNonScriptedEntities(false) S+24=3 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 13", Rules13, 9, 40,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &7) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_REPEAT_10', 0, false, true, false) &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "PauseAllNonScriptedEntities(false) S+24=3 S+28=1 ", Tails13)) return 1;
    static const Rule Rules14[] = { { "IsDistanceBetweenThingsUnder", 1, 2, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+20", 4, 0, 1 }, { "S+20", 1, 0, 1 }, { "P+4c", 7, 0, 2 }, { "StartScriptingEntity", 1, 100, 1 }, { "GetHealth", 5, 5, 1 }, { "P+50l", 5, 0, 1 }, { "rand", 2, 2, 2 }, { "IsPerformingScriptTask", 3, 3, 1 }, { "rand", 1, 1, 7 }, { "S+24l", 4, 0, 4 }, { "GetHealth", 3, 102, 1 }, { "S+1cl", 5, 0, 3 }, { "IsPerformingScriptTask", 2, 2, 0 } };
    static const Tail Tails14[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 10, "S+1c=4 S+28=1 " }, { 11, 13, "S+28=1 " }, { 14, 14, "PauseAllNonScriptedEntities(false) S+28=1 " }, { 15, 15, "S+28=1 " }, { 16, 18, "S+24=5 S+28=1 " }, { 19, 19, "PauseAllNonScriptedEntities(false) S+24=5 S+28=1 " }, { 20, 20, "S+24=5 S+28=1 " }, { 21, 23, "S+24=6 S+28=1 " }, { 24, 25, "PauseAllNonScriptedEntities(false) S+24=6 S+28=1 " }, { 26, 26, "S+24=6 S+28=1 " }, { 27, 27, "S+24=7 S+28=1 " }, { 28, 29, "S+24=0 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 14", Rules14, 15, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ClearThingHasInformation(Me) "
        "GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) "
        "? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) "
        "? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? S+24=0 S+28=1 ", Tails14)) return 1;
    static const Rule Rules15[] = { { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "S+1cl", 0, 0, 4 }, { "P+4c", 4, 0, 2 }, { "MsgIsTalkedToBy", 8, 107, 1 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "rand", 2, 2, 0 }, { "S+24l", 4, 0, 1 }, { "IsActiveThreadTerminating", 1, 2, 0 }, { "P+50l", 0, 0, 1 }, { "S+28", 2, 0, 0 }, { "GetDistanceBetweenThings", 2, 101, 7 }, { "S+28", 7, 0, 2 }, { "IsActiveThreadTerminating", 2, 2, 1 }, { "StartScriptingEntity", 2, 3, 0 } };
    static const Tail Tails15[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 6, "S+28=1 " }, { 7, 12, "" }, { 13, 13, "S+20=1 " }, { 14, 24, "S+20=1 S+24=0 " }, { 25, 27, "PauseAllNonScriptedEntities(false) S+20=1 S+24=0 " }, { 28, 29, "S+20=1 " }, { 999, 999, "" } };
    if (Go("scenario 15", Rules15, 14, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) ? ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, "
        "'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? "
        "MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, "
        "true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? "
        "PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 1) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? S+20=1 ", Tails15)) return 1;
    static const Rule Rules16[] = { { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "S+1cl", 0, 0, 4 }, { "P+4c", 4, 0, 2 }, { "MsgIsTalkedToBy", 8, 107, 1 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "rand", 2, 2, 0 }, { "MsgIsTalkedToBy", 3, 4, 1 }, { "P+4c", 0, 0, 0 }, { "P+50l", 7, 0, 4 }, { "GetDistanceBetweenThings", 6, 6, 0 }, { "S+28", 1, 0, 1 } };
    static const Tail Tails16[] = { { 1, 6, "" }, { 7, 11, "S+20=1 " }, { 12, 13, "PauseAllNonScriptedEntities(false) S+20=1 " }, { 14, 14, "S+20=1 " }, { 15, 15, "S+20=1 S+24=1 " }, { 16, 18, "S+20=1 " }, { 19, 20, "PauseAllNonScriptedEntities(false) S+20=1 " }, { 21, 26, "S+20=1 S+24=1 " }, { 27, 28, "PauseAllNonScriptedEntities(false) S+20=1 S+24=1 " }, { 29, 29, "S+20=1 S+24=2 " }, { 999, 999, "" } };
    if (Go("scenario 16", Rules16, 11, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 4) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 4) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "4) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &3) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_FOUND_NOT_RETURNED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 4) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? S+20=1 S+24=2 ", Tails16)) return 1;
    static const Rule Rules17[] = { { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "S+1cl", 0, 0, 4 }, { "P+4c", 4, 0, 2 }, { "MsgIsTalkedToBy", 8, 107, 1 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "rand", 2, 2, 0 }, { "S+28", 1, 0, 3 } };
    static const Tail Tails17[] = { { 1, 6, "" }, { 7, 17, "S+20=1 " }, { 18, 20, "PauseAllNonScriptedEntities(false) S+20=1 " }, { 21, 23, "S+20=1 S+24=1 " }, { 24, 25, "PauseAllNonScriptedEntities(false) S+20=1 S+24=1 " }, { 26, 28, "S+20=1 S+24=2 " }, { 29, 29, "PauseAllNonScriptedEntities(false) S+20=1 S+24=2 " }, { 999, 999, "" } };
    if (Go("scenario 17", Rules17, 7, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, "
        "&0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &3) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_FOUND_NOT_RETURNED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &4) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) "
        "S+20=1 S+24=2 ", Tails17)) return 1;
    static const Rule Rules18[] = { { "IsDistanceBetweenThingsUnder", 1, 2, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+20", 4, 0, 1 }, { "S+20", 1, 0, 1 }, { "P+4c", 7, 0, 2 }, { "IsPerformingScriptTask", 6, 6, 1 } };
    static const Tail Tails18[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 15, "S+1c=4 S+28=1 " }, { 16, 16, "PauseAllNonScriptedEntities(false) S+1c=4 S+28=1 " }, { 17, 17, "S+1c=4 S+28=1 " }, { 18, 20, "S+1c=4 S+24=1 S+28=1 " }, { 21, 21, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=1 S+28=1 " }, { 22, 22, "S+1c=4 S+24=1 S+28=1 " }, { 23, 25, "S+1c=4 S+24=2 S+28=1 " }, { 26, 26, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=2 S+28=1 " }, { 27, 27, "S+1c=4 S+24=2 S+28=1 " }, { 28, 28, "S+1c=4 S+24=3 S+28=1 " }, { 29, 31, "S+1c=4 S+28=1 " }, { 32, 33, "PauseAllNonScriptedEntities(false) S+1c=4 S+28=1 " }, { 34, 36, "S+1c=4 S+24=1 S+28=1 " }, { 37, 38, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=1 S+28=1 " }, { 39, 41, "S+1c=4 S+24=2 S+28=1 " }, { 42, 44, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=2 S+28=1 " }, { 45, 47, "S+1c=4 S+24=3 S+28=1 " }, { 48, 49, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=3 S+28=1 " }, { 50, 52, "S+1c=4 S+24=4 S+28=1 " }, { 53, 54, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=4 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 18", Rules18, 6, 55,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &7) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &3) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_FOUND_NOT_RETURNED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &8) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, "
        "false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? "
        "PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &8) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &8) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? S+1c=4 S+24=5 S+28=1 ", Tails18)) return 1;
    static const Rule Rules19[] = { { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "S+1cl", 0, 0, 4 }, { "P+4c", 4, 0, 2 }, { "MsgIsTalkedToBy", 8, 107, 1 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "rand", 2, 2, 0 }, { "MsgIsTalkedToBy", 3, 4, 1 }, { "P+4c", 0, 0, 0 }, { "S+24l", 7, 0, 1 }, { "AddNewConversation", 5, 6, 3 }, { "S+20", 3, 0, 2 }, { "AddNewConversation", 1, 1, 3 }, { "StartScriptingEntity", 8, 9, 0 }, { "P+50l", 5, 0, 3 }, { "StartScriptingEntity", 1, 1, 0 }, { "StartScriptingEntity", 2, 4, 0 } };
    static const Tail Tails19[] = { { 1, 7, "" }, { 8, 9, "S+1c=3 S+28=1 " }, { 10, 19, "S+28=1 " }, { 20, 24, "PauseAllNonScriptedEntities(false) S+28=1 " }, { 25, 27, "S+24=2 S+28=1 " }, { 28, 29, "PauseAllNonScriptedEntities(false) S+24=2 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 19", Rules19, 16, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, "
        "4) F ? StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(3, Hero) ? GetHero() AddLineToConversation(3, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 3) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 3) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "3) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &3) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_FOUND_NOT_RETURNED_10', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) ? "
        "PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 3) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 3) F ? S+24=3 "
        "S+28=1 ", Tails19)) return 1;
    static const Rule Rules20[] = { { "StartScriptingEntity", 6, 105, 0 }, { "AddNewConversation", 1, 2, 20 }, { "P+4c", 9, 0, 1 }, { "S+20", 2, 0, 1 }, { "IsDistanceBetweenThingsUnder", 6, 7, 1 }, { "S+24l", 2, 0, 4 }, { "S+24l", 4, 0, 3 }, { "P+50l", 0, 0, 4 }, { "MsgIsTalkedToBy", 1, 100, 1 }, { "rand", 3, 5, 3 }, { "StartScriptingEntity", 1, 2, 0 }, { "S+24l", 3, 0, 0 } };
    static const Tail Tails20[] = { { 1, 5, "" }, { 6, 13, "S+1c=3 S+28=1 " }, { 14, 22, "S+1c=4 S+28=1 " }, { 23, 25, "S+1c=4 S+24=0 S+28=1 " }, { 26, 39, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=0 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 20", Rules20, 12, 40,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? "
        "&1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() "
        "StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) "
        "FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, true) FixMovieSequenceCamera(false) GetActiveQuestName() "
        "KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, 'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? "
        "GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() &0.MoveToPosition(4/5/6, 1, 1, false, true) "
        "IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, "
        "TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? "
        "&0.ClearCommands() GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(20, Hero) ? GetHero() AddLineToConversation(20, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 4) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, "
        "3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F "
        "? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? PauseAllNonScriptedEntities(false) S+1c=4 S+24=0 S+28=1 ", Tails20)) return 1;
    static const Rule Rules21[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "GetHealth", 1, 1, -1 }, { "rand", 5, 104, 12345 }, { "S+24l", 9, 0, 0 }, { "GetDistanceBetweenThings", 6, 6, 3 }, { "S+20", 0, 0, 4 }, { "S+28", 9, 0, 1 } };
    static const Tail Tails21[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 16, "S+1c=4 S+28=1 " }, { 17, 19, "S+1c=4 S+24=1 S+28=1 " }, { 20, 20, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=1 S+28=1 " }, { 21, 21, "S+1c=4 S+24=1 S+28=1 " }, { 22, 24, "S+1c=4 S+24=2 S+28=1 " }, { 25, 25, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=2 S+28=1 " }, { 26, 26, "S+1c=4 S+24=2 S+28=1 " }, { 27, 29, "S+1c=4 S+24=3 S+28=1 " }, { 30, 30, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=3 S+28=1 " }, { 31, 31, "S+1c=4 S+24=3 S+28=1 " }, { 32, 34, "S+1c=4 " }, { 35, 35, "PauseAllNonScriptedEntities(false) S+1c=4 " }, { 36, 36, "S+1c=4 " }, { 37, 39, "S+1c=4 S+24=1 " }, { 999, 999, "" } };
    if (Go("scenario 21", Rules21, 8, 40,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &7) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_REPEAT_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) S+1c=4 S+24=1 ", Tails21)) return 1;
    static const Rule Rules22[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+1cl", 4, 0, 0 }, { "StartScriptingEntity", 8, 8, 0 }, { "StartScriptingEntity", 1, 1, 1 }, { "IsActiveThreadTerminating", 2, 2, 0 }, { "rand", 8, 8, 3 }, { "IsPerformingScriptTask", 4, 103, 1 }, { "S+20", 4, 0, 1 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "IsDistanceBetweenThingsUnder", 2, 3, 1 } };
    static const Tail Tails22[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 11, "S+1c=4 S+20=1 S+28=1 " }, { 12, 15, "S+28=1 " }, { 16, 17, "PauseAllNonScriptedEntities(false) S+28=1 " }, { 18, 18, "S+28=1 " }, { 19, 21, "S+24=1 S+28=1 " }, { 22, 22, "PauseAllNonScriptedEntities(false) S+24=1 S+28=1 " }, { 23, 23, "S+24=1 S+28=1 " }, { 24, 26, "S+24=2 S+28=1 " }, { 27, 39, "PauseAllNonScriptedEntities(false) S+24=2 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 22", Rules22, 11, 40,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &7) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, true, false) &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() F ? PauseAllNonScriptedEntities(false) S+24=2 S+28=1 ", Tails22)) return 1;
    static const Rule Rules23[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+20", 4, 0, 1 }, { "S+28", 3, 0, 2 }, { "IsDistanceBetweenThingsUnder", 6, 8, 1 }, { "MsgIsTalkedToBy", 2, 4, 1 }, { "IsDistanceBetweenThingsUnder", 2, 2, 1 }, { "StartScriptingEntity", 3, 3, 0 } };
    static const Tail Tails23[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 9, "S+1c=4 S+28=1 " }, { 10, 10, "S+1c=4 S+20=1 S+28=1 " }, { 11, 12, "S+1c=4 S+20=1 " }, { 13, 14, "S+1c=4 " }, { 15, 15, "PauseAllNonScriptedEntities(false) S+1c=4 " }, { 16, 16, "S+1c=4 " }, { 17, 19, "S+1c=4 S+24=1 " }, { 20, 20, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=1 " }, { 21, 21, "S+1c=4 S+24=1 " }, { 22, 24, "S+1c=4 S+24=2 " }, { 25, 25, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=2 " }, { 26, 26, "S+1c=4 S+24=2 " }, { 27, 29, "S+1c=4 S+24=3 " }, { 999, 999, "" } };
    if (Go("scenario 23", Rules23, 8, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? ? AddNewConversation(Me, false, false) "
        "GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_DEEPER', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) F ? StartScriptingEntity(Me, &0, 4) ? "
        "StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) "
        "? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_TALK_SECOND', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) "
        "? StartMovieSequence('', &7) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_TALK_THIRD', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) "
        "? StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_TALK_REPEAT_10', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) S+1c=4 S+24=3 ", Tails23)) return 1;
    static const Rule Rules24[] = { { "IsDistanceBetweenThingsUnder", 1, 99, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "rand", 1, 99, 3 }, { "IsDistanceBetweenThingsUnder", 6, 8, 1 }, { "IsActiveThreadTerminating", 3, 5, 0 }, { "S+24l", 2, 0, 4 }, { "S+28", 3, 0, 4 }, { "S+20", 1, 0, 1 }, { "StartScriptingEntity", 5, 5, 0 }, { "GetHealth", 1, 3, 1000 }, { "IsActiveThreadTerminating", 8, 10, 0 } };
    static const Tail Tails24[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 8, "S+1c=4 S+28=1 " }, { 9, 13, "S+1c=4 " }, { 14, 14, "PauseAllNonScriptedEntities(false) S+1c=4 " }, { 15, 15, "S+1c=4 " }, { 16, 19, "S+1c=4 S+24=5 " }, { 20, 20, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=5 " }, { 21, 21, "S+1c=4 S+24=5 " }, { 22, 24, "S+1c=4 S+24=6 " }, { 25, 25, "PauseAllNonScriptedEntities(false) S+1c=4 S+24=6 " }, { 26, 26, "S+1c=4 S+24=6 " }, { 27, 29, "S+1c=4 S+24=7 " }, { 999, 999, "" } };
    if (Go("scenario 24", Rules24, 11, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ClearThingHasInformation(Me) "
        "GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? "
        "StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) "
        "F ? StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() "
        "&0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_TALK_REPEAT', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) "
        "S+1c=4 S+24=7 ", Tails24)) return 1;
    static const Rule Rules25[] = { { "IsDistanceBetweenThingsUnder", 1, 1, 1 }, { "S+1cl", 0, 0, 4 }, { "P+4c", 4, 0, 2 }, { "MsgIsTalkedToBy", 8, 107, 1 }, { "IsPerformingScriptTask", 1, 1, 1 }, { "rand", 2, 2, 0 }, { "S+20", 5, 0, 4 }, { "S+20", 3, 0, 4 }, { "S+24l", 4, 0, 3 } };
    static const Tail Tails25[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 13, "S+28=1 " }, { 14, 23, "S+24=0 S+28=1 " }, { 24, 26, "PauseAllNonScriptedEntities(false) S+24=0 S+28=1 " }, { 27, 29, "S+24=1 S+28=1 " }, { 30, 31, "PauseAllNonScriptedEntities(false) S+24=1 S+28=1 " }, { 32, 34, "S+24=2 S+28=1 " }, { 35, 36, "PauseAllNonScriptedEntities(false) S+24=2 S+28=1 " }, { 37, 39, "S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 25", Rules25, 9, 40,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) ? rand() ? AddNewConversation(Me, false, false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, "
        "'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? "
        "MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, "
        "0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() F ? "
        "&0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, "
        "&0, 4) ? StartMovieSequence('', &3) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_042_TRADERBROTHER_FOUND_NOT_RETURNED_10', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &6) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, "
        "false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, "
        "&0, 4) ? StartMovieSequence('', &6) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) GetHero() &0.Speak(Hero, "
        "'TEXT_QST_42_TRADERBROTHER_FOUND_NOT_RETURNED', 0, false, true, false) &0.IsPerformingScriptTask() ? PauseAllNonScriptedEntities(false) S+28=1 ", Tails25)) return 1;
    static const Rule Rules26[] = { { "StartScriptingEntity", 6, 105, 0 }, { "AddNewConversation", 1, 2, 20 }, { "P+4c", 9, 0, 1 }, { "S+20", 2, 0, 1 }, { "IsDistanceBetweenThingsUnder", 6, 7, 1 }, { "S+24l", 2, 0, 4 }, { "S+24l", 4, 0, 3 }, { "P+50l", 0, 0, 4 }, { "MsgIsTalkedToBy", 1, 100, 1 }, { "rand", 3, 5, 3 }, { "S+1cl", 4, 0, 0 }, { "GetHealth", 2, 2, -1 }, { "S+24l", 3, 0, 0 } };
    static const Tail Tails26[] = { { 1, 3, "" }, { 4, 11, "S+1c=3 S+28=1 " }, { 12, 12, "S+1c=4 S+28=1 " }, { 13, 22, "S+28=1 " }, { 23, 25, "S+24=0 S+28=1 " }, { 26, 27, "PauseAllNonScriptedEntities(false) S+24=0 S+28=1 " }, { 28, 30, "S+24=1 S+28=1 " }, { 31, 54, "PauseAllNonScriptedEntities(false) S+24=1 S+28=1 " }, { 999, 999, "" } };
    if (Go("scenario 26", Rules26, 13, 55,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() "
        "GetDistanceBetweenThings(Hero, TomHomePos) GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) "
        "? IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) F ? GetDistanceBetweenThings(Me, TomHomePos) GetHero() GetDistanceBetweenThings(Hero, TomHomePos) "
        "GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 9) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? IsDistanceBetweenThingsUnder(Me, "
        "TomHomePos, 2) ? &0.ClearCommands() GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) "
        "F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() "
        "IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, "
        "Hero, 5) F ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, false) GetHero() "
        "AddPersonToConversation(20, Hero) ? GetHero() AddLineToConversation(20, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') "
        "GetThingWithScriptName('LostTraderTrader') IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 4) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_PLEASE', 0, false, true, false) &0.IsPerformingScriptTask() ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 4) F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &3) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? StartScriptingEntity(Me, &0, 3) F ? "
        "PauseAllNonScriptedEntities(false) S+24=1 S+28=1 ", Tails26)) return 1;
    static const Rule Rules27[] = { { "IsDistanceBetweenThingsUnder", 1, 2, 1 }, { "MsgIsTalkedToBy", 4, 99, 1 }, { "S+20", 4, 0, 1 }, { "S+20", 1, 0, 1 }, { "P+4c", 7, 0, 2 }, { "StartScriptingEntity", 8, 8, 1 }, { "S+1cl", 3, 0, 1 }, { "S+24l", 4, 0, 3 }, { "MsgIsTalkedToBy", 2, 2, 0 }, { "GetHealth", 2, 101, 0 }, { "S+28", 4, 0, 0 }, { "GetDistanceBetweenThings", 3, 3, 8 }, { "IsDistanceBetweenThingsUnder", 2, 2, 0 } };
    static const Tail Tails27[] = { { 1, 3, "" }, { 4, 5, "S+1c=3 S+28=1 " }, { 6, 10, "S+1c=4 S+28=1 " }, { 11, 11, "S+28=1 " }, { 12, 15, "" }, { 16, 16, "PauseAllNonScriptedEntities(false) " }, { 17, 17, "" }, { 18, 21, "S+24=4 " }, { 22, 25, "S+24=5 " }, { 26, 26, "S+24=6 " }, { 27, 29, "S+24=0 " }, { 999, 999, "" } };
    if (Go("scenario 27", Rules27, 13, 30,
        "&0.IsValid() StartScriptingEntity(Me, &0, 4) ? Predicate(alive Me) F ? &1.CSpawnedFuncBase ctor('ParentClass.WatchForQuestFailureState', 0) "
        "parent.AddSpawnedFunction(&1, '') on parent with Me ? GetHero() StartScriptingEntity(Hero, &2, 4) &3.operator[]('TRADER') &3.operator[]('HERO') "
        "StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) FixMovieSequenceCamera(true) RunCutsceneMacro('CS_LOST_TRADER_INTRO', &3, 0, 0, false, "
        "true) FixMovieSequenceCamera(false) GetActiveQuestName() KickOffQuestStartScreen('GetActiveQuestName', true, false) AddCreatureScriptedMode(Me, "
        "'SAD') PauseAllNonScriptedEntities(false) &3._M_erase(0) ? GetThingWithScriptName('TomHomePos') &0.ClearCommands() TomHomePos.GetPos() "
        "&0.MoveToPosition(4/5/6, 1, 1, false, true) IsDistanceBetweenThingsUnder(Me, TomHomePos, 2) ? &0.ClearCommands() GetHero() "
        "EntitySetFacingAngleTowardsThing(Me, Hero, false) ? GetHero() IsDistanceBetweenThingsUnder(Me, Hero, 5) ? rand() ? AddNewConversation(Me, false, "
        "false) GetHero() AddPersonToConversation(0, Hero) ? GetHero() AddLineToConversation(0, 'TEXT_QST_042_TRADERBROTHER_PLEASE', false, Me, Hero) "
        "ClearThingHasInformation(Me) GetHero() EntitySetFacingAngleTowardsThing(Me, Hero, false) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() "
        "&0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &4) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) "
        "GetHero() &0.Speak(Hero, 'TEXT_QST_042_TRADERBROTHER_TALK_REPEAT_10', 0, false, true, false) &0.IsPerformingScriptTask() ? "
        "PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? "
        "&0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) PauseAllNonScriptedEntities(true) &0.GetScriptThing() "
        "GetHealth(Scripted) PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 3) ? F ? "
        "Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, &0, 4) ? StartMovieSequence('', &2) "
        "PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) PauseAllNonScriptedEntities(false) &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? ? MiniMapAddMarker(Me, 'HUD_ORB_QUEST_OPTIONAL') GetThingWithScriptName('LostTraderTrader') "
        "IsDistanceBetweenThingsUnder(Me, LostTraderTrader, 0) F ? Me.MsgIsTalkedToBy('SCRIPT_NAME_HERO') ? &0.IsValid() &0.Release() StartScriptingEntity(Me, "
        "&0, 4) ? StartMovieSequence('', &5) PauseAllNonScriptedEntities(true) &0.GetScriptThing() GetHealth(Scripted) &0.IsValid() &0.Release() "
        "StartScriptingEntity(Me, &0, 3) ? PauseAllNonScriptedEntities(false) S+24=0 ", Tails27)) return 1;
    printf("00ea59e0_TEST PASS\n");
    return 0;
}
