// Links the row's object: std::vector<CFireHeartPatternDef>::_M_insert_overflow. The new block has room for size + max(size, n) elements of 0x34 bytes: the ones before the place, n copies of the value, the ones behind
// it (none at the end of the vector); the old elements are ended by their first table entry and their block is freed. _Construct and the two copy constructors are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Element { void* const* Table; unsigned long Id; unsigned long Rest[11]; };
struct Vector { Element *first, *last, *end; };
extern "C" void* const OwnTable[];                                                     // in the row's object
static int g_living = 0, g_bools = 0; static void* __fastcall End(Element* self, int, unsigned int flags) { CHECK(flags == 0); --g_living; self->Id = 0; return self; }
static void* const g_table[1] = { (void*)End };
extern "C" void __fastcall Construct(Element* at, const Element* value) { if (!at) return; ++g_living; *at = *value; at->Rest[10] = 1; }
extern "C" void* __fastcall BaseCopy(Element* self, int, const Element* from) { ++g_living; self->Id = from->Id; self->Rest[10] = 2; return self; }
extern "C" void* __fastcall BoolsCopy(unsigned long* self, int, const unsigned long* from) { ++g_bools; CHECK(from[0] == 0x4242); self[0] = from[0]; return self; }
extern "C" void __fastcall Row(Vector* self, int, Element* place, const Element* value, const void* tag, unsigned int n, int at_end);
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeartPatternDef@@@std@@@std@@IAEXPAVCFireHeartPatternDef@@ABV3@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CFireHeartPatternDef@@6B@")
#pragma comment(linker, "/alternatename:?_Construct@std@@YIXPAVCFireHeartPatternDef@@ABV2@@Z=@Construct@8")
#pragma comment(linker, "/alternatename:??0CDefClassBase@@QAE@ABV0@@Z=@BaseCopy@12")
#pragma comment(linker, "/alternatename:??0?$vector@_NV?$allocator@_N@std@@@std@@QAE@ABV01@@Z=@BoolsCopy@12")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Never")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?UnloadResource@CResource@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Never")
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfoMap@CDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ=_Never")
#pragma comment(linker, "/alternatename:?Validate@CDefClassBase@@UBEXABVCValidateDefinitionInitBase@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InternalLoadBinary@CDefClassBase@@UAEXAAVCDataInputStream@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InternalSaveBinary@CDefClassBase@@UAEXAAVCDataOutputStream@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CFireHeartPatternDef@@UAEKXZ=_Never")
#pragma comment(linker, "/alternatename:?Copy@CFireHeartPatternDef@@UAEXPBVCDefClassBase@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Transfer@CFireHeartPatternDef@@UAEXAAVCPersistContext@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsParentDef@CDefClassBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CDefClassBase@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?AddSubDef@CDefClassBase@@UAEXABVCCharString@@JJ@Z=_Never")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CDefClassBase@@UAEXVCDefString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:??1CFireHeartPatternDef@@UAE@XZ=_Never")
static Element Make(int id) { Element e; std::memset(&e, 0, sizeof(e)); e.Table = g_table; e.Id = 1000 + id; e.Rest[8] = 0x4242; return e; }                       // Rest[8]: the vector at +0x28
int main()
{
    int n, at, add, end, i;
    for (n = 0; n <= 5; ++n) for (at = 0; at <= n; ++at) for (add = 1; add < 8; ++add) for (end = 0; end < 2; ++end) {
        if (end && at != n) continue;
        NewHeap(); Vector v; v.first = (Element*)malloc((n + 1) * sizeof(Element)); v.last = v.first + n; v.end = v.last + 1; Vector was = v; for (i = 0; i < n; ++i) v.first[i] = Make(i);
        Element x = Make(50); char tag = 0; g_living = n; g_bools = 0; Row(&v, 0, v.first + at, &x, &tag, add, 0x7A00 + end);
        CHECK(v.last - v.first == n + add && v.end - v.first == n + (n > add ? n : add) && SizeOf(v.first) == (size_t)((char*)v.end - (char*)v.first));
        for (i = 0; i < n + add; ++i) { bool made = add == 1 && i == at; CHECK(v.first[i].Id == 1000u + (i < at ? i : i < at + add ? 50 : i - add) && v.first[i].Table == (made ? OwnTable : g_table) && v.first[i].Rest[10] == (made ? 2u : 1u) && v.first[i].Rest[8] == 0x4242); }
        CHECK(g_living == n + add && g_bools == (add == 1) && Live() == 1 && g_wrong == 0 && SizeOf(was.first) == 0 && x.Id == 1050);
    }
    NewHeap(); { Vector v; v.first = (Element*)malloc(3 * sizeof(Element)); v.last = v.end = v.first + 3; for (i = 0; i < 3; ++i) v.first[i] = Make(i); Element x = Make(50); char tag = 0; Row(&v, 0, v.first + 1, &x, &tag, 1, 1); CHECK(v.last - v.first == 2 && v.first[1].Id == 1050); }
    NewHeap(); { Vector v = { 0, 0, 0 }; Element x = Make(50); char tag = 0; Row(&v, 0, 0, &x, &tag, 0, 0); CHECK(v.first == 0 && v.last == 0 && v.end == 0 && Live() == 0); }                                  // nothing to make: no block
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f34160_TEST PASS\n");
    return 0;
}
