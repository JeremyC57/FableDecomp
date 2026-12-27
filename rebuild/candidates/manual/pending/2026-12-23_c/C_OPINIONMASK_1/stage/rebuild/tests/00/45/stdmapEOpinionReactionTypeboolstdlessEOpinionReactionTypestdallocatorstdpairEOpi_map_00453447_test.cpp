// Behaviour test for 0x00453447, the constructor of map<EOpinionReactionType, bool>, linked with the row's object: an empty tree with one header node and the count 0.
// malloc and free are the test's own, so the number and the size of the allocations are seen.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { unsigned long color; Node* parent; Node* left; Node* right; };   // _Rb_tree_node_base; color is the first byte only
static unsigned long g_block[32], g_before[32];
static unsigned long g_pool[0x4000];
static size_t g_used = 0, g_size = 0;
static int g_watch = 0, g_steps = 0;
static struct { char what; const void* on; } g_log[16];
static void Log(char what, const void* on) { if (g_steps < 16) { g_log[g_steps].what = what; g_log[g_steps].on = on; } ++g_steps; }

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Log('m', 0); g_size = size; return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) Log('f', p); }
static int Fail(const char* what) { printf("FAIL %s\n", what); return 1; }
static const char* CheckEmptyTree(Node* header, unsigned long count)
{
    if (g_size != 0x18) return "size of the node";
    if (header != (Node*)g_block) return "header";
    if (count != 0) return "count";
    if (*(unsigned char*)header != 0) return "the header is not red";
    if (header->parent != 0 || header->left != header || header->right != header) return "links of the empty tree";
    if (memcmp(g_block + 4, g_before + 4, sizeof g_before - 16) != 0) return "write behind the links";
    return 0;
}

extern "C" void* __fastcall Construct(void* self);
#pragma comment(linker, "/alternatename:@Construct@4=??0?$map@W4EOpinionReactionType@@_NU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAE@XZ")

int main()
{
    unsigned long map[4] = { 0x11111111, 0x22222222, 0x33333333, 0x44444444 };
    memset(g_block, 0x5a, sizeof g_block); memcpy(g_before, g_block, sizeof g_block);
    g_watch = 1;
    void* result = Construct(map);
    g_watch = 0;
    if (result != map) return Fail("result");
    if (g_steps != 1 || g_log[0].what != 'm') return Fail("number of allocations");
    const char* wrong = CheckEmptyTree((Node*)map[0], map[1]);
    if (wrong) return Fail(wrong);
    if ((map[2] & 0xffffff00) != 0x33333300 || map[3] != 0x44444444) return Fail("write behind the count");
    printf("00453447_TEST PASS\n");
    return 0;
}

// The other functions of the object do not run here; what they call ends the test.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
void __cdecl operator delete(void*) { NotReached(); }   // defined here: the library has one too, so /alternatename would not be taken
void* __cdecl operator new(size_t) { NotReached(); return 0; }
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=_NotReached")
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
