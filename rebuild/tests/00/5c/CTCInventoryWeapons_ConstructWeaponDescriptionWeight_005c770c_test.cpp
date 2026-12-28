// Behaviour test for CTCInventoryWeapons::ConstructWeaponDescriptionWeight 0x005C770C, linked with the row's object: a melee weapon gets the weight line, "heavy" (class 2) or
// "light" (class 1); another weapon gets nothing. The initial augmentations of the item go into a local vector of NumberOfSlots values, whose storage is freed once.
#include <stdio.h>
#include <string.h>

static int g_faults;
static void Check(bool ok, const char* what) { if (!ok) { printf("FAIL %s\n", what); ++g_faults; } }
struct SDef { void** table; long references; long fill[0x68]; };                                  // a definition: reference count at +4
static SDef g_misc, g_item, g_weapon, g_augment; static int g_gone[4];
static int Which(const void* def) { return def == &g_misc ? 0 : def == &g_item ? 1 : def == &g_weapon ? 2 : def == &g_augment ? 3 : -1; }
static void __fastcall DefGone(SDef* self) { int i = Which(self); Check(i >= 0 && self->references == 0, "slot 1 of a definition"); if (i >= 0) ++g_gone[i]; }
static void __fastcall OtherSlot(void*) { printf("FAIL another slot is called\n"); ++g_faults; }
static char g_games[4], g_own[4], g_subs[4], g_bank[4]; static long g_menu[4]; static int g_strings, g_wides, g_refreshed, g_lookups; static bool g_hasAugment;
extern "C" void** __fastcall MakeString(void** self, int, const char* text, long length) { Check(length == -1, "length of the text"); self[0] = (void*)text; ++g_strings; return self; }
extern "C" void __fastcall DropString(void** self) { Check(self[0] != (void*)-1, "a string is destroyed twice"); self[0] = (void*)-1; --g_strings; }   // the slot does not hold 0 afterwards
extern "C" void* __fastcall Games() { return g_games; }
extern "C" void* __fastcall Own(const void* self) { Check(self == g_menu, "GetDefinitionManager"); return g_own; }
extern "C" void __fastcall Refresh(const void* self) { Check(self == g_menu, "RefreshActiveWeaponData"); ++g_refreshed; }
extern "C" long __fastcall Index(void* self, int, void* const* name, long classIndex) { Check(self == g_games && classIndex == 1 && strcmp((const char*)name[0], "UI_MISC_THINGS_DEF") == 0, "GetGlobalIndexFromClassIndex"); return 7; }
static SDef** Give(SDef** result, SDef* def) { Check(def != 0, "a definition that nobody asked for"); if (def) ++def->references; *result = def; ++g_lookups; return result; }
extern "C" SDef** __fastcall Lookup(void* self, int, SDef** result, long index) { return Give(result, self == g_games && index == 7 ? &g_misc : self == g_own && index == 55 ? &g_item : 0); }
extern "C" SDef** __fastcall LookupSub(void* self, int, SDef** result, long index) { return Give(result, self == g_subs && index == 21 ? &g_weapon : self == g_subs && index == 22 ? &g_augment : 0); }
static const long* __fastcall SubInfo(const void* self, int, void* const* name)                      // slot 14 of the item definition
{
    static const long weapon[2] = { 21, -1 }, augment[2] = { 22, -1 }; Check(self == &g_item, "GetPSubDefInfo");
    if (strcmp((const char*)name[0], "CWeaponDef") == 0) return weapon;
    Check(strcmp((const char*)name[0], "CObjectAugmentationsDef") == 0, "name of the sub definition"); return g_hasAugment ? augment : 0;
}
struct SVector { long* first; long* last; long* end; };
static long g_block[8]; static int g_fills, g_frees; static long g_slots; static const long* g_expected; static bool g_inside;
extern "C" void __fastcall Fill(SVector* self, int, long* position, unsigned count, const long* value)
{
    Check(self->first == 0 && self->last == 0 && position == 0 && (long)count == g_slots && *value == 0 && count <= 8, "_M_fill_insert");
    const long* data = (const long*)self;   // the per-item data that the vector begins: four zero words, "new" set, no default index
    Check(data[3] == 0 && data[4] == 0 && data[5] == 0 && *(const char*)(data + 6) == 1 && data[7] == -1, "the per-item data");
    if (count == 0) return; ++g_fills;
    for (unsigned i = 0; i < count && i < 8; ++i) g_block[i] = *value; self->first = g_block; self->last = self->end = g_block + count;
}
extern "C" void __cdecl free(void* block)
{
    if (!g_inside) return;
    Check(block == g_block && g_fills == 1, "free"); ++g_frees; for (long i = 0; i < g_slots; ++i) Check(g_block[i] == g_expected[i], "the augmentations of the item");
}
extern "C" bool __fastcall Melee(long weaponClass) { Check(weaponClass == g_weapon.fill[0x24 / 4], "IsMeleeWeaponClass"); return weaponClass < 4; }
// a wide string is a pointer to a text of the test
static char g_sum[64]; static char g_out[128]; static char* g_text;
extern "C" void** __fastcall TextOf(void* self, int, void** result, void* const* symbol) { Check(self == g_bank, "GetTextBySymbol"); *result = symbol[0]; ++g_wides; return result; }
extern "C" void** __fastcall Plus(void** result, void* const* a, void* const* b) { sprintf(g_sum, "%s%s", (const char*)a[0], (const char*)b[0]); *result = g_sum; ++g_wides; return result; }
extern "C" void* __fastcall Append(char** self, int, void* const* text) { Check(self == &g_text, "operator+="); strcat(g_text, (const char*)text[0]); strcat(g_text, ";"); return self; }
extern "C" void __fastcall DropWide(void** self) { Check(self[0] != 0, "a wide string is destroyed twice"); self[0] = 0; --g_wides; }
static void* g_component[6]; extern "C" void* g_game = g_component;
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropString@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@DropWide@4")
#pragma comment(linker, "/alternatename:??YCWideString@@QAEABV0@ABV0@@Z=@Append@12")
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@Plus@12")
#pragma comment(linker, "/alternatename:?GetTextBySymbol@CDataBank@NGameText@@QBE?BVCWideString@@ABVCCharString@@@Z=@TextOf@16")
#pragma comment(linker, "/alternatename:?IsMeleeWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@Melee@4")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Games@0")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Own@4")
#pragma comment(linker, "/alternatename:?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ=@Refresh@4")
#pragma comment(linker, "/alternatename:?GetGlobalIndexFromClassIndex@CDefinitionManager@@QBEJABVCCharString@@J@Z=@Index@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@Lookup@16")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@LookupSub@16")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@JV?$allocator@J@std@@@std@@QAEXPAJIABJ@Z=@Fill@20")
extern "C" void __fastcall Describe(const void* self, int, char** text, long item, float damage);
#pragma comment(linker, "/alternatename:@Describe@20=?ConstructWeaponDescriptionWeight@CTCInventoryWeapons@@QBEXAAVCWideString@@JM@Z")

