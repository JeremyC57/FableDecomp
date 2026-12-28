// Behaviour test for 0x004F9DF8, vector<CCardPositionsDef>::_M_fill_insert(position, n, x), linked with the row's object: n copies of x at the position. With room the elements
// behind the position move up: the last ones into new memory, the others by assignment; x is copied first, so it may be an element that moves. Without room the growing function gets
// the arguments. Each definition and each Offset block that is made for the copy of x is given back exactly once. ~CCardPositionsDef is the object's own.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ROOM = 12 };
class CCardPositionsDef;
namespace std {
struct __false_type;
template<class T, class V> void __fastcall _Construct(T* at, const V& x);
template<class I, class N, class T> I __fastcall uninitialized_fill_n(I first, N n, const T& x);
template<class I, class O> O __fastcall __copy_backward_ptrs(I first, I last, O result, const __false_type& tag);
}
struct SOffset { int* start; int* finish; int* end; };                               // vector<C2DVector>
struct SDef { const void* table; int key; int rest[13]; SOffset offset; };           // CCardPositionsDef, 0x48 bytes: Offset +0x3C
struct SVector { SDef* start; SDef* finish; SDef* end; };

static int g_faults = 0, g_bases = 0, g_grown = 0;
static bool g_watch = false;
static int g_block[256][2]; static char g_live[256]; static int g_made = 0;          // the Offset blocks: 0 not made, 1 live, 2 given back
extern "C" void* __cdecl malloc(size_t size)                                         // for the C library itself
{
    static double heap[0x8000]; static size_t used = 0; void* at = heap + used; used += (size + 7) / 8; return used <= 0x8000 ? at : 0;
}
extern "C" void __cdecl free(void* p)
{
    if (!g_watch) return;
    int i = 0; while (i < g_made && p != g_block[i]) ++i;
    if (i == g_made || g_live[i] != 1) ++g_faults; else g_live[i] = 2;
}
static void MakeOffset(SOffset* o, int value)
{
    if (g_made == 256) { ++g_faults; return; }
    g_live[g_made] = 1; g_block[g_made][0] = value; g_block[g_made][1] = ~value; o->start = g_block[g_made++]; o->finish = o->end = o->start + 2;
}
static int LiveBlocks() { int n = 0; for (int i = 0; i < g_made; ++i) n += g_live[i] == 1; return n; }
static const int g_baseTable = 0;

extern "C" SDef* __fastcall CopyBase(SDef* self, int, const SDef* x) { self->table = &g_baseTable; self->key = x->key; ++g_bases; return self; }   // CParentDefClassBase copy constructor
extern "C" SDef* __fastcall AssignBase(SDef* self, int, const SDef* x) { self->key = x->key; return self; }
extern "C" void __fastcall DropBase(SDef* self) { if (self->key < 0) ++g_faults; self->key = -1; --g_bases; }
extern "C" SOffset* __fastcall CopyOffset(SOffset* self, int, const SOffset* x) { MakeOffset(self, x->start[0]); return self; }
extern "C" SOffset* __fastcall AssignOffset(SOffset* self, int, const SOffset* x) { self->start[0] = x->start[0]; self->start[1] = x->start[1]; return self; }
static void New(SDef* at, const SDef* x) { if (at->key != 0) ++g_faults; CopyBase(at, 0, x); at->table = x->table; CopyOffset(&at->offset, 0, &x->offset); }
static SDef* CopyBackward(SDef* first, SDef* last, SDef* result, const char* tag)
{
    if (*tag != 0) ++g_faults;
    while (last != first) { --last; --result; AssignBase(result, 0, last); AssignOffset(&result->offset, 0, &last->offset); }
    return result;
}
namespace std {
template<> void __fastcall _Construct(CCardPositionsDef* at, const CCardPositionsDef& x) { New((SDef*)at, (const SDef*)&x); }
template<> CCardPositionsDef* __fastcall uninitialized_fill_n(CCardPositionsDef* first, unsigned int n, const CCardPositionsDef& x)
{
    SDef* at = (SDef*)first; for (; n; --n, ++at) New(at, (const SDef*)&x); return (CCardPositionsDef*)at;
}
template<> CCardPositionsDef* __fastcall __copy_backward_ptrs(CCardPositionsDef* first, CCardPositionsDef* last, CCardPositionsDef* result, const __false_type& tag)
{
    return (CCardPositionsDef*)CopyBackward((SDef*)first, (SDef*)last, (SDef*)result, (const char*)&tag);
}
}
static SVector* g_growVector; static SDef* g_growPosition; static const SDef* g_growX; static unsigned int g_growN;
extern "C" void __fastcall Grow(SVector* self, int, SDef* position, const SDef* x, const char* tag, unsigned int n, bool atEnd)   // _M_insert_overflow
{
    if (*tag != 0 || atEnd) ++g_faults;
    ++g_grown; g_growVector = self; g_growPosition = position; g_growX = x; g_growN = n;
}
extern "C" void __cdecl NotReached() { printf("FAIL a function of another row is called\n"); exit(1); }
void __cdecl operator delete(void*) { NotReached(); }                                       // only the deleting destructor frees, and nobody calls it
#pragma comment(linker, "/alternatename:??4?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEAAV01@ABV01@@Z=@AssignOffset@12")
#pragma comment(linker, "/alternatename:??4CParentDefClassBase@@QAEAAV0@ABV0@@Z=@AssignBase@12")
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
#pragma comment(linker, "/alternatename:??0?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@ABV01@@Z=@CopyOffset@12")
#pragma comment(linker, "/alternatename:??0CParentDefClassBase@@QAE@ABV0@@Z=@CopyBase@12")
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@DropBase@4")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEXPAVCCardPositionsDef@@ABV3@ABU__false_type@2@I_N@Z=@Grow@28")
extern "C" void __fastcall Insert(SVector* self, int, SDef* position, unsigned int n, const SDef* x);
#pragma comment(linker, "/alternatename:@Insert@20=?_M_fill_insert@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEXPAVCCardPositionsDef@@IABV3@@Z")

