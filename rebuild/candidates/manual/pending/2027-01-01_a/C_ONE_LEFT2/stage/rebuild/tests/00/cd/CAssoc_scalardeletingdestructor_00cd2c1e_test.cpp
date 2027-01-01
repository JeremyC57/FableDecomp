// Behaviour test for 0x00CD2C1E the deleting destructor of pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>: links the row's object. First the thing at +4, then the name; the pair itself is freed only with the flag.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@String@4")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:@Row@12=??_G?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAEPAXI@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x10]; static int g_step; extern "C" void __fastcall Base(void* self) { WANT(self == g_self + 4 && g_step++ == 0); }
extern "C" void __fastcall String(void* self) { WANT(self == g_self && g_step++ == 1); }
static int g_deleted; void __cdecl operator delete(void* p) { ++g_deleted; WANT(p == g_self && g_step == 2); }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) { g_step = g_deleted = 0; WANT(Row(g_self, 0, flags) == g_self && g_step == 2 && g_deleted == (int)(flags & 1)); }
    printf(g_bad ? "00cd2c1e_TEST FAIL\n" : "AUTO_TINY_00cd2c1e_TEST PASS\n");
    return g_bad ? 1 : 0;
}
