// Behaviour test for 0x005790FC: std::uninitialized_fill_n over ExperienceSpendInfo
// It links the row's own object. Expected from the code of Fable.exe: __uninitialized_fill_n does it with the same arguments; its result is returned.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[512];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_object[0x400]; static bool g_on;                                             // the C library frees memory of its own before and after the test
static void Say(const char* what, void* p) { char b[32]; sprintf(b, "%s@%x ", what, (int)((char*)p - g_object)); strcat(g_log, b); }     // what happened, and the place in the object
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* first, unsigned int n, const void* value);
#pragma comment(linker, "/alternatename:@Function@12=??$uninitialized_fill_n@PAUExperienceSpendInfo@CTCInventoryExperience@@IU12@@std@@YIPAUExperienceSpendInfo@CTCInventoryExperience@@PAU12@IABU12@@Z")
static unsigned int g_n; static const void* g_value;
// The name is too long for /alternatename, so the test defines the function itself, as the template of that name.
class CTCInventoryExperience { public: struct ExperienceSpendInfo { long currentSpend, initialSpend, levelUpSpend; }; };
typedef CTCInventoryExperience::ExperienceSpendInfo Info;
namespace std { struct __false_type { }; template<class I, class N, class T> I __fastcall __uninitialized_fill_n(I first, N n, const T& value, const __false_type& tag) { Say("fill", first); g_n = n; g_value = &value; CHECK(&tag != 0); return first + n; } }
template Info* __fastcall std::__uninitialized_fill_n(Info*, unsigned int, const Info&, const std::__false_type&);
int main()
{
    g_on = true;
    for (unsigned int n = 0; n < 9; ++n) { CHECK(Function(g_object, n, g_object + 0x200) == g_object + n * 12); EXPECT("fill@0 "); CHECK(g_n == n && g_value == g_object + 0x200); }
    g_on = false;
    printf(g_fails ? "005790fc_TEST FAIL\n" : "005790fc_TEST PASS\n");
    return g_fails ? 1 : 0;
}