static SDef g_memory[ROOM + 1];
extern "C" const int ClassTable;                                                      // the class table of CCardPositionsDef in the row's object
#pragma comment(linker, "/alternatename:_ClassTable=??_7CCardPositionsDef@@6B@")
static int Fail(const char* what, int i) { printf("FAIL %s %d\n", what, i); return 1; }

// size elements with the keys 1, 2, .. and room for ROOM; n copies of a value at place; from: -1 the value stands outside (key 50), else it is the element of that number
static int Case(int size, int place, unsigned int n, int from)
{
    memset(g_memory, 0, sizeof g_memory); g_watch = false; g_made = g_bases = g_faults = g_grown = 0; memset(g_live, 0, sizeof g_live);
    SDef value; memset(&value, 0, sizeof value); value.table = &ClassTable; value.key = 50; MakeOffset(&value.offset, 5000); g_bases = 1;
    for (int i = 0; i < size; ++i) { SDef* d = g_memory + i; d->table = &ClassTable; d->key = i + 1; MakeOffset(&d->offset, 100 * (i + 1)); ++g_bases; }
    SVector v = { g_memory, g_memory + size, g_memory + ROOM };
    const SDef* x = from < 0 ? &value : g_memory + from; int key = x->key;
    g_watch = true; Insert(&v, 0, g_memory + place, n, x); g_watch = false;
    if (g_faults) return Fail("a block or a definition is used wrongly", g_faults);
    bool grows = size + (int)n > ROOM; int now = grows ? size : size + (int)n;
    if (g_grown != (grows ? 1 : 0)) return Fail("calls of the growing function", g_grown);
    if (grows && (g_growVector != &v || g_growPosition != g_memory + place || g_growX != x || g_growN != n)) return Fail("arguments of the growing function", g_growN);
    if (v.start != g_memory || v.finish != g_memory + now || v.end != g_memory + ROOM) return Fail("the vector", v.finish - v.start);
    for (int k = 0; k < now; ++k)
    {
        int want = grows || k < place ? k + 1 : k < place + (int)n ? key : k + 1 - (int)n; const SDef& d = g_memory[k];
        int block = want == 50 ? 5000 : 100 * want;
        if (d.key != want || d.table != &ClassTable || d.offset.start[0] != block || d.offset.start[1] != ~block) return Fail("element", k);
        for (int m = 0; m < k; ++m) if (g_memory[m].offset.start == d.offset.start) return Fail("two elements with one block", k);
    }
    if (g_bases != now + 1 || LiveBlocks() != now + 1) return Fail("definitions or blocks that stay", g_bases);
    for (int r = now; r <= ROOM; ++r) if (g_memory[r].key || g_memory[r].table || g_memory[r].offset.start) return Fail("write behind the elements", r);
    if (value.key != 50 || value.offset.start[0] != 5000) return Fail("the value", value.key);
    return 0;
}

int main()
{
    int count = 0;
    for (int size = 0; size <= 7; ++size) for (int place = 0; place <= size; ++place) for (int n = 0; n <= ROOM - size + 1; ++n) for (int from = -1; from < size; ++from)
    {
        if (Case(size, place, (unsigned int)n, from)) { printf("size %d place %d n %d from %d\n", size, place, n, from); return 1; }
        ++count;
    }
    if (count < 1000) return Fail("cases", count);
    printf("004f9df8_TEST PASS\n");
    return 0;
}
