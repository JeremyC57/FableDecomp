// Behaviour test for 0x007A4210, CCountedPointer<CTCWillLightning::CLightningBeam>(beam): the count block starts at one, and its deleter ends the beam: a living beam thing is killed, a dead one is left alone. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; };
static int g_kills, g_ended; struct Thing { char Object[0x91]; unsigned char Dead; };
extern "C" void __fastcall Kill(Thing* t, void*, int now) { CHECK(now == 1 && !(t->Dead & 1)); t->Dead |= 1; ++g_kills; }
struct Beam { void* Table; void* PointerTable; Thing* Item; char Rest[0x40]; void** Beams; char More[0x28]; };     // the beam's thing stands behind an intelligent pointer at +4, a list of beams at +0x4C
extern "C" void __fastcall EndBeam(Beam* b) { ++g_ended; if (b->Item && !(b->Item->Dead & 1)) Kill(b->Item, 0, 1); b->Item = 0; free(b->Beams); }        // what ~CLightningBeam, 0x007A0770, does first
#pragma comment(linker, "/alternatename:??1CLightningBeam@CTCWillLightning@@QAE@XZ=@EndBeam@4")
extern "C" void* __fastcall Function(void** self, void*, Beam* beam);
#pragma comment(linker, "/alternatename:@Function@12=??0?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@QAE@PAVCLightningBeam@CTCWillLightning@@@Z")
int main()
{
    for (int turn = 0; turn < 12; ++turn) {
        void* p[3] = { (void*)7, (void*)7, (void*)7 }; Thing t; memset(&t, 0, sizeof t); t.Dead = turn % 3 == 1 ? 1 : 0; FreshHeap(); g_kills = g_ended = 0;
        if (turn % 4 == 3) { CHECK(Function(p, 0, 0) == p && p[0] == 0 && p[1] == 0 && p[2] == (void*)7 && g_mallocs == 0); HeapIsEmpty(); continue; }
        Beam* b = (Beam*)malloc(0x78); memset(b, 0, 0x78); b->Item = turn % 3 == 2 ? 0 : &t; b->Beams = (void**)malloc(16); b->Beams[0] = b->Beams[1] = b->Beams;
        if (turn == 8) { g_refuse = 0; CHECK(Function(p, 0, b) == p && p[0] == b && p[1] == 0); free(b->Beams); free(b); HeapIsEmpty(); continue; }       // no memory for the count block
        CHECK(Function(p, 0, b) == p && p[0] == b && p[2] == (void*)7); Info* info = (Info*)p[1]; CHECK(info && SizeOf(info) == 12 && info->Count == 1 && info->Object == b && !g_ended);
        info->Delete(info->Object); CHECK(g_ended == 1 && g_kills == (turn % 3 == 0) && SizeOf(b) == 0);        // killed only if it lived; the beam's block is freed
        info->Delete(0); CHECK(g_ended == 1); free(info); HeapIsEmpty();
    }
    printf(g_fails ? "007a4210_TEST FAIL\n" : "007a4210_TEST PASS\n");
    return g_fails ? 1 : 0;
}
