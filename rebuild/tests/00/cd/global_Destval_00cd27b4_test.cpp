// Behaviour test for 0x00CD27B4 the destructor of pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>: links the row's object. First the thing at +4, then the name.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@String@4")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=@Base@4")
#pragma comment(linker, "/alternatename:@Row@4=??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x10]; static int g_step; extern "C" void __fastcall Base(void* self) { WANT(self == g_self + 4 && g_step++ == 0); }
extern "C" void __fastcall String(void* self) { WANT(self == g_self && g_step++ == 1); }
extern "C" void __fastcall Row(void* self);
int main()
{
    Row(g_self); WANT(g_step == 2);
    printf(g_bad ? "00cd27b4_TEST FAIL\n" : "DESTVAL_00cd27b4_OK\n");
    return g_bad ? 1 : 0;
}
