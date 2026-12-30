// Behaviour test for 0x005BA81B: std::__copy_ptrs(std::pair<EClothingSuitPart, NUISystem::CComponent*>* first, last, result, __false_type) -- std::__copy with the same range
// The third number is 0 and the tag is there.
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
#pragma comment(linker, "/alternatename:??$__copy@PAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@std@@PAU12@H@std@@YIPAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z=_Unused")
extern "C" void* __fastcall Function(void* first, void* last, void* result, const void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__copy_ptrs@PAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@std@@PAU12@@std@@YIPAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@0@PAU10@00ABU__false_type@0@@Z")
static long g_block[3], g_answer;
enum EClothingSuitPart { NO_PART }; namespace NUISystem { class CComponent; } namespace std { template<class A, class B> struct pair; }
namespace std {
struct random_access_iterator_tag;
template<class In, class Out, class Distance> Out __fastcall __copy(In first, In last, Out result, const random_access_iterator_tag& tag, Distance* distance);
template<> std::pair<EClothingSuitPart, NUISystem::CComponent*>* __fastcall __copy(std::pair<EClothingSuitPart, NUISystem::CComponent*>* first, std::pair<EClothingSuitPart, NUISystem::CComponent*>* last, std::pair<EClothingSuitPart, NUISystem::CComponent*>* result, const random_access_iterator_tag& tag, int* distance) { CHECK((long*)first == &g_block[0] && (long*)last == &g_block[1] && (long*)result == &g_block[2] && &tag && !distance); Log("copy"); return (std::pair<EClothingSuitPart, NUISystem::CComponent*>*)&g_answer; }
}
int main()
{
    char* const level = Here();
    Dirty(); CHECK(Function(&g_block[0], &g_block[1], &g_block[2], 0) == &g_answer); EXPECT("copy ");
    CHECK(Here() == level);
    printf(g_fails ? "005ba81b_TEST FAIL\n" : "005ba81b_TEST PASS\n");
    return g_fails ? 1 : 0;
}
