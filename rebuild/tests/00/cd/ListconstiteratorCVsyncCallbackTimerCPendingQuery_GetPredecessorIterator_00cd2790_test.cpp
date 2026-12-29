// Behaviour test for 0x00CD2790: map<CCharString, CScriptGameResourceObjectScriptedThingBase>::begin()
// The leftmost node of the header, for two different headers.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x100]; static char* const self = g_self;
extern "C" void** __fastcall Function(void* self, void* edx, void** result);
#pragma comment(linker, "/alternatename:@Function@12=?begin@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@XZ")
int main()
{
    static void* head[2][6]; for (int i = 0; i < 2; ++i) { for (int j = 0; j < 6; ++j) head[i][j] = &head[i][5 - j]; At<void*>(g_self, 0) = head[i]; void* r = 0; CHECK(Function(g_self, 0, &r) == &r); CHECK(r == head[i][2]); }
    printf(g_fails ? "00cd2790_TEST FAIL\n" : "PREDECESSOR_ITERATOR PASS\n");
    return g_fails ? 1 : 0;
}
