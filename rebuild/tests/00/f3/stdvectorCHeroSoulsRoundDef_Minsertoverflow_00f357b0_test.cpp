// Links the row's object: std::vector<CHeroSoulsRoundDef>::_M_insert_overflow, the vector of the hero soul rounds. The new block has room for size + max(size, n) elements of 0x38 bytes: the ones before the
// place, n copies of the value, the ones behind it (none at the end of the vector). One copy is made in line (base, class table, number, vector), all others by _Construct. Then the old elements end through their tables
// and the old block goes. What it calls is bound here.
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
struct E { void** Table; long Base[9]; long Number; long Vector[3]; };
struct Vec { E *first, *last, *end; };
extern "C" void* const OwnTable[];                                                     // in the row's object
static int g_made = 0, g_expanded = 0, g_gone = 0; static E* g_next = 0; static const E* g_part = 0; static const E* g_old = 0;
static void* __fastcall Gone(E* self, int, unsigned int flags) { CHECK(flags == 0 && self == g_old + g_gone); ++g_gone; self->Number = -1; return self; }
static void __fastcall Wrong(void*, int, unsigned int) { CHECK(!"table entry"); }
static void* g_table[4] = { (void*)Gone, (void*)Wrong, (void*)Wrong, (void*)Wrong };
static void Same(E* to, const E* from) { int i; for (i = 0; i < 9; ++i) to->Base[i] = from->Base[i]; }
static void __fastcall Construct(E* to, const E* from) { CHECK(g_gone == 0 && g_part == 0 && (g_next == 0 || to == g_next)); *to = *from; g_next = to + 1; ++g_made; }
class CHeroSoulsRoundDef; namespace std { template<class T, class U> void __fastcall _Construct(T*, const U&); template<> void __fastcall _Construct(CHeroSoulsRoundDef* to, const CHeroSoulsRoundDef& from) { Construct((E*)to, (const E*)&from); } }
extern "C" void* __fastcall BaseCopy(E* to, int, const E* from) { CHECK(g_gone == 0 && g_part == 0 && (g_next == 0 || to == g_next)); Same(to, from); g_part = from; g_next = to; return to; }
extern "C" void* __fastcall VectorCopy(long* to, int, const long* from) { int i; CHECK(g_part != 0 && to == g_next->Vector && from == g_part->Vector); for (i = 0; i < 3; ++i) to[i] = from[i]; ++g_expanded; ++g_next; g_part = 0; return to; }
extern "C" void __fastcall Row(Vec* self, int, E* place, const E* value, const void* tag, unsigned int n, int at_end);
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@IAEXPAVCHeroSoulsRoundDef@@ABV3@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CHeroSoulsRoundDef@@6B@")
#pragma comment(linker, "/alternatename:??0CDefClassBase@@QAE@ABV0@@Z=@BaseCopy@12")
#pragma comment(linker, "/alternatename:??0?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@QAE@ABV01@@Z=@VectorCopy@12")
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
#pragma comment(linker, "/alternatename:?PostTransfer@CDefClassBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsParentDef@CDefClassBase@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?RemoveSubDef@CDefClassBase@@UAEXABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?AddSubDef@CDefClassBase@@UAEXABVCCharString@@JJ@Z=_Never")
#pragma comment(linker, "/alternatename:?SetInstantiationName@CDefClassBase@@UAEXVCDefString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?UnloadResource@CDefClassBase@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetSizeofClass@CHeroSoulsRoundDef@@UAEKXZ=_Never")
#pragma comment(linker, "/alternatename:?Copy@CHeroSoulsRoundDef@@UAEXPBVCDefClassBase@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Transfer@CHeroSoulsRoundDef@@UAEXAAVCPersistContext@@@Z=_Never")
static void Fill(E* p, int seed) { int i; p->Table = g_table; for (i = 0; i < 9; ++i) p->Base[i] = seed * 100 + i; p->Number = seed * 100 + 50; for (i = 0; i < 3; ++i) p->Vector[i] = seed * 100 + 60 + i; }
static bool Is(const E* p, int seed, bool expanded) { E want; Fill(&want, seed); if (expanded) want.Table = (void**)OwnTable; return std::memcmp(p, &want, sizeof(E)) == 0; }
int main()
{
    int n, at, add, end, i; char tag = 0; CHECK(sizeof(E) == 0x38);
    for (n = 0; n <= 5; ++n) for (at = 0; at <= n; ++at) for (add = 0; add < 8; ++add) for (end = 0; end < 2; ++end) {
        NewHeap(); Vec v; E x; v.first = n ? (E*)malloc(n * sizeof(E)) : 0; v.last = v.end = v.first + n; for (i = 0; i < n; ++i) Fill(v.first + i, i + 1); Fill(&x, 9);
        E* before = v.first; g_old = v.first; g_made = g_expanded = g_gone = 0; g_next = 0; g_part = 0; int behind = end ? 0 : n - at, all = at + add + behind, room = n + (n > add ? n : add);
        Row(&v, 0, v.first + at, &x, &tag, add, end ? 0x7A00 + end : 0x7A00);
        CHECK(v.last - v.first == all && v.end - v.first == room && SizeOf(v.first) == room * sizeof(E)); CHECK(g_made + g_expanded == all && g_expanded == (add == 1) && g_gone == n && g_part == 0);
        for (i = 0; i < all; ++i) CHECK(Is(v.first + i, i < at ? i + 1 : i < at + add ? 9 : i - add + 1, add == 1 && i == at));
        CHECK(Is(&x, 9, false) && g_wrong == 0 && Live() == (room != 0) && (before == 0 || SizeOf(before) == 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f357b0_TEST PASS\n");
    return 0;
}
