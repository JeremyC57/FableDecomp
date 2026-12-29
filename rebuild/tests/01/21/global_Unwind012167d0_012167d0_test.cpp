// Behaviour test for 0x012167D0: the unwind part of CReverbDspProcessor::CreateProcessor() -- frees the kernel object when its constructor throws
// The constructor throws through the function: the block is freed once and the shared state stays; operator new throws: nothing is freed; and the four paths without a throw.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:?AddSamples@CReverbFns@@UAEXPAMPBMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ApplyFilterOrder2@CReverbFns@@UAEXPAMPBM110I@Z=_Unused")
#pragma comment(linker, "/alternatename:?ScaleAddSamples@CReverbFns@@UAEXPAMPBMMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ScaleAddSamples@CReverbFns@@UAEXPAMPBMMMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ScaleSamples@CReverbFns@@UAEXPAMMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ScaleSamples@CReverbFns@@UAEXPAMMMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ScaleSamples@CReverbFns@@UAEXPAMPBMMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?ScaleSamples@CReverbFns@@UAEXPAMPBMMMI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Type@CReverbFns@@UAE?AW4eReverbType@1@XZ=_Unused")
#pragma comment(linker, "/alternatename:___CxxFrameHandler=_Unused")
#pragma comment(linker, "/alternatename:__except_list=_Unused")
extern "C" { void* g_dsp; int g_count; bool g_sse; }
#pragma comment(linker, "/alternatename:?m_pDSP@CReverbDspProcessor@@1PAVCReverbFns@@A=_g_dsp")
#pragma comment(linker, "/alternatename:?m_iDSP_ResourceCount@CReverbDspProcessor@@1HA=_g_count")
#pragma comment(linker, "/alternatename:?m_bHasSSE@CSalCpuInfo@@0_NA=_g_sse")
static long g_block[2]; static bool g_noMemory, g_throw, g_throwNew;
extern "C" void* __cdecl Allocate(unsigned int size) { CHECK(size == 4); Log("new"); if (g_throwNew) throw 2; return g_noMemory ? 0 : g_block; }
extern "C" void __cdecl Release(void* memory) { CHECK(memory == g_block); Log("free"); }
#pragma comment(linker, "/alternatename:??2CReverbFns@@SAPAXI@Z=_Allocate")
#pragma comment(linker, "/alternatename:??3CReverbFns@@SAXPAX@Z=_Release")
extern "C" void* __fastcall MakeSse(void* self) { CHECK(self == g_block); Log("sse"); if (g_throw) throw 1; *(long*)self = 77; return self; }
#pragma comment(linker, "/alternatename:??0CReverbFnsSSE@@QAE@XZ=@MakeSse@4")

extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?CreateProcessor@CReverbDspProcessor@@AAE_NXZ")
int main()
{
    long self[1];
    g_noMemory = false; for (int t = 0; t < 3; ++t) {                                    // operator new throws without and with SSE, then the constructor
        g_sse = t != 0; g_throwNew = t < 2; g_throw = t == 2; g_dsp = self; g_count = 9; int caught = 0; try { (FillStack(), Function)(self); } catch (int what) { caught = what; } CHECK(caught == (t < 2 ? 2 : 1)); EXPECT(t < 2 ? "new " : "new sse free "); CHECK(g_dsp == self && g_count == 9);
    }
    g_throw = false;
    for (int k = 0; k < 4; ++k) { g_sse = k & 1; g_noMemory = (k & 2) != 0; g_dsp = self; g_count = 9; g_block[0] = 0x5A5A5A5A; CHECK((FillStack(), Function)(self) == !g_noMemory); EXPECT(g_sse && !g_noMemory ? "new sse " : "new "); CHECK(g_dsp == (g_noMemory ? 0 : (void*)g_block) && g_count == (g_noMemory ? 9 : 1)); if (!g_noMemory) CHECK(g_sse ? g_block[0] == 77 : g_block[0] != 77 && g_block[0] != 0x5A5A5A5A); }
    printf(g_fails ? "012167d0_TEST FAIL\n" : "012167d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
