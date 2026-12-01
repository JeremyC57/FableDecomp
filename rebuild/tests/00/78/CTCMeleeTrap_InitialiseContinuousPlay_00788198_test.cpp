// Behaviour test for 0x00788198 CTCMeleeTrap::InitialiseContinuousPlay (linked with the row object, the Option S unit of 0x00788198 +
// 0x0121F074): the row calls InitialiseAnimation(STrapCycle, true) once and sets PlayingContinuous (+0x60); STrapCycle is the object
// the unit's dynamic initializer built from "TRAP_CONTINUOUS" with length -1 before main. The collaborators (InitialiseAnimation,
// the CCharString constructor / destructor) are defined here; the private row function is reached through the protected virtual
// TriggerTrap, defined here as a plain forwarder and called non-virtually from a derived probe (no trap object is constructed).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CTCMELEETRAP_INITIALISECONTINUOUSPLAY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCMeleeTrap.h"
#include <cstdio>
#include <cstring>

static int g_constructed = 0, g_destroyed = 0, g_calls = 0;
static const CCharString* g_object = 0; static const CCharString* g_name = 0;
static const char* g_text = 0; static long g_length = 0; static bool g_loop = false;

CCharString::CCharString(const char* text, long length) { ++g_constructed; g_object = this; g_text = text; g_length = length; }
CCharString::~CCharString() { ++g_destroyed; }
void CTCMeleeTrap::InitialiseAnimation(const CCharString& name, bool loop) { ++g_calls; g_name = &name; g_loop = loop; }
void CTCMeleeTrap::TriggerTrap() { InitialiseContinuousPlay(); }

struct CTrapProbe : CTCMeleeTrap {
    void Go() { CTCMeleeTrap::TriggerTrap(); }
};

static unsigned char g_storage[0x100];

int main()
{
    if (g_constructed != 1 || !g_text || std::strcmp(g_text, "TRAP_CONTINUOUS") != 0 || g_length != -1 || g_destroyed != 0) { std::printf("B0\n"); return 1; }
    CTrapProbe* trap = (CTrapProbe*)(void*)g_storage;
    trap->Go();
    if (g_calls != 1 || g_name != g_object || !g_loop) { std::printf("B1\n"); return 1; }
    if (g_storage[0x60] != 1 || g_storage[0x61] != 0 || g_storage[0x5f] != 0) { std::printf("B2\n"); return 1; }
    std::printf("CA_788198_OK\n"); return 0;
}
