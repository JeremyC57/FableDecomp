// Links the row's object: std::__uninitialized_copy over pair<EPSCType, CComponentInstance>. The elements of [first, last) are copied in order into raw memory, each with the class's vtable and one user more for its component; the end
// of the copies comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Component { const void* Table; void* Object; long* Refs; unsigned char Active, Rest[3]; };
extern "C" void* const OwnTable[];                                                     // in the row's object
struct Pair { long Type; Component Value; long Last; };                                // 0x18 bytes
static Pair g_from[5], g_to[8]; static long g_refs[5];
static void Prepare() { int i; std::memset(g_to, 0x5A, sizeof(g_to)); for (i = 0; i < 5; ++i) { g_refs[i] = 3; g_from[i].Type = 10 + i; g_from[i].Value.Table = 0; g_from[i].Value.Object = &g_from[i]; g_from[i].Value.Refs = i == 2 ? 0 : &g_refs[i]; g_from[i].Value.Active = (unsigned char)(i & 1); g_from[i].Last = 20 + i; } }
static bool Is(const Pair& p, int i) { return p.Type == 10 + i && p.Value.Table == OwnTable && p.Value.Object == &g_from[i] && p.Value.Refs == (i == 2 ? 0 : &g_refs[i]) && p.Value.Active == (i & 1) && p.Last == 20 + i; }
static bool Clean(const Pair* p) { int i; for (i = 0; i < (int)sizeof(Pair); ++i) if (((const unsigned char*)p)[i] != 0x5A) return false; return true; }
extern "C" Pair* __fastcall Row(const Pair* first, const Pair* last, Pair* to, const void* tag);
#pragma comment(linker, "/alternatename:@Row@16=??$__uninitialized_copy@PAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@std@@PAU12@@std@@YIPAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@0@PAU10@00ABU__false_type@0@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CComponentInstance@NParticleEngine@@6B@")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
int main()
{
    int a, b, i; char tag = 0;
    for (a = 0; a <= 5; ++a) for (b = a; b <= 5; ++b) { Prepare(); CHECK(Row(g_from + a, g_from + b, g_to + 1, &tag) == g_to + 1 + b - a); CHECK(Clean(&g_to[0])); for (i = 0; i < 7; ++i) CHECK(i < b - a ? Is(g_to[1 + i], a + i) : Clean(&g_to[1 + i])); for (i = 0; i < 5; ++i) CHECK(g_refs[i] == 3 + (i >= a && i < b && i != 2)); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00af6920_TEST PASS\n");
    return 0;
}
