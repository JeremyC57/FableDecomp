// Behaviour test for 0x00CB7B60 CScriptBase::OnRegionUnloaded: links the row's object. Every thread of this region, and no other, is paused.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@CompareText@8")
#pragma comment(linker, "/alternatename:?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z=@Pause@12")
#pragma comment(linker, "/alternatename:@RegionRow@12=?OnRegionUnloaded@CScriptBase@@QAEXABVCCharString@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Text { const char* data; unsigned long length; };
struct Thread { char pad[0x24]; Text* region; }; struct Node { Node* next; Node* prev; Thread* data; long* info; }; struct Scripts { void* vft; Node* threads; };
extern "C" void __fastcall RegionRow(Scripts* self, int, Text* const* region);
static Thread g_threads[7]; static int g_paused[7];
extern "C" {
long __fastcall CompareText(const char* a, const char* b) { return strcmp(a, b); }
void __fastcall Pause(Thread* t, int, bool paused) { WANT(t >= g_threads && t < g_threads + 7); WANT(paused == true); ++g_paused[t - g_threads]; }
}
int main()
{
    Text oak = { "Oakvale", 7 }, oak2 = { "Oakvale", 7 }, bow = { "Bowerst", 7 }, longer = { "Oakvale2", 8 }, lying = { "Oakvale", 6 };
    Text* of[7] = { &oak, &bow, &oak2, 0, &longer, &oak, &lying }; Node head, n[7]; Scripts s = { 0, &head }; Text* none = 0; Text* here = &oak;
    head.next = head.prev = &head; RegionRow(&s, 0, &here); for (int i = 0; i < 7; ++i) WANT(g_paused[i] == 0);
    for (int j = 0; j < 7; ++j) { g_threads[j].region = of[j]; n[j].data = &g_threads[j]; n[j].next = j < 6 ? &n[j + 1] : &head; }
    head.next = n; RegionRow(&s, 0, &here);
    static const int want[7] = { 1, 0, 1, 0, 0, 1, 0 }; for (int k = 0; k < 7; ++k) WANT(g_paused[k] == want[k]);
    RegionRow(&s, 0, &none); for (int m = 0; m < 7; ++m) WANT(g_paused[m] == (m == 3 ? 1 : want[m]));      // a thread without a region belongs to no region
    printf(g_bad ? "00cb7b60_TEST FAIL\n" : "00cb7b60_TEST PASS\n");
    return g_bad ? 1 : 0;
}
