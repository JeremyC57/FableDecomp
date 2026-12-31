// Behaviour test for 0x006D8580 CTCHeroExperience::FrameUpdate(): links the row's object. The decay per frame is the data's value / ConstantFPS, the attack history is cleared
// when its last entry is more than 3 * ConstantFPS frames old. An expired pickup is unlinked and its block is freed (the CRT heap is walked).
#include <stdio.h>
#include <string.h>
#include <math.h>
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?GetActiveComboMultiplierData@CTCHeroExperience@@ABEABVCComboMultiplierData@@XZ=@GetData@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ=@OnDecrease@4")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:@UpdateRow@4=?FrameUpdate@CTCHeroExperience@@UAEXXZ")

#include <malloc.h>
struct Node { Node* next; Node* prev; long a, b; };
struct Hero { void* vft; char pad04[0x2c]; float param, last; long timer; long able; Node* pickups; long pad44[3]; Node* attacks; char* def; };
extern "C" void __fastcall UpdateRow(Hero* self);
extern "C" long g_fps = 25;
static int g_bad, g_decrease; static long g_frame; static Hero g_hero; static char g_managerBytes[0x60], g_def[0x70], g_data[0x20];
static void* g_worldTable[8]; static void* g_world[1] = { g_worldTable };
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }
extern "C" {
long __fastcall GetFrame() { return g_frame; }
void* __fastcall GetWorld(Hero* self) { WANT(self == &g_hero); return g_world; }
void __fastcall OnDecrease(Hero* self) { WANT(self == &g_hero); ++g_decrease; }
char* __fastcall GetData(Hero* self) { WANT(self == &g_hero); return g_data; }
}
static char* __fastcall Manager(void* world) { WANT(world == g_world); return g_managerBytes; }
static char* __fastcall Wrong(void*) { ++g_bad; return g_managerBytes; }
static Node g_p[3], g_a[3];
static bool InUse(void* p) { return _msize(p) == sizeof(Node); }        // the size of a freed block is not known to the heap
static void Ring(Node* n, int c) { for (int i = 0; i < c; ++i) { n[i].next = &n[(i + 1) % c]; n[i].prev = &n[(i + c - 1) % c]; } }
static void Set(float param, long timer, long pickup1, long pickup2, long attribute, long attackFrame, long frame)
{
    memset(&g_hero, 0, sizeof g_hero); Ring(g_p, 3); Ring(g_a, 3); g_p[1].a = pickup1; g_p[2].a = pickup2; g_a[1].a = 4; g_a[1].b = 1; g_a[2].a = attribute; g_a[2].b = attackFrame;
    g_hero.param = param; g_hero.timer = timer; g_hero.pickups = &g_p[0]; g_hero.attacks = &g_a[0]; g_hero.def = g_def; *(float*)(g_def + 0x64) = 10.0f; *(float*)(g_data + 0x10) = 50.0f;
    g_managerBytes[0x54] = g_managerBytes[0x55] = 0; g_decrease = 0; g_frame = frame;
}
int main()
{
    for (int i = 0; i < 8; ++i) g_worldTable[i] = (void*)Wrong; g_worldTable[4] = (void*)Manager;
    Set(21.0f, 0, 2, 5, 3, 100, 175); UpdateRow(&g_hero);                      // decay 50 / 25 = 2: 21 -> 19, multiplier 3 -> 2; age 75 is not more than 3 s
    WANT(Near(g_hero.param, 19.0f) && Near(g_hero.last, 19.0f) && g_decrease == 1 && g_p[1].a == 1 && g_p[2].a == 4 && g_a[2].a == 3 && g_a[1].a == 4);
    Set(29.0f, 0, 9, 5, 3, 100, 176); Node* gone = (Node*)malloc(sizeof(Node)); gone->a = 1; gone->next = &g_p[1]; gone->prev = &g_p[0]; g_p[0].next = g_p[1].prev = gone;
    WANT(InUse(gone)); UpdateRow(&g_hero); WANT(!InUse(gone));                     // same multiplier; first pickup leaves the list; history cleared at age 76
    WANT(Near(g_hero.param, 27.0f) && g_decrease == 0 && g_p[0].next == &g_p[1] && g_p[1].prev == &g_p[0] && g_p[1].a == 8 && g_p[2].a == 4);
    WANT(g_a[1].a == -1 && g_a[1].b == 0 && g_a[2].a == -1 && g_a[2].b == 0);
    g_fps = 50; Set(29.0f, 0, 3, 3, 3, 100, 250); UpdateRow(&g_hero);          // 50 frames a second: decay 1, limit 150 frames
    WANT(Near(g_hero.param, 28.0f) && g_a[2].a == 3); Set(29.0f, 0, 3, 3, 3, 100, 251); UpdateRow(&g_hero); WANT(g_a[2].a == -1); g_fps = 25;
    Set(1.0f, 0, 3, 3, -1, 100, 900); UpdateRow(&g_hero);                      // never below 0; an empty last entry is not cleared again
    WANT(g_hero.param == 0.0f && g_a[1].a == 4 && g_a[1].b == 1);
    Set(21.0f, 7, 3, 3, 3, 100, 100); UpdateRow(&g_hero); WANT(g_hero.timer == 6 && g_hero.param == 21.0f && g_decrease == 0);
    for (int m = 0x54; m <= 0x55; ++m) { Set(21.0f, 7, 3, 3, 3, 100, 176); g_managerBytes[m] = 1; UpdateRow(&g_hero); WANT(g_hero.timer == 7 && g_hero.param == 21.0f && g_p[1].a == 2 && g_a[2].a == -1); }
    Set(21.0f, 7, 3, 3, 3, 100, 900); g_a[0].next = g_a[0].prev = &g_a[0]; UpdateRow(&g_hero); WANT(g_a[2].a == 3);      // empty history
    printf(g_bad ? "006d8580_TEST FAIL\n" : "006d8580_TEST PASS\n");
    return g_bad ? 1 : 0;
}
