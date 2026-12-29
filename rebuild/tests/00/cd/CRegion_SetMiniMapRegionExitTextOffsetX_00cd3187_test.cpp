// Behaviour test for 0x00CD3187: map<CCharString, CScriptGameResourceObjectScriptedThingBase>::find(const CCharString&)
// The node that the search of the tree gives comes back as the iterator; the tree and the key are handed on.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char g_self[0x100]; static char* const self = g_self;

#define FABLE_RETAIL_CCHARSTRING
 #include "fable_string.h"
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
 #include "fable_compiler.h"
 #include "engine/CCountedPointer.h"
 #include "engine/CScriptThing.h"
 #include "engine/CScriptGameResourceObjectScriptedThingBase.h"
 #include "stlport/fable_map.h"
typedef std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> CValue; typedef std::_Rb_tree<CCharString, CValue, std::_Select1st<CValue>, std::less<CCharString>, std::allocator<CValue> > CTree;
static char g_key, g_node;
template<> template<> std::_Rb_tree_node<CValue>* CTree::_M_find<CCharString>(const CCharString& key) const { CHECK((const void*)this == g_self && (const void*)&key == &g_key); Log("find"); return (std::_Rb_tree_node<CValue>*)&g_node; }
extern "C" void** __fastcall Function(void* self, void* edx, void** result, const void* key);
#pragma comment(linker, "/alternatename:@Function@16=?find@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@ABVCCharString@@@Z")
int main()
{
    void* r = 0; CHECK(Function(g_self, 0, &r, &g_key) == &r); CHECK(r == &g_node); EXPECT("find ");
    printf(g_fails ? "00cd3187_TEST FAIL\n" : "PASS_00cd3187\n");
    return g_fails ? 1 : 0;
}
