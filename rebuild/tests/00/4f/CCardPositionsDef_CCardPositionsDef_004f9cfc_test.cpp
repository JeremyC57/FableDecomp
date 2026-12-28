// Behaviour test for CCardPositionsDef::~CCardPositionsDef 0x004F9CFC, linked with the row's object: the positions' block (Offset +0x3C) is freed once if there is one, then the base
// destructor runs once on the same definition. The destructor writes nothing: its class table word stays as it was.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SDef { const void* table; int rest[14]; int* start; int* finish; int* end; };    // CCardPositionsDef, 0x48 bytes: Offset +0x3C
static int g_faults = 0, g_frees = 0, g_bases = 0; static bool g_watch = false; static int g_block[4]; static SDef* g_def; static SDef g_before;
extern "C" void* __cdecl malloc(size_t size)                                             // for the C library itself
{
    static double heap[0x8000]; static size_t used = 0; void* at = heap + used; used += (size + 7) / 8; return used <= 0x8000 ? at : 0;
}
extern "C" void __cdecl free(void* p) { if (!g_watch) return; if (p != g_block || g_bases) ++g_faults; ++g_frees; }
extern "C" void __fastcall DropBase(SDef* self) { if (self != g_def || memcmp(self, &g_before, sizeof g_before)) ++g_faults; ++g_bases; }   // ~CParentDefClassBase
extern "C" void __cdecl NotReached() { printf("FAIL a function of another row is called\n"); exit(1); }
void __cdecl operator delete(void*) { NotReached(); }                                   // only the deleting destructor frees the definition, and nobody calls it
class CCardPositionsDef;                                                                // the three templates that _M_fill_insert of the same object calls
namespace std {
struct __false_type;
template<class T, class V> void __fastcall _Construct(T* at, const V& x);
template<class I, class N, class T> I __fastcall uninitialized_fill_n(I first, N n, const T& x);
template<class I, class O> O __fastcall __copy_backward_ptrs(I first, I last, O result, const __false_type& tag);
template<> void __fastcall _Construct(CCardPositionsDef*, const CCardPositionsDef&) { NotReached(); }
template<> CCardPositionsDef* __fastcall uninitialized_fill_n(CCardPositionsDef* first, unsigned int, const CCardPositionsDef&) { NotReached(); return first; }
template<> CCardPositionsDef* __fastcall __copy_backward_ptrs(CCardPositionsDef* first, CCardPositionsDef*, CCardPositionsDef*, const __false_type&) { NotReached(); return first; }
}
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@DropBase@4")
#pragma comment(linker, "/alternatename:??4?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEAAV01@ABV01@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??4CParentDefClassBase@@QAEAAV0@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CParentDefClassBase@@UAEXAAVCDataInputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CParentDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CCardPositionsDef@@UAEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Copy@CCardPositionsDef@@UAEXPBVCDefClassBase@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Transfer@CCardPositionsDef@@UAEXAAVCPersistContext@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsParentDef@CParentDefClassBase@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UAEPAVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CParentDefClassBase@@UBEPBVCSubDefInfo@CDefClassBase@@ABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CParentDefClassBase@@UAEXABVCCharString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?AddSubDef@CParentDefClassBase@@UAEXABVCCharString@@JJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CParentDefClassBase@@UAEXVCDefString@@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CParentDefClassBase@@UBE?AVCDefString@@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_NotReached")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_NotReached")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:??_GCCardPositionsDef@@UAEPAXI@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@ABV01@@Z=_NotReached")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@ABV0@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEXPAVCCardPositionsDef@@ABV3@ABU__false_type@2@I_N@Z=_NotReached")
extern "C" void __fastcall Destroy(SDef* self);
#pragma comment(linker, "/alternatename:@Destroy@4=??1CCardPositionsDef@@UAE@XZ")

static bool Case(bool block)
{
    SDef def; for (int i = 0; i < 14; ++i) def.rest[i] = 0x1000 + i; def.table = &g_faults;
    def.start = block ? g_block : 0; def.finish = block ? g_block + 2 : 0; def.end = block ? g_block + 4 : 0;
    g_def = &def; g_before = def; g_frees = g_bases = g_faults = 0;
    g_watch = true; Destroy(&def); g_watch = false;
    return g_faults == 0 && g_bases == 1 && g_frees == (block ? 1 : 0);
}
int main()
{
    if (sizeof(SDef) != 0x48 || !Case(true) || !Case(false)) { printf("FAIL frees %d bases %d faults %d\n", g_frees, g_bases, g_faults); return 1; }
    printf("004f9cfc_TEST PASS\n");
    return 0;
}
