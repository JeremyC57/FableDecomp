// Behaviour test for 0x01229480: the destructor of the table CTCWife::WifeAppearanceDialogueGroupStemNames, which the initializer 0x0121E260 registers
// The row's object holds both. At the exit, after main, the sixteen strings are destroyed, the last one first; an object that ends after the table prints the result.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" { extern long g_table[16]; }                                                                    // the table of the row's object
#pragma comment(linker, "/alternatename:_g_table=?WifeAppearanceDialogueGroupStemNames@CTCWife@@0QBVCCharString@@B")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Construct@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy@4")
static int g_built, g_left; static bool g_exit;
#pragma init_seg(lib)
static struct CAtExit { ~CAtExit() { CHECK(g_exit && g_left == 0); printf(g_fails ? "AUTO_TINY_01229480_TEST FAIL\n" : "AUTO_TINY_01229480_TEST PASS\n"); } } g_atExit;      // built before the table, so it ends after it
extern "C" void* __fastcall Construct(long* self, void*, const char*, long) { ++g_built; return self; }
extern "C" void __fastcall Destroy(void* self)
{
    CHECK(g_exit && g_left > 0 && self == g_table + g_left - 1); --g_left;
}
int main()
{
    CHECK(g_built == 16); g_left = 16; g_exit = true;
    return g_fails ? 1 : 0;
}
