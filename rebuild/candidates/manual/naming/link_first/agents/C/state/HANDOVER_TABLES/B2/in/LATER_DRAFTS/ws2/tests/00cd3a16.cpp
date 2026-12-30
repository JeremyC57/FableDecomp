// Behaviour test for 0x00CD3A16: std::map<int, CCharString>::operator[](const int&)
// linked with the row's own object; the lower bound, the insert with a hint and the string are the test's own functions.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SNode { long Color; SNode* Parent; SNode* Left; SNode* Right; int Key; const char* Value; };
struct SMap { SNode* Header; unsigned long Count; };
static SMap g_map; static SNode g_header, g_node, g_new; static SNode* g_bound; static int g_live, g_inserts, g_bounds; static const int* g_key;
static const char g_empty[] = "";
struct SValue { int Key; const char* Value; };
extern "C" SNode* __fastcall LowerBound(const SMap* self, int, const int* key) { ++g_bounds; CHECK(self == &g_map && key == g_key); return g_bound; }
extern "C" const char** __fastcall StringCtor(const char** self) { ++g_live; *self = g_empty; return self; }
extern "C" const char** __fastcall StringCopy(const char** self, int, const char* const* from) { ++g_live; *self = *from; return self; }
extern "C" void __fastcall StringDtor(const char** self) { --g_live; CHECK(*self == g_empty); *self = 0; }
extern "C" SNode** __fastcall Insert(SMap* self, int, SNode** result, SNode* hint, const SValue* value)
{
    ++g_inserts; CHECK(self == &g_map && hint == g_bound && value->Key == *g_key && value->Value == g_empty); g_new.Key = value->Key; g_new.Value = value->Value; *result = &g_new; return result;
}
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBHVCCharString@@@std@@@2@ABH@Z=@LowerBound@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringCtor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDtor@4")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHVCCharString@@@std@@U?$_Nonconst_traits@U?$pair@$$CBHVCCharString@@@std@@@2@@2@U32@ABU?$pair@$$CBHVCCharString@@@2@@Z=@Insert@20")
extern "C" const char** __fastcall Function(SMap* self, int, const int* key);
#pragma comment(linker, "/alternatename:@Function@12=??A?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@QAEAAVCCharString@@ABH@Z")
static const char** Get(SNode* bound, int key, int inserts)
{
    g_bound = bound; g_key = &key; g_live = g_inserts = g_bounds = 0; g_new.Value = 0;
    const char** value = Function(&g_map, 0, &key);
    CHECK(g_bounds == 1 && g_inserts == inserts && g_live == 0 && key == *g_key); return value;                                                  // every string made is gone again
}
int main()
{
    g_map.Header = &g_header; g_header.Key = 5; g_node.Key = 5; g_node.Value = "five";
    CHECK(Get(&g_node, 5, 0) == &g_node.Value);                                // there: no insert
    CHECK(Get(&g_node, 4, 1) == &g_new.Value && g_new.Key == 4);               // the bound is a greater key
    CHECK(Get(&g_node, -1, 1) == &g_new.Value && g_new.Key == -1);             // compared with the sign
    CHECK(Get(&g_header, 5, 1) == &g_new.Value && g_new.Key == 5);             // the bound is the end, whatever stands in it
    CHECK(Get(&g_header, 9, 1) == &g_new.Value && g_new.Key == 9);
    printf(g_fails ? "00cd3a16_TEST FAIL\n" : "00cd3a16_TEST PASS\n");
    return g_fails ? 1 : 0;
}
