// Links the row's object: CTCFadeOutAndIn::UpdateFadingThings. The dead things leave FadingThings (+0x18; __find_if, remove_copy_if and erase, bound here), then
// AddCarriedThingsOfThingToFadeList (bound here) gets the thing of the component and every thing of a copy of the list; the copy is destroyed.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
class CBaseObject; class CThing;
struct Vec { char *first, *last, *end; };
template <class T> class CIntelligentPointer { public: void** Table; void* Item; };
typedef CIntelligentPointer<CThing> TPointer;
class CIsThingDead { char none; };
namespace std {
struct random_access_iterator_tag { };
template <class T, class U> void __fastcall _Construct(T* at, const U& value);
template <class I, class P> I __fastcall __find_if(I first, I last, P test, const random_access_iterator_tag& tag);
template <class I, class O, class P> O __fastcall remove_copy_if(I first, I last, O result, P test);
}
extern "C" void __fastcall Row(void* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?UpdateFadingThings@CTCFadeOutAndIn@@AAEXXZ")
#pragma comment(linker, "/alternatename:?erase@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThing@@@@PAV3@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?AddCarriedThingsOfThingToFadeList@CTCFadeOutAndIn@@AAEXABVCThing@@@Z=@Add@12")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
static unsigned char g_self[0x40]; static Vec& g_list = *(Vec*)(g_self + 0x18); static char g_log[64]; static int g_logs = 0, g_deleted = 0; static void* g_table[2]; static void* g_added[16]; static int g_adds = 0;
static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; }
static void* Thing(int i) { return (void*)(0x1000 + i); }             // an odd number is a dead thing
static bool Dead(const TPointer& p) { return ((unsigned long)p.Item & 1) != 0; }
static void* __fastcall DeletePointer(TPointer* self, int, unsigned int flags) { CHECK(flags == 0 && self->Table == g_table && ((char*)self < g_list.first || (char*)self >= g_list.end)); ++g_deleted; return self; }
template <> void __fastcall std::_Construct(TPointer* at, const TPointer& value) { at->Table = g_table; at->Item = value.Item; }
template <> TPointer* __fastcall std::__find_if(TPointer* first, TPointer* last, CIsThingDead, const random_access_iterator_tag&) { CHECK((char*)first == g_list.first && (char*)last == g_list.last); Log('F'); while (first != last && !Dead(*first)) ++first; return first; }
template <> TPointer* __fastcall std::remove_copy_if(TPointer* first, TPointer* last, TPointer* result, CIsThingDead)
{ CHECK(first == result + 1 && Dead(*result) && (char*)last == g_list.last); Log('R'); for (; first != last; ++first) if (!Dead(*first)) { result->Item = first->Item; ++result; } return result; }
extern "C" TPointer* __fastcall Erase(Vec* self, int, TPointer* first, TPointer* last) { CHECK(self == &g_list && (char*)last == g_list.last); Log('E'); g_list.last = (char*)first; return first; }
extern "C" void* __fastcall GetItem(const TPointer* self, int) { return self->Item; }
extern "C" void __fastcall Add(void* self, int, void* thing) { CHECK(self == g_self); g_added[g_adds++] = thing; }
int main()
{
    int n, bits, i, before = Live(); g_table[0] = (void*)DeletePointer; g_table[1] = 0;
    for (n = 0; n <= 5; ++n) for (bits = 0; bits < (1 << n); ++bits) {
        TPointer items[8]; int kept = 0; bool any = bits != 0; unsigned char was[0x40]; std::memset(g_self, 0x5A, sizeof(g_self)); std::memset(items, 0, sizeof(items));
        for (i = 0; i < n; ++i) { items[i].Table = g_table; items[i].Item = Thing(16 * i + (bits >> i & 1)); }
        *(void**)(g_self + 4) = Thing(500); g_list.first = (char*)items; g_list.last = (char*)(items + n); g_list.end = (char*)(items + 7); std::memcpy(was, g_self, sizeof(was)); g_logs = g_deleted = g_adds = 0; g_log[0] = 0;
        Row(g_self, 0);
        CHECK(std::strcmp(g_log, n == 0 ? "" : any ? "FRE" : "FE") == 0); CHECK(g_adds >= 1 && g_added[0] == Thing(500));
        for (i = 0; i < n; ++i) if (!(bits >> i & 1)) { ++kept; CHECK(kept < g_adds && g_added[kept] == Thing(16 * i)); }
        CHECK(g_adds == kept + 1 && g_deleted == kept && Live() == before && g_wrong == 0); *(char**)(was + 0x1C) = (char*)(items + kept); CHECK(std::memcmp(was, g_self, sizeof(was)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006c3e80_TEST PASS\n");
    return 0;
}
