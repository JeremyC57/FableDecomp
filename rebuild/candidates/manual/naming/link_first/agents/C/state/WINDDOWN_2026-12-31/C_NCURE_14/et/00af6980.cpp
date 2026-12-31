// Links the row's object: std::__uninitialized_fill_n over pair<EPSCType, CComponentInstance>. n copies of the value into raw memory, each with the class's vtable and one user more for the component; the end of the copies comes back.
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
extern "C" Pair* __fastcall Row(Pair* to, unsigned int n, const Pair* value, const void* tag);
#pragma comment(linker, "/alternatename:@Row@16=??$__uninitialized_fill_n@PAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@std@@IU12@@std@@YIPAU?$pair@W4EPSCType@NParticleEngine@@VCComponentInstance@2@@0@PAU10@IABU10@ABU__false_type@0@@Z")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CComponentInstance@NParticleEngine@@6B@")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
int main()
{
    int n, v, i; char tag = 0;
    for (n = 0; n < 6; ++n) for (v = 0; v < 5; ++v) { Prepare(); CHECK(Row(g_to + 1, n, g_from + v, &tag) == g_to + 1 + n); CHECK(Clean(&g_to[0])); for (i = 0; i < 7; ++i) CHECK(i < n ? Is(g_to[1 + i], v) : Clean(&g_to[1 + i])); CHECK(g_refs[v] == 3 + (v == 2 ? 0 : n)); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00af6980_TEST PASS\n");
    return 0;
}
