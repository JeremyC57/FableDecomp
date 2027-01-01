// Behaviour test for 0x00406880 CUserProfileManager::GetDisplayModes: links the row's object. The display modes of the same manager, at +0x80.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@4=?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" const void* __fastcall Row(const void* self);
int main()
{
    static char managers[3][0x200];
    for (int i = 0; i < 3; ++i) { memset(managers[i], 0x11 * i, 0x200); WANT(Row(managers[i]) == managers[i] + 0x80); }
    printf(g_bad ? "00406880_TEST FAIL\n" : "CModeBlock_00406880_TEST PASS\n");
    return g_bad ? 1 : 0;
}
