// Behaviour test for 0x0064DAE0: NPlayerGui::CStatBar::AddChangeText(colour, text, value, start_to_end)
// A change text is built from the place that the flag chooses, with the four arguments, and its copy goes to the end of the list; the temporary is destroyed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
static char g_gui[0x500], g_colour, g_text; static bool g_flag; static void* g_made;
extern "C" void* __fastcall MakeText(void* p, void* edx, void* start, void* colour, void* text, long value, long flag) { CHECK(start == g_gui + (g_flag ? 0x4CC : 0x4D4)); CHECK(colour == &g_colour && text == &g_text && value == -70 && (flag & 0xff) == (long)g_flag); memset(p, 0x5A, 0x24); g_made = p; Log("make"); return p; }
extern "C" void* __fastcall CopyText(void* p, void* edx, void* from) { CHECK(from == g_made); memcpy(p, from, 0x24); Log("copy"); return p; }
extern "C" void __fastcall EndString(void* p) { CHECK(p == (char*)g_made + 0x10); Log("end"); }
#pragma comment(linker, "/alternatename:??0CChangeText@CStatBar@NPlayerGui@@QAE@ABVC2DVector@@ABVCRGBColour@@ABVCWideString@@J_N@Z=@MakeText@28")
#pragma comment(linker, "/alternatename:??0CChangeText@CStatBar@NPlayerGui@@QAE@ABV012@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@EndString@4")
extern "C" void __fastcall Function(void* self, void* edx, void* colour, void* text, long value, bool flag);
#pragma comment(linker, "/alternatename:@Function@24=?AddChangeText@CStatBar@NPlayerGui@@QAEXABVCRGBColour@@ABVCWideString@@J_N@Z")
int main()
{
    void* head[2]; void* last = head; head[0] = head[1] = head; At<void*>(g_self, 4) = g_gui; At<void*>(g_self, 0x64) = head;
    for (int k = 0; k < 4; ++k) { g_flag = (k & 1) != 0; Function(g_self, 0, &g_colour, &g_text, -70, g_flag); EXPECT("make copy end "); void** n = (void**)head[1]; CHECK(n != last && n[0] == head && n[1] == last && *(void**)last == n && At<long>(n, 8) == 0x5A5A5A5A && At<long>(n, 0x28) == 0x5A5A5A5A); last = n; }
    printf(g_fails ? "0064dae0_TEST FAIL\n" : "0064dae0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
