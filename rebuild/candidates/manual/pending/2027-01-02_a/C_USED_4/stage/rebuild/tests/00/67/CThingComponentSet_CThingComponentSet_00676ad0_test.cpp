// Behaviour test of 0x00676AD0, CPersistTraits<CThingComponentSet>::~CPersistTraits, run on the object of 0x00676BE0, which writes it.
// Expected from the code of Fable.exe: the traits hold one component set; its entries are given back with delete[], the pointer and the size byte become 0. No other byte changes.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPersistContext.h"
static int g_frees; static void* g_freed; static char g_object[16];
void __cdecl operator delete[](void* p) { ++g_frees; g_freed = p; if (*(void**)(g_object + 4) != p || g_object[8] == 0) g_frees = 100; }   // both are cleared only afterwards
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); g_frees = 100; }   // what only other functions of the object call
template<> void CPersistContext::Transfer<bool>(const char*, bool&, const bool&) { Outside(); }
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=_Outside")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Outside")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?TransferBinaryIn@CThingComponentSet@@QAEXAAVCMemoryDataInputStream@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@CThingComponentSet@@QBEXAAVCDataOutputStream@@@Z=_Outside")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=_Outside")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=_Outside")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ")
int main()
{
    int fails = 0; static char entries[8];
    for (int run = 0; run < 2; ++run) {   // delete[] gets a null pointer too
        memset(g_object, 0x5B, sizeof g_object); *(void**)(g_object + 4) = run ? entries : 0; g_frees = 0; Function(g_object + 4);
        if (g_frees != 1 || g_freed != (run ? entries : 0)) { ++fails; printf("run %d: freed %d times, %p\n", run, g_frees, g_freed); }
        for (int i = 0; i < 16; ++i) if (g_object[i] != (i >= 4 && i < 9 ? 0 : 0x5B)) { ++fails; printf("run %d: byte %d is %d\n", run, i, g_object[i]); }
    }
    printf(fails ? "FAIL\n" : "PASS_00676ad0\n"); return fails ? 1 : 0;
}
