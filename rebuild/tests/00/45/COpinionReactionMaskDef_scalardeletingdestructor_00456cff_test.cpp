// Behaviour test for 0x00456CFF, the deleting destructor of COpinionReactionMaskDef, linked with the row's object: the nodes of the map are freed, then its header node, then the
// destructor of the base runs on the object, and only a flag with bit 0 set frees the object, last. The order is logged by the test's own free, base destructor and operator delete.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { unsigned long color; Node* parent; Node* left; Node* right; unsigned long value[2]; };
static Node g_header, g_first, g_second;
static unsigned char g_object[0x48];
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
static int g_watch = 0, g_steps = 0;
static struct { char what; const void* on; } g_log[16];
static void Log(char what, const void* on) { if (g_steps < 16) { g_log[g_steps].what = what; g_log[g_steps].on = on; } ++g_steps; }

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Log('m', 0); return 0; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) Log('f', p); }
extern "C" void __fastcall BaseDestructor(void* self) { Log('b', self); }
extern "C" void __cdecl Delete(void* p) { Log('d', p); }
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@BaseDestructor@4")
void operator delete(void* p) { Delete(p); }

extern "C" void* __fastcall Destroy(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Destroy@12=??_GCOpinionReactionMaskDef@@UAEPAXI@Z")

static int Check(int nodes, unsigned int flags)
{
    memset(g_object, 0x5a, sizeof g_object); memset(&g_header, 0, sizeof g_header); memset(&g_first, 0, sizeof g_first); memset(&g_second, 0, sizeof g_second);
    g_header.left = g_header.right = &g_header;
    if (nodes > 0) { g_header.parent = g_header.left = g_header.right = &g_first; g_first.parent = &g_header; g_first.color = 1; }
    if (nodes > 1) { g_first.right = g_header.right = &g_second; g_second.parent = &g_first; }
    *(Node**)(g_object + 0x3c) = &g_header; *(unsigned long*)(g_object + 0x40) = nodes;
    g_steps = 0; g_watch = 1;
    void* result = Destroy(g_object, 0, flags);
    g_watch = 0;
    if (result != g_object) { printf("FAIL result\n"); return 0; }
    int n = 0, first = 0, second = 0;
    for (; n < nodes; ++n) { if (g_log[n].what != 'f') break; if (g_log[n].on == &g_first) ++first; if (g_log[n].on == &g_second) ++second; }
    if (n != nodes || first != (nodes > 0) || second != (nodes > 1)) { printf("FAIL nodes\n"); return 0; }
    if (g_log[n].what != 'f' || g_log[n].on != &g_header) { printf("FAIL header node\n"); return 0; }
    ++n;
    if (g_log[n].what != 'b' || g_log[n].on != g_object) { printf("FAIL base destructor\n"); return 0; }
    ++n;
    if (flags & 1) { if (g_log[n].what != 'd' || g_log[n].on != g_object) { printf("FAIL delete\n"); return 0; } ++n; }
    if (g_steps != n) { printf("FAIL number of steps\n"); return 0; }
    return 1;
}

int main()
{
    for (int nodes = 0; nodes < 3; ++nodes)
        for (unsigned int flags = 0; flags < 4; ++flags)
            if (!Check(nodes, flags)) return 1;
    printf("CEngineSubPrimitiveText_00456cff_TEST PASS\n");
    return 0;
}

// The other functions of the object do not run here; what they call ends the test.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
void* __cdecl operator new(size_t) { NotReached(); return 0; }
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Copy@COpinionReactionMaskDef@@UAEXPBVCDefClassBase@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetSizeofClass@COpinionReactionMaskDef@@UAEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Transfer@COpinionReactionMaskDef@@UAEXAAVCPersistContext@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_NotReached")
