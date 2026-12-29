// Behaviour test for 0x00CD3EF0 CScriptDefinitionManager::Get(): the manager in the static counted pointer PClass, as it stands at the call. Links the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" { void* g_class[4]; } extern "C" void* __fastcall Function();
#pragma comment(linker, "/alternatename:?PClass@CScriptDefinitionManager@@1V?$CCountedPointer@VCScriptDefinitionManager@@@@A=_g_class")
#pragma comment(linker, "/alternatename:@Function@0=?Get@CScriptDefinitionManager@@SIAAV1@XZ")
int main()
{
    static char objects[4][16]; for (int i = 0; i < 24; ++i) {
        void* want[4]; for (int k = 0; k < 4; ++k) want[k] = g_class[k] = i == 23 && k == 0 ? 0 : objects[(i + k) % 4];
        CHECK(Function() == want[0]); CHECK(!memcmp(want, g_class, sizeof want));
    }
    if (!g_fails) printf("PASS_00cd3ef0\n"); else printf("FAIL\n");
    return g_fails ? 1 : 0;
}
