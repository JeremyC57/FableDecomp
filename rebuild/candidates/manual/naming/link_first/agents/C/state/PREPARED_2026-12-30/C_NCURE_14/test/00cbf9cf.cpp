// Links the row's object: GetScriptActiveStatus(name). The status at +0x14 of the node that the tree of ScriptActiveStatuses finds for the name; the lookup and the map are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" unsigned long g_statuses[4]; unsigned long g_statuses[4]; static unsigned long g_node[8]; static const void* g_asked = 0; static int g_finds = 0;
extern "C" void* __fastcall Find(void* tree, int, const void* name) { ++g_finds; CHECK(tree == g_statuses); g_asked = name; return g_node; }
extern "C" int __fastcall Row(const void* name);
#pragma comment(linker, "/alternatename:@Row@4=?GetScriptActiveStatus@@YI?AW4EScriptActiveStatus@@ABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:?_M_find@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@2@ABVCCharString@@@Z=@Find@12")
#pragma comment(linker, "/alternatename:?ScriptActiveStatuses@@3V?$map@VCCharString@@W4EScriptActiveStatus@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@4@@std@@A=_g_statuses")
int main()
{
    int i, name[2]; for (i = 0; i < 8; ++i) g_node[i] = 100 + i;
    CHECK(Row(&name[1]) == 105 && g_asked == &name[1] && g_finds == 1); g_node[5] = 0; CHECK(Row(&name[0]) == 0 && g_asked == &name[0] && g_finds == 2);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00cbf9cf_TEST PASS\n");
    return 0;
}
