// Behaviour test for 0x005BBB7D, insert(position, value) of map<EClothingSuitPart, bool>, linked with the row's object: tree, position and value go to the tree's insert_unique, its iterator comes back.
#include <stdio.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
struct Value { int Key; char Flag; };
static void* g_Tree; static void* g_Position; static const Value* g_Value; static int g_Calls; static int g_Node;
extern "C" void** __fastcall InsertUnique(void* tree, int, void** result, void* position, const Value* value)
{
    g_Tree = tree; g_Position = position; g_Value = value; ++g_Calls; *result = &g_Node; return result;
}
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@@2@U32@ABU?$pair@$$CBW4EClothingSuitPart@@_N@2@@Z=@InsertUnique@20")
extern "C" void** __fastcall Insert(void* map, int, void** result, void* position, const Value* value);
#pragma comment(linker, "/alternatename:@Insert@20=?insert@?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@@2@U32@ABU?$pair@$$CBW4EClothingSuitPart@@_N@2@@Z")

int main()
{
    int map[3] = { 0, 0, 0 }, node = 0; Value value = { 3, 1 }; void* result = 0;
    CHECK(Insert(map, 0, &result, &node, &value) == &result);
    CHECK(result == &g_Node && g_Calls == 1);
    CHECK(g_Tree == map && g_Position == &node && g_Value == &value);
    CHECK(map[0] == 0 && map[1] == 0 && node == 0 && value.Key == 3 && value.Flag == 1);
    puts("005bbb7d_TEST PASS");
    return 0;
}
