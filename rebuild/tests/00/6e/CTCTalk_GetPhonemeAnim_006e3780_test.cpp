// Behaviour test for 0x006E3780: CTCTalk::GetPhonemeAnim(phoneme) -- the animation that the definition of the talking thing maps to a phoneme, or 0
// The phoneme is in the map or not, with and without other holders of the definition.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@1@ABVCCharString@@@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" unsigned long __fastcall Function(const void* self, void* edx, const void* name);
#pragma comment(linker, "/alternatename:@Function@12=?GetPhonemeAnim@CTCTalk@@ABEKABVCCharString@@@Z")
static char g_name[4], g_header[0x20], g_node[0x20]; static bool g_found;
extern "C" void* __fastcall FindNode(void* tree, void*, const void* name) { CHECK(tree == g_def[0] + 0x60 && name == g_name && At<void*>(tree, 0) == g_header); Log("find"); return g_found ? g_node : g_header; }
class CCharString;
namespace std {
template<class A, class B> struct pair; template<class P> struct _Select1st; template<class T> struct less; template<class T> class allocator; template<class V> struct _Rb_tree_node;
template<class K, class V, class S, class C, class A> class _Rb_tree { template<class T> _Rb_tree_node<V>* _M_find(const T&) const; };
typedef pair<const CCharString, long> Item; typedef _Rb_tree<CCharString, Item, _Select1st<Item>, less<CCharString>, allocator<Item> > Tree;
template<> template<> _Rb_tree_node<Item>* Tree::_M_find<CCharString>(const CCharString& name) const { return (_Rb_tree_node<Item>*)FindNode((void*)this, 0, &name); }
}
static char g_self[0x80], g_thing[0x80];
int main()
{
    for (int k = 0; k < 6; ++k) {
        int count = k >> 1; g_found = k & 1; SetLookup(true, count); At<void*>(g_def[0], 0x60) = g_header; At<long>(g_header, 0x14) = 99; At<long>(g_node, 0x14) = 4711; At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0];
        CHECK(Function(g_self, 0, g_name) == (g_found ? 4711u : 0u)); EXPECT(count ? "find " : "find def-gone "); LOOKED(1, count);
    }
    printf(g_fails ? "006e3780_TEST FAIL\n" : "006e3780_TEST PASS\n");
    return g_fails ? 1 : 0;
}
