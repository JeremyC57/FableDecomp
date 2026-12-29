// Behaviour test for 0x0065602F: list<CChangeText>::_M_create_node(const CChangeText&)
// A new block of 0x2C bytes; the text is copied to +8 of it, and the block comes back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
static void* g_to; static char g_text[0x24];
extern "C" void* __fastcall CopyText(void* p, void* edx, void* from) { CHECK(from == g_text); g_to = p; Log("copy"); return p; }
#pragma comment(linker, "/alternatename:??0CChangeText@CStatBar@NPlayerGui@@QAE@ABV012@@Z=@CopyText@12")
extern "C" void* __fastcall Function(void* self, void* edx, void* text);
#pragma comment(linker, "/alternatename:@Function@12=?_M_create_node@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@IAEPAU?$_List_node@VCChangeText@CStatBar@NPlayerGui@@@2@ABVCChangeText@CStatBar@NPlayerGui@@@Z")
int main()
{
    void* n = Function(g_self, 0, g_text); CHECK(n != 0 && _msize(n) == 0x2C && g_to == (char*)n + 8); EXPECT("copy "); void* m = Function(g_self, 0, g_text); CHECK(m != 0 && m != n && g_to == (char*)m + 8); EXPECT("copy "); CHECK(At<long>(g_self, 0) == 0);
    printf(g_fails ? "0065602f_TEST FAIL\n" : "0065602f_TEST PASS\n");
    return g_fails ? 1 : 0;
}
