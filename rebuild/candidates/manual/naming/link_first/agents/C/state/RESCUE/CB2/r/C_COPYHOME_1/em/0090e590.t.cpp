// Behaviour test for 0x0090E590, CAIStateGroup_BanditGossip::OnReplace. It links the row's object.
// The base's OnReplace runs first, once, on the same group; then the creature draws its default weapon, but only when WasCarryingWeapon (+0x24) is set at that time.
// The creature is the one of the group's brain. Nothing in the group is written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@OnReplace@8=?OnReplace@CAIStateGroup_BanditGossip@@MAEXXZ")
#pragma comment(linker, "/alternatename:?OnReplace@CAIStateGroup_MinionGossip@@MAEXXZ=@BaseOnReplace@4")
#pragma comment(linker, "/alternatename:?UnsheatheDefaultWeapon@CThingCreatureBase@@QAEXXZ=@UnsheatheDefaultWeapon@4")

extern "C" void __fastcall OnReplace(void* group, int);

static void* g_group[0x30 / 4]; static void* g_brain[8]; static int g_creature, g_setInBase; static bool g_bad;
static char g_log[8]; static int g_n;
static void Log(char c) { if (g_n < 7) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" void __fastcall BaseOnReplace(void* group)
{
    Log('B'); if (group != g_group) g_bad = true;
    if (g_setInBase >= 0) ((unsigned char*)g_group)[0x24] = (unsigned char)g_setInBase;
}
extern "C" void __fastcall UnsheatheDefaultWeapon(void* creature) { Log('U'); if (creature != &g_creature) g_bad = true; }

static bool Run(const char* what, int flag, int setInBase, const char* log)
{
    std::memset(g_group, 0xCD, sizeof g_group); g_group[1] = g_brain; ((unsigned char*)g_group)[0x24] = (unsigned char)flag; g_setInBase = setInBase; g_n = 0; g_log[0] = 0;
    OnReplace(g_group, 0);
    bool good = !g_bad && std::strcmp(g_log, log) == 0 && g_group[1] == g_brain && ((unsigned char*)g_group)[0x24] == (setInBase < 0 ? flag : setInBase);
    for (int i = 0; i < 0x30; ++i) if ((i < 4 || i > 7) && i != 0x24) good = good && ((unsigned char*)g_group)[i] == 0xCD;
    if (!good) std::printf("0090e590_TEST FAIL %s (%s)\n", what, g_log);
    return good;
}

int main()
{
    std::memset(g_brain, 0, sizeof g_brain); g_brain[6] = &g_creature;
    if (!Run("no weapon", 0, -1, "B") || !Run("weapon", 1, -1, "BU") || !Run("the flag is read after the base: set", 0, 1, "BU") || !Run("the flag is read after the base: cleared", 1, 0, "B")) return 1;
    std::printf("0090e590_TEST PASS\n");
    return 0;
}
