// Behaviour test for 0x006E75C0 CGameScriptInterface::WorldUpdate(bool), linked with the row's own object: once per game second every script timer above
// zero goes down by one; not while inactive, in a movie sequence or in a cutscene.
#pragma comment(linker, "/alternatename:@Row@12=?WorldUpdate@CGameScriptInterface@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ=@Next@8")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
struct STimer { bool Black; STimer* Parent; STimer* Left; STimer* Right; long Key; long Seconds; };
struct SGame { void** Slots; char Pad[0x38]; STimer* Header; unsigned long Count; long Less; };   // ScriptTimers +0x3C
extern "C" { long g_fps = 30; }
static long g_frame; static bool g_movie, g_cut; static int g_asked, g_steps; static SGame g_game; static STimer h, t[4];
extern "C" long __fastcall Frame() { return g_frame; }                                          // 0x0049D870
extern "C" STimer** __fastcall Next(STimer** self, int) { ++g_steps; *self = (*self)->Right; return self; }   // 0x0059299D: here the entries hang in a row
static bool __fastcall Movie(SGame* self, int) { NEED(self == &g_game); g_asked |= 1; return g_movie; }
static bool __fastcall Cut(SGame* self, int) { NEED(self == &g_game); g_asked |= 2; return g_cut; }
extern "C" void __fastcall Row(SGame* game, int, bool active);
static bool Is(long a, long b, long c, long d) { return t[0].Seconds == a && t[1].Seconds == b && t[2].Seconds == c && t[3].Seconds == d; }
static void Run(bool active, long frame, bool movie, bool cut) { t[0].Seconds = 5; t[1].Seconds = 1; t[2].Seconds = 0; t[3].Seconds = -3; g_frame = frame; g_movie = movie; g_cut = cut; g_asked = g_steps = 0; Row(&g_game, 0, active); }
int main()
{
    static void* slots[400]; for (int i = 0; i < 400; ++i) slots[i] = (void*)Unexpected;
    slots[0x62c / 4] = (void*)Movie; slots[0x608 / 4] = (void*)Cut;
    g_game.Slots = slots; g_game.Header = &h; g_game.Count = 4; h.Left = &t[0]; h.Key = 77; h.Seconds = 88;
    for (int k = 0; k < 4; ++k) { t[k].Right = k < 3 ? &t[k + 1] : &h; t[k].Key = 10 + k; }
    Run(true, 90, false, false);  NEED(Is(4, 0, 0, -3) && g_steps == 4 && g_asked == 3);
    Run(true, 0, false, false);   NEED(Is(4, 0, 0, -3) && g_steps == 4);
    Run(true, 91, false, false);  NEED(Is(5, 1, 0, -3) && g_steps == 0);
    Run(true, 45, false, false);  NEED(Is(5, 1, 0, -3) && g_steps == 0);
    Run(false, 90, false, false); NEED(Is(5, 1, 0, -3) && g_steps == 0);
    Run(true, 90, true, false);   NEED(Is(5, 1, 0, -3) && g_steps == 0 && (g_asked & 1));
    Run(true, 90, false, true);   NEED(Is(5, 1, 0, -3) && g_steps == 0 && (g_asked & 2));
    g_fps = 45; Run(true, 90, false, false); NEED(Is(4, 0, 0, -3));
    Run(true, 60, false, false);  NEED(Is(5, 1, 0, -3));
    NEED(h.Seconds == 88 && h.Key == 77 && t[0].Key == 10 && t[3].Key == 13);
    h.Left = &h; g_game.Count = 0; Run(true, 90, false, false); NEED(Is(5, 1, 0, -3) && g_steps == 0);   // no timers
    return Done("006e75c0_TEST PASS");
}
