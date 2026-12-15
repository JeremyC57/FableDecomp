// Shared behaviour-test fixture of the GameCODA 2.10 EAX4Translation.obj rows (CEAXListener context setters, CommitEAX3, EAX4Context; advisor
// kit r06). Included by a test after its row unit, which it compiles with FABLE_TEST_CEAXLISTENER_ACCESS so that the header's
// `friend struct CEAXListenerTestAccess` lets the test reach the private setters. It supplies the eaxguids.obj GUID values (EAX 4.0 SDK) and
// zero-filled listener storage (no constructor runs: the setters touch only plain data members).
#include <stdio.h>
#include <string.h>
#include <float.h>
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0 = {0xc4d79f1e, 0xf1ac, 0x436b, {0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x04, 0x54, 0x69}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1 = {0x08c00e96, 0x74be, 0x4491, {0x93, 0xaa, 0xe8, 0xad, 0x35, 0xa4, 0x91, 0x17}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2 = {0x1d433b88, 0xf0f6, 0x4637, {0x91, 0x9f, 0x60, 0xe7, 0xe0, 0x6b, 0x5e, 0xdd}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3 = {0xefff08ea, 0xc7d8, 0x44ab, {0x93, 0xad, 0x6d, 0xbd, 0x5f, 0x91, 0x00, 0x64}};
extern "C" const GUID EAX_NULL_GUID = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
extern "C" const GUID EAX_REVERB_EFFECT = {0x0cf95c8f, 0xa3cc, 0x4849, {0xb0, 0xb6, 0x83, 0x2e, 0xcc, 0x18, 0x22, 0xdf}};
static int g_fails = 0;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("check failed line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> union EaxStorage {
    double align;
    unsigned char data[sizeof(T)];
    T& reset() { memset(data, 0, sizeof data); return *reinterpret_cast<T*>(data); }
};
static const GUID* EaxSlotGuid(int slot)
{
    static const GUID* const guids[5] = {&EAXPROPERTYID_EAX40_FXSlot0, &EAXPROPERTYID_EAX40_FXSlot1, &EAXPROPERTYID_EAX40_FXSlot2,
                                         &EAXPROPERTYID_EAX40_FXSlot3, &EAX_NULL_GUID};
    return guids[slot];
}
// Primary slot 0..3, or 4 = none; `reverb` loads EAX_REVERB_EFFECT into it, `enabled` sets its environment flag.
static void EaxSetPrimary(CEAXListener& l, int slot, bool reverb, bool enabled)
{
    l.m_ListenerSlotID = slot == 4 ? ~0ul : (unsigned long)slot;
    if (slot != 4) {
        l.m_Source.eax4FXSlot[slot].guidLoadEffect = reverb ? EAX_REVERB_EFFECT : EAX_NULL_GUID;
        l.m_Source.eax4FXSlot[slot].ulFlags = enabled ? 1 : 0;
    }
}
