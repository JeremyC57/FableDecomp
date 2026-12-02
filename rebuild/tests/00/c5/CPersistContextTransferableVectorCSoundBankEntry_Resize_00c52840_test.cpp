// Behaviour test for 0x00C52840 CCodaEAX::Create (R-WFM4-1): the row text below is pasted verbatim and compiled against the engine
// headers it uses (CCodaEAX.h, CEAXListener.h, CodaEnvironment.h); its three callees are instrumented stubs that log the call order.
// Checks: m_EnvState holds the 27 default reverb values before CreateEAXListener runs and the other members are untouched; a
// CreateEAXListener error is returned as is with no listener or change-list call; on success the listener gets (slot 0,
// EAXREVERB_ROOM, -10000, 4 bytes, an out pointer preset to null), the change list it hands back goes to ProcessChanges with no
// source, and 0 is returned.
#include <stdio.h>
#include <string.h>
#define private public
// ---- row text (rebuild/src/compiled/00/c5/CPersistContextTransferableVectorCSoundBankEntry_Resize_00c52840.cpp), verbatim ----
// 00c52840 CCodaEAX::Create
// Leaf: ?Create@CCodaEAX@@QAEHXZ
// GameCODA 2.10 CodaEAX.obj (SDK symbol, Codex pass 30): the software-EAX context resets its environment state to the default
// reverb (CENVIRONMENT, 27 dwords built on the stack, then copied to m_EnvState +0x08), creates the translation listener
// (CreateEAXListener 0x00C4E2F0) and, when that succeeds, mutes the FX slot 0 room (EAXREVERB_ROOM, -10000 mB) through the
// listener (0x00C68F90; landed spelling kept, no SDK / PDB record of its own yet) and processes the change list for the
// listener (ProcessChanges 0x00C51A20 with no source). Returns the CreateEAXListener error, else 0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C52840, 311 bytes; caller 0x00C3DF10.
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::Create()
{
    CENVIRONMENT env;
    env.vReflectionsPan.x = 0.0f;
    env.vReflectionsPan.y = 0.0f;
    env.vReflectionsPan.z = 0.0f;
    env.vReverbPan.x = 0.0f;
    env.vReverbPan.y = 0.0f;
    env.vReverbPan.z = 0.0f;
    env.iLevel = -1000;
    env.iLevelHF = -100;
    env.iLevelLF = 0;
    env.fDecayTime = 1.49f;
    env.fDecayHFRatio = 0.83f;
    env.fDecayLFRatio = 1.0f;
    env.iReflections = -2602;
    env.fReflectionsDelay = 0.007f;
    env.iReverb = 200;
    env.fReverbDelay = 0.011f;
    env.fSize = 7.5f;
    env.fDiffusion = 1.0f;
    env.fDensity = 1.0f;
    env.fEchoTime = 0.25f;
    env.fEchoDepth = 0.0f;
    env.fModulationTime = 0.25f;
    env.fModulationDepth = 0.0f;
    env.uiHFReference = 5000;
    env.uiLFReference = 250;
    env.fRolloff = 0.0f;
    env.iAirAbsorptionHF = -5;
    m_EnvState = env;

    int Error = CreateEAXListener();
    if (Error == 0) {
        _CHANGES* lpChanges = 0;
        long lRoom = -10000;
        m_pEAXListener->SetEffectProperty_00c68f90(0, EAXREVERB_ROOM, &lRoom, sizeof(long), &lpChanges);
        ProcessChanges(lpChanges, 0);
        return 0;
    }
    return Error;
}
// ---- end of row text ----
#undef private

static char g_order[8];
static int g_n;
static int g_createResult;
static bool g_envReadyAtCreate;
static CCodaEAX* g_this;
static unsigned long g_slot, g_property, g_size;
static long g_value;
static bool g_outWasNull;
static CEAXListener* g_listenerThis;
static _CHANGES* g_processed;
static EAXSOURCE_tag* g_processedSource;
static double g_changesStorage[4];
static _CHANGES* const g_changes = reinterpret_cast<_CHANGES*>(g_changesStorage);

