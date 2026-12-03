// Behaviour test for 0x00C597E0 CSalBaseVoice::EAXSet (R-WFM4-1). The test links the row object (it only declares EAXSet, so the
// self-contained link fails and the lane links the row's /O2 object) and calls it non-virtually, so the row's own
// ?EAXSet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z runs. It is compiled on the same engine headers and opt-ins as the row.
// The voice lives in raw storage with an instrumented vtable whose slot 4 (+0x10, CSalVoice::IsSoftware) answers from a flag;
// m_pEAXSource (protected) and the CODA context's m_EAX (private) are reached through explicit instantiations (which skip access
// checks); CCodaEAX::SetEAX4Source is an instrumented stub.
// Checks: a hardware voice (IsSoftware false) returns -9 and makes no EAX call; a software voice forwards (property, value, size,
// m_pEAXSource) to SetEAX4Source on CODA's m_EAX, ignores the property-set GUID and returns its result unchanged; IsSoftware is
// asked once per call, on this voice.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODAEAX_VOICE_SET_PASS30
#include "engine/CSalBaseVoice.h"
#include "engine/CCodaContext.h"
#include "engine/CCodaEAX.h"

typedef EAXSOURCE_tag* CSalBaseVoice::*VoiceSourceField;
typedef CCodaEAX* CCodaContext::*ContextEAXField;
static VoiceSourceField g_voiceSource;
static ContextEAXField g_contextEAX;
template<VoiceSourceField V, ContextEAXField C> struct TakeFields {
    TakeFields() { g_voiceSource = V; g_contextEAX = C; }
    static TakeFields instance;
};
template<VoiceSourceField V, ContextEAXField C> TakeFields<V, C> TakeFields<V, C>::instance;
template struct TakeFields<&CSalBaseVoice::m_pEAXSource, &CCodaContext::m_EAX>;

CCodaContext CODA;
// The global context's implicit vtable brings the class operator delete (CodaFree); nothing here frees, which the checks confirm.
static int g_frees;
extern "C" void __cdecl CodaFree(void*) { ++g_frees; }

static int g_isSoftwareCalls, g_setCalls;
static bool g_software;
static const void* g_isSoftwareThis;
static CCodaEAX* g_setThis;
static unsigned int g_property, g_size;
static void* g_value;
static EAXSOURCE_tag* g_source;
static int g_setResult;

int CCodaEAX::SetEAX4Source(unsigned int property, void* value, unsigned int size, EAXSOURCE_tag* source)
{
    ++g_setCalls; g_setThis = this; g_property = property; g_value = value; g_size = size; g_source = source;
    return g_setResult;
}

// The instrumented slot 4: a thiscall member, as the vtable call expects (ecx = the voice, no arguments, bool in al).
struct VoiceSlots { bool IsSoftwareSlot() const; };
bool VoiceSlots::IsSoftwareSlot() const { ++g_isSoftwareCalls; g_isSoftwareThis = this; return g_software; }
union SlotAddress { bool (VoiceSlots::*member)() const; void* code; };
static void* g_vtable[17];

int main()
{
    SlotAddress slot; slot.member = &VoiceSlots::IsSoftwareSlot;
    g_vtable[4] = slot.code;
    static double voiceStorage[(sizeof(CSalBaseVoice) + sizeof(double) - 1) / sizeof(double)];
    static double eaxStorage[(sizeof(CCodaEAX) + sizeof(double) - 1) / sizeof(double)];
    memset(voiceStorage, 0, sizeof(voiceStorage));
    *reinterpret_cast<void***>(voiceStorage) = g_vtable;
    CSalBaseVoice* voice = reinterpret_cast<CSalBaseVoice*>(voiceStorage);
    CCodaEAX* eax = reinterpret_cast<CCodaEAX*>(eaxStorage);
    EAXSOURCE_tag* source = reinterpret_cast<EAXSOURCE_tag*>(eaxStorage + 1);
    if (!g_voiceSource || !g_contextEAX) { puts("00c597e0_TEST FAIL access"); return 1; }
    if ((char*)&(voice->*g_voiceSource) - (char*)voice != 0x50) { puts("00c597e0_TEST FAIL layout"); return 1; }
    voice->*g_voiceSource = source;
    CODA.*g_contextEAX = eax;
    long value = -2500;
    static const GUID set = { 0x12345678, 0x1234, 0x5678, { 1, 2, 3, 4, 5, 6, 7, 8 } };

    g_software = false; g_setResult = 0;
    int r = voice->CSalBaseVoice::EAXSet(&set, EAXSOURCE_ROOM, &value, sizeof(value));
    if (r != -9 || g_isSoftwareCalls != 1 || g_isSoftwareThis != (void*)voice || g_setCalls != 0) { puts("00c597e0_TEST FAIL hardware"); return 2; }

    g_software = true; g_setResult = 7;
    r = voice->CSalBaseVoice::EAXSet(&set, EAXSOURCE_ROOM, &value, sizeof(value));
    if (r != 7 || g_isSoftwareCalls != 2 || g_setCalls != 1 || g_setThis != eax || g_property != EAXSOURCE_ROOM || g_value != &value ||
        g_size != sizeof(value) || g_source != source) { puts("00c597e0_TEST FAIL software"); return 3; }

    g_setResult = -4;
    r = voice->CSalBaseVoice::EAXSet(0, EAXSOURCE_DIRECT | 0x80000000, &value, 4);
    if (r != -4 || g_setCalls != 2 || g_property != (EAXSOURCE_DIRECT | 0x80000000u)) { puts("00c597e0_TEST FAIL result"); return 4; }
    if (g_frees != 0) { puts("00c597e0_TEST FAIL free"); return 5; }
    puts("00c597e0_TEST PASS");
    return 0;
}
