// Behaviour test for 0x0057F8A7: std::vector<CHeroMarriageInfo>::_M_allocate_and_copy(n, first, last) -- a block for n marriages with a copy of the range
// The allocator stands at +8.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$__uninitialized_copy@PAVCHeroMarriageInfo@@PAV1@@std@@YIPAVCHeroMarriageInfo@@PAV1@00ABU__false_type@0@@Z=_Unused")
struct Marriage { long value; long rest[5]; };

extern "C" void* __fastcall Function(void* self, void*, unsigned int n, void* first, void* last);
#pragma comment(linker, "/alternatename:@Function@20=??$_M_allocate_and_copy@PAVCHeroMarriageInfo@@@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@IAEPAVCHeroMarriageInfo@@IPAV2@0@Z")
static Marriage* g_vector[4]; static Marriage* g_new; static unsigned int g_n; static Marriage g_from[3];
extern "C" void* __fastcall Allocate(void* self, void*, unsigned int n, const void* hint) { CHECK(self == (char*)g_vector + 8 && n == g_n && !hint); Log("allocate"); return g_new = n ? (Marriage*)malloc(n * 24) : 0; }
#pragma comment(linker, "/alternatename:?allocate@?$allocator@VCHeroMarriageInfo@@@std@@QAEPAVCHeroMarriageInfo@@IPBX@Z=@Allocate@16")
class CHeroMarriageInfo; typedef CHeroMarriageInfo* Info;
namespace std {
struct __false_type;
template<class In, class Out> Out __fastcall __uninitialized_copy(In first, In last, Out result, const __false_type& tag);
template<> Info __fastcall __uninitialized_copy(Info first, Info last, Info result, const __false_type& tag) { CHECK((Marriage*)first == g_from && (Marriage*)last == g_from + 3 && (Marriage*)result == g_new && &tag); Log("copy"); return (Info)((Marriage*)result + 3); }
}
int main()
{
    char* const level = Here();
    for (g_n = 3; g_n < 6; ++g_n) { CHECK((Dirty(), Function(g_vector, 0, g_n, g_from, g_from + 3)) == g_new); EXPECT("allocate copy "); free(g_new); }
    CHECK(Here() == level);
    printf(g_fails ? "0057f8a7_TEST FAIL\n" : "0057f8a7_TEST PASS\n");
    return g_fails ? 1 : 0;
}
