// Behaviour test for 0x00933280, CTCVillage::SetGuardWarningHero. It links the row's object. The hero goes through a temporary CIntelligentPointer<CThingAICreature> into the village's
// GuardWarningHero (+0xDC): the temporary is made, set, read and destroyed once, and the village's pointer gets what was read. Nothing else of the village is written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@SetHero@12=?SetGuardWarningHero@CTCVillage@@QAEXPAVCThingAICreature@@@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCtor@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDtor@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void __fastcall SetHero(void* village, int, void* hero);

static unsigned long g_village[0xF0 / 4]; static void** g_temporary; static void* g_heroTable = &g_heroTable; static char g_log[20]; static int g_n; static bool g_bad; static int g_first, g_second;
static void Log(char c) { if (g_n < 19) g_log[g_n++] = c; g_log[g_n] = 0; }
static bool Mine(void** pointer) { if (pointer == (void**)&g_village[0xDC / 4]) return true; if (pointer != g_temporary) g_bad = true; return false; }
extern "C" void* __fastcall PointerCtor(void** pointer) { Log('c'); g_temporary = pointer; if (Mine(pointer)) g_bad = true; pointer[0] = 0; pointer[1] = 0; return pointer; }
extern "C" void __fastcall PointerDtor(void** pointer) { Log('d'); if (Mine(pointer)) g_bad = true; }
extern "C" void* __fastcall GetPItem(void** pointer) { Log(Mine(pointer) ? 'G' : 'g'); return pointer[1]; }
extern "C" void __fastcall SetPItem(void** pointer, int, void* item) { bool mine = Mine(pointer); Log(mine ? 'S' : 's'); if (!*pointer || (!mine && *pointer == g_heroTable)) g_bad = true; pointer[1] = item; }   // the temporary has its class table

static bool Run(const char* what, void* before, void* hero)
{
    unsigned long want[0xF0 / 4]; std::memset(g_village, 0xCD, sizeof g_village); g_village[0xDC / 4] = (unsigned long)g_heroTable; g_village[0xE0 / 4] = (unsigned long)before; std::memcpy(want, g_village, sizeof want); want[0xE0 / 4] = (unsigned long)hero;
    g_n = 0; g_log[0] = 0; SetHero(g_village, 0, hero);
    if (!g_bad && std::strcmp(g_log, "csgSd") == 0 && std::memcmp(want, g_village, sizeof want) == 0) return true;
    std::printf("00933280_TEST FAIL %s (%s)\n", what, g_log); return false;
}

int main()
{
    if (!Run("a first hero", 0, &g_first)) return 1;
    if (!Run("another hero", &g_first, &g_second)) return 1;
    if (!Run("the same hero", &g_second, &g_second)) return 1;
    if (!Run("no hero any more", &g_second, 0)) return 1;
    std::printf("00933280_TEST PASS\n");
    return 0;
}
