// Behaviour test for 0x00AB3B10 CVertexShaderInput::CVertexShaderInput: links the row's object. Base class, class table, then both arrays empty (six words from +4).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@NewBase@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCVertexShaderInput@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@4=??0CVertexShaderInput@@QAE@XZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static int g_made; static const int g_base = 0;
extern "C" void* __fastcall NewBase(void* self) { ++g_made; At<const void*>(self, 0) = &g_base; At<long>(self, 4) = 5; return self; }
extern "C" void* __fastcall Row(void* self);
int main()
{
    long words[9]; memset(words, 0x77, sizeof words); WANT(Row(words) == words && g_made == 1); WANT(words[0] != (long)&g_base && words[0] != 0x77777777); for (int i = 1; i < 7; ++i) WANT(words[i] == 0); WANT(words[7] == 0x77777777 && words[8] == 0x77777777);
    printf(g_bad ? "00ab3b10_TEST FAIL\n" : "00ab3b10_TEST PASS\n");
    return g_bad ? 1 : 0;
}
