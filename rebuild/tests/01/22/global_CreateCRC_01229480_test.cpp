// Behaviour test for the atexit destructor (0x01229480) of CTCWife::WifeAppearanceDialogueGroupStemNames: at exit it destroys the 16 strings of the table,
// the last one first, each exactly once.
// The row's own source is included, so the compiler generates the initializer and the atexit destructor of the table here too. CExitCheck is
// constructed before the table, so its destructor runs after the table's atexit destructor and sees what that did.
#include <stdio.h>
enum { kStrings = 16 };
static int g_built = 0, g_destroyed = 0;
static const void* g_builtAt[kStrings];             // the table's strings in the order of their construction
static const void* g_destroyedAt[kStrings];
static void Built(const void* string) { if (g_built < kStrings) g_builtAt[g_built] = string; ++g_built; }
static void Destroyed(const void* string) { if (g_destroyed < kStrings) g_destroyedAt[g_destroyed] = string; ++g_destroyed; }
static bool g_mainPassed = false;
struct CExitCheck { ~CExitCheck(); };
static CExitCheck g_exitCheck;
#include "../src/compiled/01/21/CTCWife_EWifeAppearanceDialogueGroupStemNames_0121e260.cpp"

CCharString::CCharString(const char*, long) : PStringData(0) { Built(this); }
CCharString::~CCharString() { Destroyed(this); }

CExitCheck::~CExitCheck()
{
    bool ok = g_mainPassed && g_built == kStrings && g_destroyed == kStrings;
    for (int index = 0; ok && index < kStrings; ++index)
        ok = g_destroyedAt[index] == g_builtAt[kStrings - 1 - index];
    printf(ok ? "AUTO_TINY_01229480_TEST PASS\n" : "AUTO_TINY_01229480_TEST FAIL\n");
}

int main()
{
    if (g_built != kStrings || g_destroyed != 0) return 1;       // nothing of the table is destroyed before the exit
    g_destroyed = 0;
    g_mainPassed = true;
    return 0;
}
