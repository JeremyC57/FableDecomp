// Behaviour test for CTCInventoryAbilities::GetMiscThingsDef 0x005EE3B3, linked with the row's object: the UI definition is looked up in the game's definition
// manager by the index of its class name, and the result holds one reference of its own.
#include <stdio.h>
#include <string.h>

static int g_faults;
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
struct SDef { void** table; long references; long fill[0x68]; };                                  // the UI definition: reference count at +4
static SDef g_def; static int g_defGone;
static void __fastcall DefGone(void* self) { Check(self == &g_def && g_def.references == 0, "slot 1 of the definition"); ++g_defGone; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); ++g_faults; }
static void* g_defTable[8] = { (void*)OtherSlot, (void*)DefGone, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot, (void*)OtherSlot };
static char g_managers[2][4]; static char* g_current = g_managers[0]; static char* g_indexOf; static char* g_lookupIn; static bool g_switch, g_has = true;
static int g_strings, g_gets, g_indexes, g_lookups; static long g_index;
extern "C" void* __fastcall Games() { ++g_gets; return g_current; }
extern "C" long __fastcall Index(void* self, int, void* const* name, long classIndex)
{
    Check(self == g_indexOf && classIndex == 1 && strcmp((const char*)name[0], "UI_MISC_THINGS_DEF") == 0, "GetGlobalIndexFromClassIndex"); ++g_indexes;
    if (g_switch) g_current = g_managers[1];
    return g_index;
}
extern "C" SDef** __fastcall Lookup(void* self, int, SDef** result, long index)
{
    Check(self == g_lookupIn && index == g_index && g_strings == 0, "GetPDefFromGlobalIndex"); ++g_lookups;
    if (g_has) ++g_def.references; *result = g_has ? &g_def : 0; return result;
}
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Games@0")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@Index@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Lookup@16")
extern "C" void** __fastcall MakeString(void** self, int, const char* text, long length) { Check(length == -1, "length of the text"); self[0] = (void*)text; ++g_strings; return self; }
extern "C" void __fastcall DropString(void** self) { Check(self[0] != (void*)-1, "a string is destroyed twice"); self[0] = (void*)-1; --g_strings; }   // the slot does not hold 0 afterwards
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropString@4")
extern "C" SDef** __fastcall GetDef(const void* self, int, SDef** result);
#pragma comment(linker, "/alternatename:@GetDef@12=?GetMiscThingsDef@CTCInventoryAbilities@@ABE?BV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@XZ")

static void Dirty() { long below[48]; memset(below, 0x44, sizeof(below)); }                             // the stack that the row gets does not hold 0
static void Run(bool change, long index, bool has, long references)
{
    long menu[4] = { 1, 2, 3, 4 }; g_current = g_indexOf = g_managers[0]; g_lookupIn = change ? g_managers[1] : g_managers[0]; g_switch = change;
    g_index = index; g_has = has; g_def.references = references; g_strings = g_gets = g_indexes = g_lookups = g_defGone = 0;
    SDef* result = (SDef*)1; bool found = index > 0 && has;
    Dirty();
    Check(GetDef(menu, 0, &result) == &result, "the hidden result is returned");
    Check(result == (found ? &g_def : 0) && g_def.references == references + found && g_defGone == 0, "the result holds one reference");
    Check(g_strings == 0 && g_indexes == 1 && g_gets == 2 && g_lookups == (index > 0), "number of calls");
    Check(menu[0] == 1 && menu[1] == 2 && menu[2] == 3 && menu[3] == 4, "the menu stays as it is");
}
int main()
{
    g_def.table = g_defTable;
    Run(false, 9, true, 1); Run(false, 9, true, 0); Run(false, 9, false, 1); Run(false, 0, true, 1); Run(false, -1, true, 1); Run(true, 9, true, 1);
    if (g_faults) return 1;
    printf("005ee3b3_TEST PASS\n"); return 0;
}
