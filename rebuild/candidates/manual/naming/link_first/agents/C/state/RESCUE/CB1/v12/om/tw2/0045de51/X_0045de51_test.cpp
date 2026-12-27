// Behaviour test for 0x0045DE51, COpinionReactionMaskDef::Alloc, linked with the row's object: it asks operator new for 0x48 bytes and returns the block with a constructed
// definition in it, or 0 when there is no block. operator new, the base constructor and malloc are the test's own.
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
extern "C" void* __fastcall BaseConstructor(void* self) { Log('b', self); return self; }
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@XZ=@BaseConstructor@4")
extern "C" char Table;   // the class table that the row's object holds
#pragma comment(linker, "/alternatename:_Table=??_7COpinionReactionMaskDef@@6B@")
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
static const char* CheckObject(const unsigned char* object, const unsigned char* before)
{
    if (*(const char* const*)object != &Table) return "class table";
    if (memcmp(object + 4, before + 4, 0x38) != 0) return "write between the class table and the map";   // the flag at +0x39 is not set
    return CheckEmptyTree(*(Node* const*)(object + 0x3c), *(const unsigned long*)(object + 0x40));
}

static unsigned char g_object[0x50];
static size_t g_asked = 0;
static void* g_answer = 0;
void* __cdecl operator new(size_t size) { Log('n', 0); g_asked = size; return g_answer; }

extern "C" void* __fastcall Create();
#pragma comment(linker, "/alternatename:@Create@0=?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ")

int main()
{
    static unsigned char before[0x50];
    memset(g_block, 0x5a, sizeof g_block); memcpy(g_before, g_block, sizeof g_block);
    memset(g_object, 0xa5, sizeof g_object); memcpy(before, g_object, sizeof g_object);
    g_watch = 1;
    void* none = Create();
    g_watch = 0;
    if (none != 0 || g_steps != 1 || g_asked != 0x48) return Fail("no block");
    g_answer = g_object; g_steps = 0; g_asked = 0; g_watch = 1;
    void* made = Create();
    g_watch = 0;
    if (made != g_object) return Fail("result");
    if (g_asked != 0x48) return Fail("size of the object");
    if (g_steps != 3 || g_log[0].what != 'n' || g_log[1].what != 'b' || g_log[2].what != 'm') return Fail("order of the calls");
    if (g_log[1].on != g_object) return Fail("object of the base constructor");
    const char* wrong = CheckObject(g_object, before);
    if (wrong) return Fail(wrong);
    if (memcmp(g_object + 0x48, before + 0x48, 8) != 0) return Fail("write behind the object");
    printf("0045de51_TEST PASS\n");
    return 0;
}

// The other functions of the object do not run here; what they call ends the test.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
void __cdecl operator delete(void*) { NotReached(); }   // defined here: the library has one too, so /alternatename would not be taken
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
