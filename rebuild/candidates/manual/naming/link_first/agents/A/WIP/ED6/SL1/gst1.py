import os
S=os.environ['S']; W=S+'/wt_ed2/'; import glob
B='''// Behaviour test for 0x%s %s. It runs the row's own object, the unit of 0x009D87F0, 0x009D8690 and 0x009D8890: the three
// functions have to use one and the same active thread. Only the stack switch and the vector's resize are stand-ins.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <setjmp.h>
#pragma comment(linker, "/alternatename:@switch_to@4=?SwitchToMicroThread@MicroThread@@YI_NPAVMicroThreadInfo@1@@Z")
#pragma comment(linker, "/alternatename:@thread_return@0=?MicroThreadReturn@MicroThread@@YIXXZ")
#pragma comment(linker, "/alternatename:@stack_size@4=?MicroThreadStackSize@MicroThreadDetails@MicroThread@@UBEIXZ")
#pragma comment(linker, "/alternatename:?MicroThreadSleep@MicroThread@@YIXXZ=@sleep@0")
#pragma comment(linker, "/alternatename:?resize@?$vector@EV?$allocator@E@std@@@std@@QAEXIABE@Z=@resize@16")
#pragma comment(linker, "/alternatename:?PGlobalStackPointer@MicroThread@@3PAEA=_gParked")
#pragma comment(linker, "/alternatename:?PScriptStackTop@MicroThread@@3PAEA=_gTop")
struct Thread { void** Table; bool Dead; unsigned char* Start; unsigned char* Finish; unsigned char* End; };        // MicroThreadDetails, 0x14 bytes
extern "C" bool __fastcall switch_to(Thread* thread);          // 0x009D87F0
extern "C" void __fastcall thread_return();                    // 0x009D8690
extern "C" unsigned int __fastcall stack_size(Thread* thread); // 0x009D8890, slot 1 of the class table
static unsigned char gStack[192], gImage[3][64]; extern "C" unsigned char* gParked; extern "C" unsigned char* gTop; unsigned char* gParked; unsigned char* gTop = gStack + 128;
static Thread gThread[3]; static Thread* gRuns; static int gSwitches, gInside, gSleeps, gEnds, gBad, gMarked; static jmp_buf gEscape;
static void not_called() { std::printf("unexpected call\\n"); std::exit(9); }
static void __fastcall mark_dead(Thread* self) { gBad += self != gRuns; ++gMarked; self->Dead = true; }        // slot 0
static void* gTable[3] = { (void*)mark_dead, (void*)not_called, (void*)not_called };
extern "C" void __fastcall resize(unsigned char** self, int, unsigned int size, const unsigned char* fill)        // 0x00486189
{
    unsigned int old = (unsigned int)(self[1] - self[0]); gBad += *fill != 0 || size > 64; for (unsigned int i = old; i < size; ++i) self[0][i] = *fill; self[1] = self[0] + size;
}
extern "C" void __fastcall sleep()        // 0x009D8650: the thread gRuns runs now
{
    if (gInside) { if (++gSleeps == 3) longjmp(gEscape, 1); return; }        // called by a thread that has ended: it sleeps again and again
    ++gSwitches; unsigned int kept = (unsigned int)(gRuns->Finish - gRuns->Start);
    gBad += gParked != gTop - kept || std::memcmp(gParked, gRuns->Start, kept) != 0;        // its image stands below the top of the shared stack
    for (int i = 0; i < 3; ++i) gBad += stack_size(gThread + i) != (gThread + i == gRuns ? 0u : (unsigned int)(gThread[i].Finish - gThread[i].Start));
    gParked -= 4; for (int i = 0; i < 4; ++i) gParked[i] = (unsigned char)(0xA0 + gSwitches + i);        // the thread's stack grows by four bytes
    if (gEnds) { gInside = 1; gSleeps = 0; if (setjmp(gEscape) == 0) { thread_return(); ++gBad; } gBad += gSleeps != 3; gInside = 0; }
}
int main()
{
    int ok = 1; std::memset(gTop, 0x77, 64);                  // nothing may be written above the top of the shared stack
    for (int i = 0; i < 3; ++i) { Thread t = { gTable, false, gImage[i], gImage[i] + 8 * (i + 1), gImage[i] + 64 }; gThread[i] = t; for (int k = 0; k < 64; ++k) gImage[i][k] = (unsigned char)(16 * i + k); ok &= stack_size(gThread + i) == 8u * (i + 1); }
    static const int kOrder[] = { 0, 2, 1, 1, 0, 2 }; static const int kEnds[] = { 0, 0, 0, 1, 1, 0 };
    for (int n = 0; n < 6; ++n) {
        gRuns = gThread + kOrder[n]; gEnds = kEnds[n]; int marked = gMarked; unsigned int old = (unsigned int)(gRuns->Finish - gRuns->Start); unsigned char before[64]; std::memcpy(before, gRuns->Start, 64);
        bool alive = switch_to(gRuns); ok &= alive == !gEnds && gRuns->Dead == (gEnds != 0) && gMarked == marked + gEnds && gSwitches == n + 1;
        // the grown image is kept: the four new bytes, then the old ones
        ok &= (unsigned int)(gRuns->Finish - gRuns->Start) == old + 4 && std::memcmp(gRuns->Start + 4, before, old) == 0; for (int i = 0; i < 4; ++i) ok &= gRuns->Start[i] == (unsigned char)(0xA0 + gSwitches + i);
        ok &= stack_size(gRuns) == 0;        // it stays the active one until the next switch
    }
    for (int i = 0; i < 64; ++i) ok &= gTop[i] == 0x77;
    ok &= gBad == 0 && gMarked == 2;
    std::printf(ok ? "%s_TEST PASS\\n" : "%s_TEST FAIL\\n");
    return ok ? 0 : 1;
}
'''
for a,t in (('009d87f0','MicroThread::SwitchToMicroThread(MicroThreadInfo*)'),('009d8690','MicroThread::MicroThreadReturn()'),('009d8890','MicroThread::MicroThreadDetails::MicroThreadStackSize() const')):
    q=glob.glob(W+'rebuild/tests/00/9d/*_%s_test.cpp'%a)[0][len(W):]; d='w/SL1/st1/'+q; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',newline='\n').write(B%(a.upper(),t,a,a))
