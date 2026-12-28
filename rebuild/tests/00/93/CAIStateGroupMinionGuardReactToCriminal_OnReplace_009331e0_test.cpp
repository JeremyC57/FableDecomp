// Behaviour test for 0x009331E0, CAIStateGroup_MinionGuardReactToCriminal::OnReplace. It links the row's object, its copies of LowerBound and of CTCVillage::SetGuardWarningHero included.
// A creature that belongs to a village (component 0x23, TCI_VILLAGE_MEMBER) and is the hero that this village warns: the village forgets the hero. In every other case nothing is written:
// no such component, no village, another hero, no hero.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@OnReplace@4=?OnReplace@CAIStateGroup_MinionGuardReactToCriminal@@UAEXXZ")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetPVillage@4")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall OnReplace(void* group);

struct Component { long Type; void* Pointer; };                                          // the thing's component map, sorted by type
static unsigned long g_group[0x34 / 4], g_village[0xF0 / 4]; static void* g_brain[8]; static unsigned long g_creature[0x60 / 4]; static int g_other, g_member, g_wrong;
static Component g_components[3]; static void* g_result; static char g_log[40]; static int g_n, g_alive; static bool g_bad;
static void Log(char c) { if (g_n < 39) g_log[g_n++] = c; g_log[g_n] = 0; }
static bool Mine(void** pointer) { return pointer == (void**)&g_village[0xDC / 4]; }     // the village's GuardWarningHero; every other one is the temporary
extern "C" void* __fastcall GetPVillage(void* member) { Log('V'); if (member != &g_member) g_bad = true; return g_result; }
extern "C" void* __fastcall PointerCtor(void** pointer) { Log('c'); ++g_alive; if (Mine(pointer)) g_bad = true; pointer[1] = 0; return pointer; }
extern "C" void __fastcall PointerDtor(void** pointer) { Log('d'); --g_alive; if (Mine(pointer)) g_bad = true; }
extern "C" void* __fastcall GetPItem(void** pointer) { Log(Mine(pointer) ? 'G' : 'g'); return pointer[1]; }
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { Log(Mine(pointer) ? 'S' : 's'); if (!*pointer) g_bad = true; pointer[1] = item; }

static bool Run(const char* what, int components, void* village, void* hero, const char* log, void* left)
{
    std::memset(g_group, 0xCD, sizeof g_group); std::memset(g_village, 0xCD, sizeof g_village); std::memset(g_creature, 0, sizeof g_creature); g_n = 0; g_log[0] = 0; g_result = village;
    g_group[1] = (unsigned long)g_brain; g_brain[6] = g_creature; g_village[0xDC / 4] = 1; g_village[0xE0 / 4] = (unsigned long)hero;
    g_components[0].Type = 0x22; g_components[0].Pointer = &g_wrong; g_components[1].Type = components & 1 ? 0x23 : 0x24; g_components[1].Pointer = components & 1 ? &g_member : &g_wrong; g_components[2].Type = 0x25; g_components[2].Pointer = &g_wrong;
    g_creature[0x24 / 4] = components & 1 ? 0x2C : 0x34; g_creature[0x44 / 4] = (unsigned long)g_components; g_creature[0x48 / 4] = g_creature[0x4C / 4] = (unsigned long)(g_components + 3);   // the presence bits 0x20..0x3F, the map's start and end
    OnReplace(g_group);
    bool good = !g_bad && g_alive == 0 && std::strcmp(g_log, log) == 0 && g_village[0xE0 / 4] == (unsigned long)left && g_village[0xDC / 4] == 1 && g_village[0xD8 / 4] == 0xCDCDCDCD && g_village[0xE4 / 4] == 0xCDCDCDCD && g_group[0] == 0xCDCDCDCD && g_group[5] == 0xCDCDCDCD;
    if (!good) std::printf("009331e0_TEST FAIL %s (%s)\n", what, g_log);
    return good;
}

int main()
{
    if (!Run("no village member", 0, g_village, g_creature, "", g_creature)) return 1;
    if (!Run("no village", 1, 0, g_creature, "V", g_creature)) return 1;
    if (!Run("another hero", 1, g_village, &g_other, "VG", &g_other)) return 1;
    if (!Run("no hero", 1, g_village, 0, "VG", 0)) return 1;
    if (!Run("this creature is the hero", 1, g_village, g_creature, "VGcsgSd", 0)) return 1;
    std::printf("009331e0_TEST PASS\n");
    return 0;
}
