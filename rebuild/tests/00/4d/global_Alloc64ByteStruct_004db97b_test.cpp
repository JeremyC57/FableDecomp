// Behaviour test for 0x004DB97B, the tree base constructor of map<EObjectAugmentationType, CObjectAugmentationParticleSet>, linked with the row's object: one block of 64 bytes for the header node,
// its address in the first word, nothing else written.
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}

static unsigned long g_block[16];
static int g_watch = 0;
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Note("malloc %u; ", (unsigned)size); return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;           // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) Note("free; "); }
void* operator new(size_t) { Note("operator new; "); return 0; }
void operator delete(void*) { Note("operator delete; "); }
extern "C" void* __fastcall Construct(void** self, int, const void* allocator);
#pragma comment(linker, "/alternatename:@Construct@12=??0?$_Rb_tree_base@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@1@@Z")

// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:??_GCDefPointeeBase@@UAEPAXI@Z=_NotReached")
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??1CObjectAugmentationParticleSet@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CDefClassBase@@UAEXAAVCDataInputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CObjectAugmentationsDef@@UAEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Copy@CObjectAugmentationsDef@@UAEXPBVCDefClassBase@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Transfer@CObjectAugmentationsDef@@UAEXAAVCPersistContext@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsParentDef@CDefClassBase@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CDefClassBase@@UAEXABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?AddSubDef@CDefClassBase@@UAEXABVCCharString@@JJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CDefClassBase@@UAEXVCDefString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:??_GCObjectAugmentationsDef@@UAEPAXI@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??0CSubDefClassBase@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NotReached")

int main()
{
    void* tree[3]; char allocator = 0; int i;
    memset(tree, 0x5a, sizeof tree); memset(g_block, 0x77, sizeof g_block);
    g_watch = 1; void* r = Construct(tree, 0, &allocator); g_watch = 0;
    if (r != tree || tree[0] != g_block || tree[1] != (void*)0x5a5a5a5a || tree[2] != (void*)0x5a5a5a5a) { printf("FAIL the tree\n"); return 1; }
    if (strcmp(g_log, "malloc 64; ") != 0) { printf("FAIL calls: %s\n", g_log); return 1; }
    for (i = 0; i < 16; ++i) if (g_block[i] != 0x77777777) { printf("FAIL write to the block\n"); return 1; }
    printf("ALLOC22_004db97b_PASS\n");
    return 0;
}