static void Dirty() { long below[48]; memset(below, 0x44, sizeof(below)); }                             // the stack that the row gets does not hold 0
static void Run(long weaponClass, bool hasAugment, long slots, int initial, const long* expected, long references, const char* text)
{
    static long values[4] = { 5, 6, 7, 8 }; SDef* const defs[4] = { &g_misc, &g_item, &g_weapon, &g_augment }; int i;
    g_hasAugment = hasAugment; g_slots = slots; g_expected = expected; g_out[0] = 0; g_text = g_out; g_strings = g_wides = g_refreshed = g_lookups = g_fills = g_frees = 0;
    for (i = 0; i < 4; ++i) { defs[i]->references = references; g_gone[i] = 0; }
    g_weapon.fill[0x24 / 4] = weaponClass; g_augment.fill[0x20 / 4] = slots; g_augment.fill[0x38 / 4] = (long)values; g_augment.fill[0x3c / 4] = (long)(values + initial);
    Dirty();
    g_inside = true; Describe(g_menu, 0, &g_text, 55, 1.5f); g_inside = false;
    Check(strcmp(g_out, text) == 0, "the text"); Check(g_strings == 0 && g_wides == 0 && g_refreshed == 1 && g_lookups == 3 + hasAugment, "number of calls");
    Check(g_fills == (hasAugment && slots > 0) && g_frees == g_fills, "the storage of the vector is freed once");
    for (i = 0; i < 4; ++i) Check(defs[i]->references == references && g_gone[i] == (references == 0 && (i != 3 || hasAugment)), "a definition is let go once");
    Check(values[0] == 5 && values[1] == 6 && values[2] == 7 && values[3] == 8, "the definition stays as it is");
}
int main()
{
    static void* table[24]; static void* itemTable[24]; int i; for (i = 0; i < 24; ++i) table[i] = itemTable[i] = (void*)OtherSlot;
    table[1] = itemTable[1] = (void*)DefGone; itemTable[14] = (void*)SubInfo; g_misc.table = g_weapon.table = g_augment.table = table; g_item.table = itemTable;
    g_item.fill[0x14 / 4] = (long)g_subs; g_misc.fill[0x34 / 4] = (long)"_"; g_component[0x14 / 4] = g_bank;
    static const long two[2] = { 5, 6 }, four[4] = { 5, 0, 0, 0 }, none[3] = { 0, 0, 0 };
    Run(2, true, 2, 3, two, 1, "TEXT_GUI_MENU_WEAPON_WEIGHT_;TEXT_GUI_MENU_HEAVY;"); Run(1, true, 4, 1, four, 0, "TEXT_GUI_MENU_WEAPON_WEIGHT_;TEXT_GUI_MENU_LIGHT;");
    Run(3, true, 3, 0, none, 1, "TEXT_GUI_MENU_WEAPON_WEIGHT_;"); Run(4, true, 2, 2, two, 1, ""); Run(2, true, 0, 2, none, 1, "TEXT_GUI_MENU_WEAPON_WEIGHT_;TEXT_GUI_MENU_HEAVY;");
    Run(1, false, 2, 2, two, 0, "TEXT_GUI_MENU_WEAPON_WEIGHT_;TEXT_GUI_MENU_LIGHT;");
    if (g_faults) return 1;
    printf("005c770c_TEST PASS\n"); return 0;
}
