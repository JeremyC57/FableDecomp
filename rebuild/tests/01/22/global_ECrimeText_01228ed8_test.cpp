// Links the row's object: the start and the end of the ten texts CrimeText[] of this file (this row is the end). Before main the initializer makes the ten strings in order ("" for no crime, then the nine text keys, length -1: up to the end); at the
// program's end the registered function destroys them in turned order. The members of CCharString are bound here; the result is told by a function that is registered before the initializer runs and thus called after it.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_made = 0, g_gone = 0; static void* g_first = 0; static bool g_in_main = false;
// each key stands behind one "*": so this file has no string of the row, and the reference below brings the row's object in
static const char* const g_keys[10] = { "*", "*TEXT_GUI_CRIME_WEAPON_OUT", "*TEXT_GUI_CRIME_TRESPASS", "*TEXT_GUI_CRIME_VANDALISM", "*TEXT_GUI_CRIME_LOCKPICKING", "*TEXT_GUI_CRIME_PICK_POCKETS", "*TEXT_GUI_CRIME_THEFT",
    "*TEXT_GUI_CRIME_ASSAULT", "*TEXT_GUI_CRIME_GBH", "*TEXT_GUI_CRIME_MURDER" };
extern "C" void* __fastcall StringMake(void** self, int, const char* text, long length)
{
    if (g_made == 0) g_first = self; CHECK(!g_in_main && g_made < 10 && self == (void**)g_first + g_made && length == -1 && std::strcmp(text, g_keys[g_made] + 1) == 0); ++g_made; return self;
}
extern "C" void __fastcall StringGone(void** self, int) { CHECK(g_in_main && g_gone < 10 && self == (void**)g_first + 9 - g_gone); ++g_gone; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
extern "C" const char MurderKey[];                                                       // the last key of the row's object
#pragma comment(linker, "/alternatename:_MurderKey=??_C@_0BG@FBPLHFMH@TEXT_GUI_CRIME_MURDER?$AA@")
extern "C" void __cdecl _exit(int);
static void __cdecl Report() { CHECK(g_made == 10 && g_gone == 10); std::printf(g_bad ? "FAIL\n" : "TE_1228ed8_OK\n"); std::fflush(stdout); _exit(g_bad ? 1 : 0); }
static void __cdecl Early() { std::atexit(Report); }
#pragma data_seg(".CRT$XCB")
static void (__cdecl* g_early)() = Early;                                              // before the .CRT$XCU of the row's object
#pragma data_seg()
int main() { CHECK(std::strcmp(MurderKey, g_keys[9] + 1) == 0); CHECK(g_early == Early && g_made == 10 && g_gone == 0); g_in_main = true; return 2; }
