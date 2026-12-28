// Behaviour test for 0x005B157D: deleting destructor of pair<CComponent* const, pair<CWideString, long> >
// It links the row's own object. Expected from the code of Fable.exe: the text at +4 is destroyed, then the object is deleted if bit 0 of the flags is set; the object comes back.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256]; static int g_object[8];
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CWideString { public: ~CWideString(); int Data; };
CWideString::~CWideString() { CHECK((int*)this == g_object + 1 + 1); strcat(g_log, "text "); }
static bool g_on;
void __cdecl operator delete(void* p) { if (!g_on) return; CHECK(p == g_object + 1); strcat(g_log, "delete "); }
extern "C" void __cdecl free(void*) { CHECK(!g_on); }                               // _M_erase of the same object uses it, this function does not
extern "C" void* __fastcall Function(void* object, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_G?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAEPAXI@Z")
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xFFFFFFFE, 0x101 };
    for (int f = 0; f < 6; ++f)
    {
        for (int i = 0; i < 8; ++i) g_object[i] = 0x1000 + i; g_log[0] = 0; g_on = true;
        void* back = Function(g_object + 1, 0, flags[f]); g_on = false;
        CHECK(back == g_object + 1); CHECK(!strcmp(g_log, flags[f] & 1 ? "text delete " : "text "));
        for (int i = 0; i < 8; ++i) CHECK(g_object[i] == 0x1000 + i);
    }
    printf(g_fails ? "005b157d_TEST FAIL\n" : "PASS_005b157d\n");
    return g_fails ? 1 : 0;
}
