// Behaviour test for 0x0047616E: std::vector<CQuickAccessItemButtonGuiDef>::erase(first, last) -- the tail moves down, what is behind it is destroyed
// Six elements of 0x50 bytes, every range; the place of the first one is returned.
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
#pragma comment(linker, "/alternatename:??$__copy_ptrs@PAVCQuickAccessItemButtonGuiDef@@PAV1@@std@@YIPAVCQuickAccessItemButtonGuiDef@@PAV1@00ABU__false_type@0@@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, void* first, void* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAEPAVCQuickAccessItemButtonGuiDef@@PAV3@0@Z")
struct Element { void** table; long value; char rest[0x48]; }; static Element g_element[7]; static Element* g_vector[3]; static void* g_table[1]; static int g_destroyed, g_at;
static void* __fastcall Delete(Element* self, void*, unsigned int flags) { CHECK(flags == 0 && self == g_element + g_at + g_destroyed); ++g_destroyed; return self; }
class CQuickAccessItemButtonGuiDef; typedef CQuickAccessItemButtonGuiDef* Def;
namespace std {
struct __false_type;
template<class In, class Out> Out __fastcall __copy_ptrs(In first, In last, Out result, const __false_type& tag);
template<> Def __fastcall __copy_ptrs(Def from, Def end, Def to, const __false_type& tag) { Element *first = (Element*)from, *last = (Element*)end, *result = (Element*)to; CHECK(&tag && last == g_element + 6 && g_vector[1] == last); while (first != last) *result++ = *first++; Log("copy"); return (Def)result; }
}
int main()
{
    char* const level = Here();
    g_table[0] = (void*)Delete; for (int from = 0; from <= 6; ++from) for (int to = from; to <= 6; ++to) {
        int i; for (i = 0; i < 7; ++i) { memset(&g_element[i], 0, sizeof(Element)); g_element[i].table = g_table; g_element[i].value = i; } g_vector[0] = g_element; g_vector[1] = g_element + 6; g_vector[2] = g_element + 7; g_destroyed = 0; g_at = 6 - (to - from);
        CHECK((Dirty(), Function(g_vector, 0, g_element + from, g_element + to)) == g_element + from); EXPECT("copy "); CHECK(g_vector[0] == g_element && g_vector[1] == g_element + g_at && g_vector[2] == g_element + 7 && g_destroyed == to - from);
        for (i = 0; i < g_at; ++i) CHECK(g_element[i].value == (i < from ? i : i + to - from));
    }
    CHECK(Here() == level);
    printf(g_fails ? "0047616e_TEST FAIL\n" : "0047616e_TEST PASS\n");
    return g_fails ? 1 : 0;
}
