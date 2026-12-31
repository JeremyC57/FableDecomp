// Behaviour test for 0x0121F550: links the row's object. Its initializer runs before main and must construct one CWideString from the text below; the destructor must run
// once, at exit, on the same object. Both members are defined here.
#include <stdio.h>
#include <process.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@Construct@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:_g_literal=??_C@_1DC@KHAJMPAP@?$AAD?$AAa?$AAt?$AAa?$AA?2?$AAL?$AAe?$AAv?$AAe?$AAl?$AAs?$AA?2?$AAM?$AAa?$AAp?$AAs?$AA?2?$AAP?$AAr?$AAo@")
#pragma comment(linker, "/alternatename:_g_row=?minimapFilePathProgmr@@3VCWideString@@A")
#pragma warning(disable: 4073)
#pragma init_seg(lib)            // Last is made before the row's object and destroyed after it
static int g_bad, g_made, g_gone; static void* g_self; static void* g_dead; static const void* g_from; static unsigned short g_text[128]; static long g_length = -1;
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
extern "C" {
extern const unsigned short g_literal[];   // the string literal in the row's object
extern char g_row[4];            // the row's string object, an external name
void* __fastcall Construct(void* self, int, const unsigned short* text) { ++g_made; g_self = self; g_from = text; for (int i = 0; i < 127 && (g_text[i] = text[i]) != 0; ++i) {} return self; }
void __fastcall Destroy(void* self) { ++g_gone; g_dead = self; }
}
struct Last { Last() { WANT(g_made == 0); } ~Last(); } g_last;
Last::~Last()
{
    WANT(g_gone == 1); WANT(g_dead == g_self); WANT(g_made == 1);
    printf(g_bad ? "FAIL\n" : "0121f550_TEST PASS\n"); fflush(stdout);
    _exit(g_bad != 0);
}
int main()
{
    static const unsigned short want[] = { 'D', 'a', 't', 'a', '\\', 'L', 'e', 'v', 'e', 'l', 's', '\\', 'M', 'a', 'p', 's', '\\', 'P', 'r', 'o', 'g', 'm', 'r', '\\', 0 };
    WANT(g_made == 1); WANT(g_gone == 0); WANT(g_self != 0); WANT(g_from == g_literal); WANT(g_self == g_row); WANT(memcmp(g_text, want, sizeof(want)) == 0); WANT(g_length == -1);
    return 0;
}
