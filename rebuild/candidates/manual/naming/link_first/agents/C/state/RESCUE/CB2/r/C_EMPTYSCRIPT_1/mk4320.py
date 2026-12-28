# mk4320.py : writes et/00ef4320.cpp, the test linked with the row's own object
import os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; O=S+'/lanes/CB2/r/C_EMPTYSCRIPT_1/'
u=[l for l in subprocess.run(['python3',O+'und.py',S+'/tmp1/mv/o/und/u7_d_4320/x.obj'],capture_output=True,text=True).stdout.split('\n') if l.startswith('?')]
M={'??1CBaseClass@@UAE@XZ':'@ClassEnd@8','??1CIsThingAlive@NScript@@UAE@XZ':'@AliveEnd@8','?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ':'@Terminating@8',
'?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z':'@SetPredicate@12'}
own={'??2@YAPAXI@Z','??3@YAXPAX@Z'}
pr=['/alternatename:@Row@8=?Main@CMeanBandit@CPersonalScript_EmptyScript@NScript@@EAEXXZ','/alternatename:_g_aliveTable=??_7CIsThingAlive@NScript@@6B@']
pr+=['/alternatename:%s=%s'%(s,M[s]) for s in u if s in M]+['/alternatename:%s=_Unexpected'%s for s in u if s not in M and s not in own]
t='''// Behaviour test of 0x00EF4320 CMeanBandit::Main, linked with the row's own object: the predicate over Me, the bound hands while the hero is clothed, the stealing and the
// break-off range while he is not, and every way out: at each question whether the thread ends the answer is yes once.
// Every outside function and every virtual slot the row uses is a stand-in that notes what it was given; everything else ends the test. The copy and the end of a script
// thing are the ones in the row's object, so the reference counts below are real.
#include <cstdio>
#include <cstdlib>
#include <cstring>

'''+''.join('#pragma comment(linker, "%s")\n'%p for p in pr)+r'''
extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Block { long Count; void (__fastcall* Delete)(void*); void* Data; };                      // engine/CCountedPointer.h
struct Thing { void* Table; const char* Data; Block* Info; };                                    // engine/CScriptThing.h, 12 bytes; Data: here the name
struct Alive { void* Table; Thing Who; };                                                        // engine/CIsThingAlive.h, 16 bytes
static char g_log[4096];
static void Log(const char* text) { if (std::strlen(g_log) + std::strlen(text) < sizeof g_log) std::strcat(g_log, text); else Unexpected(); }
void* operator new(unsigned int) { Unexpected(); return 0; }
void operator delete(void*) { Unexpected(); }
static void __fastcall Die(void*) { Unexpected(); }                                              // the script holds Me: no copy is the last one
static Block g_me;
static union { unsigned char Raw[0x1C]; void* Align; } g_self;
static Thing* Me() { return reinterpret_cast<Thing*>(g_self.Raw + 8); }
static bool Copy(const Thing* t) { return t != Me() && t->Data == Me()->Data && t->Info == &g_me; }
static void Drop(Thing* t) { --t->Info->Count; t->Info = 0; }                                    // a thing given by value is ended by the function that takes it
extern "C" void __fastcall ClassEnd(void*, int) { }
// the predicate
extern "C" void* g_aliveTable[]; static int g_alive;
extern "C" void __fastcall SetPredicate(void* self, int, const Alive* p)
{
    if (self != g_self.Raw || p->Table != g_aliveTable || !Copy(&p->Who) || g_me.Count != 2) Unexpected(); ++g_alive; Log("P");
}
extern "C" void __fastcall AliveEnd(Alive* a, int) { if (!Copy(&a->Who) || g_alive != 1) Unexpected(); Drop(&a->Who); --g_alive; Log("p"); }
// the thread and the game
static void* g_gameTable[830]; static void** g_game = g_gameTable;
static int g_checks, g_stopAt, g_frames, g_nakedFrom, g_nakedTo;
extern "C" bool __fastcall Terminating(void* self, int) { if (self != g_self.Raw) Unexpected(); return ++g_checks == g_stopAt; }
static void Game(const void* g) { if (g != &g_game || g_alive) Unexpected(); }
static void __fastcall Trap(void*) { Unexpected(); }
static void __fastcall Frame(void* g) { Game(g); if (++g_frames > 60) Unexpected(); Log("F"); }  // 60: a loop that never ends
static bool __fastcall Naked(void* g) { Game(g); return g_frames >= g_nakedFrom && g_frames < g_nakedTo; }
static void __fastcall Hands(void* g, int, const Thing* t, int bound) { Game(g); if (t != Me()) Unexpected(); Log((bound & 0xFF) ? "B" : "b"); }
static void __fastcall Steal(void* g, int, Thing t, int on) { Game(g); if (!Copy(&t) || !(on & 0xFF)) Unexpected(); Drop(&t); Log("S"); }
static void __fastcall Range(void* g, int, Thing t, float range) { Game(g); if (!Copy(&t) || range != 0.0f) Unexpected(); Drop(&t); Log("R"); }
static void __fastcall StealEnd(void* g, int, Thing t) { Game(g); if (!Copy(&t)) Unexpected(); Drop(&t); Log("s"); }
static void __fastcall RangeEnd(void* g, int, Thing t) { Game(g); if (!Copy(&t)) Unexpected(); Drop(&t); Log("r"); }
extern "C" void __fastcall Row(void*, int);
static bool Go(int nakedFrom, int nakedTo, int stopAt, const char* want)
{
    g_log[0] = 0; g_alive = g_checks = g_frames = 0; g_stopAt = stopAt; g_nakedFrom = nakedFrom; g_nakedTo = nakedTo;
    g_me.Count = 1; g_me.Delete = &Die; g_me.Data = &g_me; std::memset(g_self.Raw, 0xCC, sizeof g_self.Raw);
    *reinterpret_cast<void**>(g_self.Raw + 4) = &g_game; Me()->Data = "Me"; Me()->Info = &g_me;
    Row(g_self.Raw, 0);
    if (!std::strcmp(g_log, want) && g_checks == stopAt && g_me.Count == 1 && !g_alive) return true;
    std::printf("00ef4320_TEST FAIL stop %d: %s, not %s; Me %ld\n", stopAt, g_log, want, g_me.Count); return false;
}
int main()
{
    int i; for (i = 0; i < 830; ++i) g_gameTable[i] = reinterpret_cast<void*>(&Trap);
    g_gameTable[7] = reinterpret_cast<void*>(&Frame); g_gameTable[188] = reinterpret_cast<void*>(&Naked); g_gameTable[494] = reinterpret_cast<void*>(&Hands);
    g_gameTable[817] = reinterpret_cast<void*>(&Range); g_gameTable[819] = reinterpret_cast<void*>(&RangeEnd);
    g_gameTable[820] = reinterpret_cast<void*>(&Steal); g_gameTable[822] = reinterpret_cast<void*>(&StealEnd);
    // The hero is unclothed from frame 3 up to frame 5. Questions: after the first frame, at the head of the loop, after each frame of a wait, after a wait.
    static const char* const part[] = { "PpF", "PpF", "PpFBF", "PpFBFF", "PpFBFF", "PpFBFFbSRF", "PpFBFFbSRFF", "PpFBFFbSRFF", "PpFBFFbSRFFsrF", "PpFBFFbSRFFsrFBF" };
    for (i = 0; i < 10; ++i) if (!Go(3, 5, i + 1, part[i])) return 1;
    if (!Go(100, 200, 6, "PpFBFFFF")) return 1;                                                   // never unclothed: he stays bound
    if (!Go(0, 3, 7, "PpFBbSRFFsrF")) return 1;                                                   // unclothed from the start: the first wait has no frame
    if (!Go(0, 0, 3, "PpFBF")) return 1;
    std::printf("00ef4320_TEST PASS\n");
    return 0;
}
'''
open(O+'et/00ef4320.cpp','w').write(t); print(len(pr),'pragmas')