static bool envDefaults(const CENVIRONMENT& e)
{
    return e.vReflectionsPan.x == 0 && e.vReflectionsPan.y == 0 && e.vReflectionsPan.z == 0 &&
           e.vReverbPan.x == 0 && e.vReverbPan.y == 0 && e.vReverbPan.z == 0 &&
           e.iLevel == -1000 && e.iLevelHF == -100 && e.iLevelLF == 0 && e.fDecayTime == 1.49f &&
           e.fDecayHFRatio == 0.83f && e.fDecayLFRatio == 1.0f && e.iReflections == -2602 &&
           e.fReflectionsDelay == 0.007f && e.iReverb == 200 && e.fReverbDelay == 0.011f && e.fSize == 7.5f &&
           e.fDiffusion == 1.0f && e.fDensity == 1.0f && e.fEchoTime == 0.25f && e.fEchoDepth == 0 &&
           e.fModulationTime == 0.25f && e.fModulationDepth == 0 && e.uiHFReference == 5000 && e.uiLFReference == 250 &&
           e.fRolloff == 0 && e.iAirAbsorptionHF == -5;
}
int CCodaEAX::CreateEAXListener()
{
    g_order[g_n++] = 'C'; g_envReadyAtCreate = (this == g_this) && envDefaults(m_EnvState);
    return g_createResult;
}
long CEAXListener::SetEffectProperty_00c68f90(unsigned long slot, unsigned long property, const void* value, unsigned long size, _CHANGES** events)
{
    g_order[g_n++] = 'S'; g_listenerThis = this; g_slot = slot; g_property = property; g_size = size;
    g_value = *(const long*)value; g_outWasNull = (*events == 0); *events = g_changes;
    return 0;
}
void CCodaEAX::ProcessChanges(_CHANGES* lpChanges, EAXSOURCE_tag* source)
{
    g_order[g_n++] = 'P'; g_processed = lpChanges; g_processedSource = source;
}

static double g_listener[(sizeof(CEAXListener) + sizeof(double) - 1) / sizeof(double)];

static bool run(int createResult, unsigned char fill)
{
    static double storage[(sizeof(CCodaEAX) + sizeof(double) - 1) / sizeof(double)];
    memset(storage, fill, sizeof(storage));
    CCodaEAX* eax = reinterpret_cast<CCodaEAX*>(storage);
    eax->m_pEAXListener = reinterpret_cast<CEAXListener*>(g_listener);
    unsigned char before[sizeof(storage)]; memcpy(before, storage, sizeof(storage));
    g_this = eax; g_n = 0; memset(g_order, 0, sizeof(g_order)); g_createResult = createResult; g_envReadyAtCreate = false;
    g_listenerThis = 0; g_processed = 0; g_processedSource = (EAXSOURCE_tag*)1; g_slot = g_property = g_size = 99; g_value = 0; g_outWasNull = false;
    int r = eax->Create();
    // every member outside m_EnvState (+0x08, 0x6c bytes) is left as it was
    bool ok = memcmp(before, storage, 0x08) == 0 && memcmp(before + 0x74, (unsigned char*)storage + 0x74, sizeof(storage) - 0x74) == 0;
    ok = ok && (char*)&eax->m_EnvState - (char*)eax == 0x08 && sizeof(CENVIRONMENT) == 0x6c && envDefaults(eax->m_EnvState) && g_envReadyAtCreate;
    if (createResult != 0)
        return ok && r == createResult && strcmp(g_order, "C") == 0;
    return ok && r == 0 && strcmp(g_order, "CSP") == 0 && g_listenerThis == eax->m_pEAXListener && g_slot == 0 &&
           g_property == EAXREVERB_ROOM && g_property == 5 && g_value == -10000 && g_size == 4 && g_outWasNull &&
           g_processed == g_changes && g_processedSource == 0;
}

int main()
{
    if (!run(0, 0x5a) || !run(0, 0xa5)) { puts("00c52840_TEST FAIL success path"); return 1; }
    if (!run(7, 0x5a) || !run(-3, 0xa5)) { puts("00c52840_TEST FAIL error path"); return 2; }
    puts("00c52840_TEST PASS");
    return 0;
}
