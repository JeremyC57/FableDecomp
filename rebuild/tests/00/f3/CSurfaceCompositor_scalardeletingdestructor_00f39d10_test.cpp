// Behaviour test for 0x00F39D10 CSurfaceCompositor's deleting destructor: links the row's object. The target at +0x10 is released (its counter ended at 0), an open capture block is restored, then comes the base class; the object itself is freed only with the flag.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndBase@4")
#pragma comment(linker, "/alternatename:??_GCRenderTarget@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCSurface@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@Restore@4")
#pragma comment(linker, "/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_g_states")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:@Row@12=??_GCSurfaceCompositor@@UAEPAXI@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_manager[4]; extern "C" { void* g_states = g_manager; } struct Counter { long count; void (__fastcall *end)(void*); void* data; };
struct Compositor { void* table; void* surface; bool open; char p1[3]; long blend; void* target; Counter* counter; long after; }; static Compositor g_self; static Counter g_counter; static int g_ended, g_restored, g_bases, g_freedSelf, g_freedCounter;
static void __fastcall End(void* data) { WANT(data == &g_bases && g_counter.count == 0); ++g_ended; }
void __cdecl operator delete(void* p) { if (p == &g_self) { ++g_freedSelf; WANT(g_bases == 1); } else { ++g_freedCounter; WANT(p == &g_counter && g_ended == 1); } }
extern "C" void __fastcall Restore(void* self) { WANT(self == g_manager && !g_self.open && !g_bases); ++g_restored; }
extern "C" void __fastcall EndBase(void* self) { WANT(self == &g_self); ++g_bases; }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (int count = 0; count < 3; ++count) for (int open = 0; open < 2; ++open) for (unsigned int flags = 0; flags < 4; ++flags) {
        g_self.open = open != 0; g_self.counter = count ? &g_counter : 0; g_self.target = (void*)5; g_self.after = 9; g_counter.count = count; g_counter.end = End; g_counter.data = &g_bases; g_ended = g_restored = g_bases = g_freedSelf = g_freedCounter = 0;
        WANT(Row(&g_self, 0, flags) == &g_self); WANT(g_ended == (count == 1) && g_freedCounter == g_ended && g_restored == open && g_bases == 1 && g_freedSelf == (int)(flags & 1) && g_self.target == 0 && g_self.counter == 0 && !g_self.open && g_self.after == 9); WANT(count < 2 || g_counter.count == 1);
    }
    printf(g_bad ? "00f39d10_TEST FAIL\n" : "PASS_00f39d10\n");
    return g_bad ? 1 : 0;
}
