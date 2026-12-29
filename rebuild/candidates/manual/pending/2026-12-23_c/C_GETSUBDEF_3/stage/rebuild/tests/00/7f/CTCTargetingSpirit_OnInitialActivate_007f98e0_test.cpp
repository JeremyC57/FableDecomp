// Behaviour test for 0x007F98E0: CTCTargetingSpirit::OnInitialActivate() -- after the base, the largest distance is that of the targeting definition for type 16
// With and without an entry for the type, other holders of the definition or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$find@W4ETargetingType@@@?$_Rb_tree@W4ETargetingType@@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Select1st@U?$pair@$$CBW4ETargetingType@@M@std@@@3@U?$less@W4ETargetingType@@@3@V?$allocator@U?$pair@$$CBW4ETargetingType@@M@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ETargetingType@@M@std@@U?$_Const_traits@U?$pair@$$CBW4ETargetingType@@M@std@@@2@@1@ABW4ETargetingType@@@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CTargetingDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the wanted definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnInitialActivate@CTCTargetingSpirit@@UAEXXZ")
static char g_self[0x40], g_thing[0xC0], g_header[0x20], g_node[0x20]; static bool g_found;
extern "C" void __fastcall BaseActivate(void* self) { CHECK(self == g_self && g_looked == 0); Log("base"); }
// std::_Rb_tree::find is defined in C++: /alternatename does not bind this name
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
 #include "stlport/fable_map.h"
enum ETargetingType { TARGETING_TYPE_ANY }; typedef std::pair<const ETargetingType, float> Range; typedef std::_Rb_tree<ETargetingType, Range, std::_Select1st<Range>, std::less<ETargetingType>, std::allocator<Range> > Ranges;
template<> template<> Ranges::const_iterator Ranges::find<ETargetingType>(const ETargetingType& type) const { CHECK((void*)this == (void*)(g_def[0] + 0x74) && (int)type == 16); Log("find"); return const_iterator((std::_Rb_tree_node<Range>*)(g_found ? g_node : g_header)); }
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCTargetingBase@@UAEXXZ=@BaseActivate@4")
int main()
{
    for (int k = 0; k < 4; ++k) {
        g_found = k & 1; int count = k >> 1; SetLookup(true, count); At<void*>(g_def[0], 0x74) = g_header; At<float>(g_node, 0x14) = 12.5f; At<float>(g_header, 0x14) = 99.0f; memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0];
        Function(g_self); EXPECT(count ? "base find " : "base find def-gone "); CHECK(At<float>(g_self, 0x38) == (g_found ? 12.5f : 0.0f) && At<long>(g_self, 0x34) == 0x5A5A5A5A && At<long>(g_self, 0x3C) == 0x5A5A5A5A); LOOKED(1, count);
    }
    printf(g_fails ? "007f98e0_TEST FAIL\n" : "007f98e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
