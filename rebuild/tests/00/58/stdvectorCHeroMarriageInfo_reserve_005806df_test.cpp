// Behaviour test for 0x005806DF: std::vector<CHeroMarriageInfo>::reserve(n) -- room for n marriages; the old block is copied and freed
// Smaller and equal numbers change nothing; an empty vector only gets a block. Blocks of 8 MB: the memory of the process ends if one of them is not given back.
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
#pragma comment(linker, "/alternatename:??$_M_allocate_and_copy@PAVCHeroMarriageInfo@@@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@IAEPAVCHeroMarriageInfo@@IPAV2@0@Z=_Unused")
struct Marriage { long value; long rest[5]; };

extern "C" void __fastcall Function(void* self, void*, unsigned int n);
#pragma comment(linker, "/alternatename:@Function@12=?reserve@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXI@Z")
static Marriage* g_vector[4]; static Marriage* g_new; static unsigned int g_n;
extern "C" void* __fastcall Allocate(void* self, void*, unsigned int n, const void* hint) { CHECK(self == (char*)g_vector + 8 && n == g_n && !hint); Log("allocate"); return g_new = n ? (Marriage*)malloc(n * 24) : 0; }
#pragma comment(linker, "/alternatename:?allocate@?$allocator@VCHeroMarriageInfo@@@std@@QAEPAVCHeroMarriageInfo@@IPBX@Z=@Allocate@16")
static void* AllocateAndCopy(void* self, void*, unsigned int n, void* first, void* last) { CHECK(self == g_vector && n == g_n && first == g_vector[0] && last == g_vector[1]); Log("copy"); return g_new = (Marriage*)malloc(n * 24); }
class CHeroMarriageInfo; typedef CHeroMarriageInfo* Info;
namespace std {
template<class T> class allocator;
template<class T, class A> class vector { protected: template<class In> T* _M_allocate_and_copy(unsigned int n, In first, In last); };
template<> template<> Info vector<CHeroMarriageInfo, allocator<CHeroMarriageInfo> >::_M_allocate_and_copy<Info>(unsigned int n, Info first, Info last) { return (Info)AllocateAndCopy(this, 0, n, first, last); }
}
int main()
{
    char* const level = Here();
    int size, room; for (room = 0; room < 5; ++room) for (size = 0; size <= room; ++size) for (g_n = 0; g_n < 9; ++g_n) {
        Marriage* old = room ? (Marriage*)malloc(room * 24) : 0; g_vector[0] = old; g_vector[1] = old + size; g_vector[2] = old + room; g_vector[3] = (Marriage*)0x5A5A5A5A; const bool more = g_n > (unsigned int)room; (Dirty(), Function(g_vector, 0, g_n));
        EXPECT(!more ? "" : old ? "copy " : "allocate "); Marriage* now = more ? g_new : old; CHECK(g_vector[0] == now && g_vector[1] == now + size && g_vector[2] == now + (more ? (int)g_n : room) && g_vector[3] == (Marriage*)0x5A5A5A5A); free(now); }
    for (int i = 0; i < 600 && !g_fails; ++i) { g_n = 2; g_vector[0] = (Marriage*)malloc(0x800000); if (!g_vector[0]) { CHECK(!"no memory"); break; } g_vector[1] = g_vector[2] = g_vector[0] + 1; (Dirty(), Function(g_vector, 0, 2)); g_log[0] = 0; free(g_vector[0]); }
    CHECK(Here() == level);
    printf(g_fails ? "005806df_TEST FAIL\n" : "005806df_TEST PASS\n");
    return g_fails ? 1 : 0;
}
