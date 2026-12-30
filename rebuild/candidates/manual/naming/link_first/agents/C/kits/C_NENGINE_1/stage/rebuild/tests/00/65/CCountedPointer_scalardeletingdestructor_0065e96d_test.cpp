// Behaviour test for 0x0065E96D: CCountedPointer<CVillageTaskPickCrops>::`scalar deleting destructor'
// The pointer is released; its memory goes back only when bit 0 of the flags is set; the pointer comes back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Info { long Count; void (__fastcall* Delete)(void*); void* Data; };
struct Counted { void* Data; Info* Block; };
struct Node { Node* Next; Node* Prev; Counted Task; };
struct Task { void** Table; long Refs; int Index; };
static Task g_task[4]; static Info g_info[4]; static Node g_head, g_node[4]; static int g_converted;
static int IndexOf(Node* n) { for (int i = 0; i < 4; ++i) if (n == &g_node[i]) return i; return n == &g_head ? 9 : -1; }
static void LogI(const char* what, int i) { char b[40]; sprintf(b, "%s%d", what, i); Log(b); }
static void Build(int n)                                                                                       // the list of n tasks, each held once by its node
{
    g_head.Next = g_head.Prev = &g_head; g_head.Task.Data = (void*)0x11; g_head.Task.Block = 0;
    for (int i = 0; i < 4; ++i) { g_task[i].Index = i; g_info[i].Count = 7; g_info[i].Data = &g_task[i]; g_node[i].Task.Data = &g_task[i]; g_node[i].Task.Block = &g_info[i]; g_node[i].Next = g_node[i].Prev = 0; }
    for (int k = 0; k < n; ++k) { Node* p = g_head.Prev; g_node[k].Prev = p; g_node[k].Next = &g_head; p->Next = &g_node[k]; g_head.Prev = &g_node[k]; }
}
static void Counts() { for (int i = 0; i < 4; ++i) CHECK(g_info[i].Count == 7); }                              // every conversion was released

extern "C" void* __fastcall Function(Counted* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_G?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEPAXI@Z")
static void* g_gone; void __cdecl operator delete(void* p) { Log("delete"); g_gone = p; }
extern "C" void __fastcall Release(Counted* c) { CHECK(c->Block && c->Block->Data == c->Data); LogI("release", ((Task*)c->Data)->Index); --c->Block->Count; c->Data = 0; c->Block = 0; }
#pragma comment(linker, "/alternatename:?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ=@Release@4")
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) {
        Build(1); Counted c = { &g_task[2], &g_info[2] }; g_gone = 0; CHECK(Function(&c, 0, flags) == &c); EXPECT(flags & 1 ? "release2 delete " : "release2 "); CHECK(g_gone == (flags & 1 ? &c : 0)); CHECK(g_info[2].Count == 6);
    }
    printf(g_fails ? "0065e96d_TEST FAIL\n" : "AUTO_TINY_0065e96d_TEST PASS\n");
    return g_fails ? 1 : 0;
}
