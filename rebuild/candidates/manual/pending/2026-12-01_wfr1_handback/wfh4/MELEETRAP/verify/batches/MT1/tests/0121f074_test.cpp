// Behaviour test for 0x0121F074 (dynamic initializer of the anonymous-namespace CCharString STrapCycle), linked with the row object
// (the Option S unit of 0x00788198 + 0x0121F074): the object is built from the literal "TRAP_CONTINUOUS" with length -1 once before
// main, its destructor is registered with atexit and runs once at exit on the same object (the PASS line is printed from there), and
// the unit's one reader hands that object to InitialiseAnimation. The collaborators are defined here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_INITIALISECONTINUOUSPLAY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCMeleeTrap.h"
#include <cstdio>
#include <cstring>

static int g_constructed = 0, g_destroyed = 0, g_calls = 0, g_mainOk = 0;
static const CCharString* g_object = 0; static const CCharString* g_name = 0;
static const char* g_text = 0; static long g_length = 0;

CCharString::CCharString(const char* text, long length) { ++g_constructed; g_object = this; g_text = text; g_length = length; }
CCharString::~CCharString()
{
    ++g_destroyed;
    if (g_mainOk && g_destroyed == 1 && this == g_object) std::printf("0121f074_TEST PASS\n");
    else std::printf("0121f074_TEST FAIL (destructor)\n");
}
void CTCMeleeTrap::InitialiseAnimation(const CCharString& name, bool) { ++g_calls; g_name = &name; }
void CTCMeleeTrap::TriggerTrap() { InitialiseContinuousPlay(); }

struct CTrapProbe : CTCMeleeTrap {
    void Go() { CTCMeleeTrap::TriggerTrap(); }
};

static unsigned char g_storage[0x100];

int main()
{
    if (g_constructed != 1 || !g_text || std::strcmp(g_text, "TRAP_CONTINUOUS") != 0 || g_length != -1 || g_destroyed != 0) {
        std::printf("0121f074_TEST FAIL\n"); return 1;
    }
    ((CTrapProbe*)(void*)g_storage)->Go();
    if (g_calls != 1 || g_name != g_object) { std::printf("0121f074_TEST FAIL (reader)\n"); return 1; }
    g_mainOk = 1;
    return 0;
}
