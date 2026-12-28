// Behaviour test for NUISystem::CManager::GetMiscThingsDef 0x0041D8E7, linked with the row's object: the definition comes from the manager's own definition
// manager, without one from the game's (asked again for the second step), and the result holds one reference of its own.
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
extern "C" SDef** __fastcall GetDef(void* self, int, SDef** result);
#pragma comment(linker, "/alternatename:@GetDef@12=?GetMiscThingsDef@CManager@NUISystem@@UAE?AV?$CDefPointer@VCUIMiscThingsDef@NUISystem@@@@XZ")

// own: the manager has a definition manager; change: the game's one changes between the two steps
static void Dirty() { long below[48]; memset(below, 0x44, sizeof(below)); }                             // the stack that the row gets does not hold 0
static void Run(bool own, bool change, long index, bool has, long references)
{
    // the first word of the frame holds the manager's address at the start, so the address has bit 2 set: a result slot that is not cleared shows
    void* block[0x1d]; void** ui = block + (((unsigned long)block & 4) == 0); int i; for (i = 0; i < 0x1c; ++i) ui[i] = (void*)OtherSlot;
    ui[0x64 / 4] = own ? g_managers[0] : 0; g_current = own ? g_managers[1] : g_managers[0]; g_indexOf = g_managers[0]; g_lookupIn = change ? g_managers[1] : g_managers[0]; g_switch = change;
    g_index = index; g_has = has; g_def.references = references; g_strings = g_gets = g_indexes = g_lookups = g_defGone = 0;
    SDef* result = (SDef*)1; bool found = index > 0 && has;
    Dirty();
    Check(GetDef(ui, 0, &result) == &result, "the hidden result is returned");
    Check(result == (found ? &g_def : 0) && g_def.references == references + found && g_defGone == 0, "the result holds one reference");
    Check(g_strings == 0 && g_indexes == 1 && g_lookups == (index > 0) && g_gets == (own ? 0 : 2), "number of calls");
    for (i = 0; i < 0x1c; ++i) Check(i == 0x64 / 4 || ui[i] == (void*)OtherSlot, "the manager stays as it is");
}
int main()
{
    g_def.table = g_defTable;
    for (int own = 0; own < 2; ++own) { Run(own != 0, false, 7, true, 1); Run(own != 0, false, 7, true, 0); Run(own != 0, false, 7, false, 1); Run(own != 0, false, 0, true, 1); Run(own != 0, false, -1, true, 1); }
    Run(false, true, 7, true, 1);
    if (g_faults) return 1;
    printf("0041d8e7_TEST PASS\n"); return 0;
}
