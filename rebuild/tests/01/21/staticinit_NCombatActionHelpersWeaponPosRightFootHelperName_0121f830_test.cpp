// Behaviour test for 0x0121F830: links the row's object. Its initializer runs before main and must construct one CCharString from the text below; the destructor must run
// once, at exit, on the same object. Both members are defined here.
#include <stdio.h>
#include <process.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Construct@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:_g_literal=??_C@_0BG@NNCMNOGH@weapon_pos_right_foot?$AA@")
#pragma comment(linker, "/alternatename:_g_row=?WeaponPosRightFootHelperName@NCombatActionHelpers@@3VCCharString@@A")
#pragma warning(disable: 4073)
#pragma init_seg(lib)            // Last is made before the row's object and destroyed after it
static int g_bad, g_made, g_gone; static void* g_self; static void* g_dead; static const void* g_from; static char g_text[128]; static long g_length = -1;
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
extern "C" {
extern const char g_literal[];   // the string literal in the row's object
extern char g_row[4];            // the row's string object, an external name
void* __fastcall Construct(void* self, int, const char* text, long length) { ++g_made; g_self = self; g_from = text; for (int i = 0; i < 127 && (g_text[i] = text[i]) != 0; ++i) {} g_length = length; return self; }
void __fastcall Destroy(void* self) { ++g_gone; g_dead = self; }
}
struct Last { Last() { WANT(g_made == 0); } ~Last(); } g_last;
Last::~Last()
{
    WANT(g_gone == 1); WANT(g_dead == g_self); WANT(g_made == 1);
    printf(g_bad ? "FAIL\n" : "0121f830_TEST PASS\n"); fflush(stdout);
    _exit(g_bad != 0);
}
int main()
{
    static const char want[] = "weapon_pos_right_foot";
    WANT(g_made == 1); WANT(g_gone == 0); WANT(g_self != 0); WANT(g_from == g_literal); WANT(g_self == g_row); WANT(memcmp(g_text, want, sizeof(want)) == 0); WANT(g_length == -1);
    return 0;
}
