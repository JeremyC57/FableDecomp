// Behaviour test for 0x00C51F50 CCodaEAX::SetEAX4Buffer (R-WFM4-1). The test links the row object: it sees only the engine header
// declarations (FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY, without the inline opt-in), so the lane links the row's /O2 object, whose
// SetEAX4Buffer and pick-any SetEAX4Source copy are the code under test. An explicit instantiation (which skips access checks) takes the
// private member's address, so the calls go to the row's own ?SetEAX4Buffer@CCodaEAX@@AAEHIPAUEAXSOURCE_tag@@PAXII@Z. The externals
// CEAXBuffer::EAX4Source and CCodaEAX::ProcessChanges are instrumented stubs (receiver, arguments, call counts, return code).
// Checks, per property: the cached EAXSOURCE_tag field after the call, whether the change was forwarded (EAX4Source on the source's
// lpEAXBuffer with the caller's property, value and size, then ProcessChanges on the same CCodaEAX with the source when it returns 0),
// the return code (the EAX4Source result, 0 when unchanged, -4 for an unknown property or a null source), the deferred bit
// (0x80000000) ignored by the switch, the send / occlusion-send / exclusion-send / all-send loops (slot 0, whole records only), the
// active FX slot GUID list (at most 2, size checks) and the ALLPARAMETERS / ROLLOFFFACTOR out-of-line forwards.
// Source of the scenarios: Codex (account B) park50 fixture, moved onto the real headers by P50EAX (no fixture-defined CCodaEAX
// member, no constructed CCodaEAX / CEAXBuffer: both live in raw storage, so no vtable or destructor stubs are needed).
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXBuffer.h"

typedef int (CCodaEAX::*SetBufferProperty)(unsigned int, EAXSOURCE_tag*, void*, unsigned int, unsigned int);
static SetBufferProperty setBufferProperty;
template<SetBufferProperty F> struct TakeSetEAX4Buffer {
    TakeSetEAX4Buffer() { setBufferProperty = F; }
    static TakeSetEAX4Buffer instance;
};
template<SetBufferProperty F> TakeSetEAX4Buffer<F> TakeSetEAX4Buffer<F>::instance;
template struct TakeSetEAX4Buffer<&CCodaEAX::SetEAX4Buffer>;

static int failed;
#define CHECK(expr) do { if (!(expr)) { printf("line %d: %s\n", __LINE__, #expr); ++failed; } } while (0)

static unsigned int calls, commits;
static unsigned int expectedProperty, expectedSize;
static void* expectedValue;
static EAXSOURCE_tag* expectedSource;
static CCodaEAX* expectedManager;
static int bufferResult;
static _CHANGES changes;

int CEAXBuffer::EAX4Source(unsigned long property, void* value, unsigned long size, _CHANGES** out)
{
    CHECK(this == expectedSource->lpEAXBuffer);
    CHECK(property == expectedProperty && value == expectedValue && size == expectedSize);
    ++calls;
    *out = &changes;
    return bufferResult;
}

void CCodaEAX::ProcessChanges(_CHANGES* result, EAXSOURCE_tag* source)
{
    CHECK(this == expectedManager && source == expectedSource && result == &changes);
    ++commits;
}

static void exercise(CCodaEAX& m, EAXSOURCE_tag* s, unsigned int property, void* value,
                     unsigned int size, bool forwarded, int reply = 0)
{
    expectedSource = s;
    expectedManager = &m;
    expectedProperty = property;
    expectedValue = value;
    expectedSize = size;
    calls = commits = 0;
    bufferResult = reply;
    int result = (m.*setBufferProperty)(property, s, value, size, 7);
    CHECK(result == (forwarded && !s ? -4 : forwarded ? reply : 0));
    CHECK(calls == (forwarded && s ? 1u : 0u));
    CHECK(commits == (forwarded && s && reply == 0 ? 1u : 0u));
}

template<class T>
static void scalar(CCodaEAX& m, EAXSOURCE_tag& s, unsigned int property,
                   T EAXSOURCEPROPERTIES::*member, T value)
{
    EAXSOURCEPROPERTIES expected = s.eax4SourceProp;
    expected.*member = value;
    exercise(m, &s, property, &value, sizeof(value), true);
    CHECK(memcmp(&s.eax4SourceProp, &expected, sizeof(expected)) == 0);
    exercise(m, &s, property | 0x80000000u, &value, sizeof(value), false);
    value += static_cast<T>(1);
    exercise(m, &s, property | 0x80000000u, &value, sizeof(value), true, -7);
    CHECK(s.eax4SourceProp.*member == value);
}

static void sendCases(CCodaEAX& m, EAXSOURCE_tag& s)
{
    EAXSOURCESENDPROPERTIES sends[2];
    memset(sends, 0, sizeof(sends));
    exercise(m, &s, EAXSOURCE_SENDPARAMETERS, sends, 0, true);
    exercise(m, &s, EAXSOURCE_SENDPARAMETERS, sends, sizeof(sends), false);
    sends[0].lSend = 13; sends[1].lSendHF = 7;
    exercise(m, &s, EAXSOURCE_SENDPARAMETERS, sends, sizeof(sends), true);
    CHECK(s.eax4SourceSendProp[0].lSend == 0 && s.eax4SourceSendProp[0].lSendHF == 7);
    CHECK(s.eax4SourceSendProp[1].lSendHF == 0);
    EAXSOURCEALLSENDPROPERTIES all;
    memset(&all, 0, sizeof(all));
    exercise(m, &s, EAXSOURCE_ALLSENDPARAMETERS, &all, 0, false);
    for (int i = 0; i != 8; ++i) {
        switch (i) {
        case 0: all.lOcclusion = -40; break;
        case 1: all.flOcclusionLFRatio = 0.5f; break;
        case 2: all.flOcclusionRoomRatio = 0.25f; break;
        case 3: all.flOcclusionDirectRatio = 0.125f; break;
        case 4: all.lExclusion = -20; break;
        case 5: all.flExclusionLFRatio = 0.75f; break;
        case 6: all.lSend = -8; break;
        case 7: all.lSendHF = -9; break;
        }
        exercise(m, &s, EAXSOURCE_ALLSENDPARAMETERS, &all, sizeof(all), true);
        exercise(m, &s, EAXSOURCE_ALLSENDPARAMETERS, &all, sizeof(all), false);
    }
    EAXSOURCEOCCLUSIONSENDPROPERTIES oc = s.eax4SourceOcclusionSendProp[0];
    exercise(m, &s, EAXSOURCE_OCCLUSIONSENDPARAMETERS, &oc, 0, false);
    for (int j = 0; j != 4; ++j) {
        if (j == 0) oc.lOcclusion = 15;
        if (j == 1) oc.flOcclusionLFRatio = 2.0f;
        if (j == 2) oc.flOcclusionRoomRatio = 4.0f;
        if (j == 3) oc.flOcclusionDirectRatio = 8.0f;
        exercise(m, &s, EAXSOURCE_OCCLUSIONSENDPARAMETERS, &oc, sizeof(oc), true);
        exercise(m, &s, EAXSOURCE_OCCLUSIONSENDPARAMETERS, &oc, sizeof(oc), false);
    }
    EAXSOURCEEXCLUSIONSENDPROPERTIES ex = s.eax4SourceExclusionSendProp[0];
    exercise(m, &s, EAXSOURCE_EXCLUSIONSENDPARAMETERS, &ex, 0, true);
    exercise(m, &s, EAXSOURCE_EXCLUSIONSENDPARAMETERS, &ex, sizeof(ex), true);
    ex.lExclusion = 17;
    exercise(m, &s, EAXSOURCE_EXCLUSIONSENDPARAMETERS, &ex, sizeof(ex), true);
    ex.flExclusionLFRatio = 0.125f;
    exercise(m, &s, EAXSOURCE_EXCLUSIONSENDPARAMETERS, &ex, sizeof(ex), true);
    CHECK(s.eax4SourceExclusionSendProp[0].lExclusion == 17);
    CHECK(s.eax4SourceExclusionSendProp[0].flExclusionLFRatio == 0.125f);
}

// A trailing partial send is ignored; the SDK input size is in bytes.
static void partialRecordCases(CCodaEAX& m, EAXSOURCE_tag& s)
{
    EAXSOURCESENDPROPERTIES records[2];
    memset(records, 0, sizeof(records));
    records[0].lSend = 41;
    records[1].lSend = 72;
    s.eax4SourceSendProp[1].lSend = 19;
    exercise(m, &s, EAXSOURCE_SENDPARAMETERS, records, sizeof(records) - 1, true);
    CHECK(s.eax4SourceSendProp[0].lSend == 41 && s.eax4SourceSendProp[1].lSend == 19);
    exercise(m, &s, EAXSOURCE_SENDPARAMETERS, records, sizeof(records) - 1, false);

    // The scalar cases store equal values too. A sign change on zero is visible
    // in the property record even though the floating point comparison is equal.
    float positive = 0.0f;
    float negative = -0.0f;
    s.eax4SourceProp.flDopplerFactor = positive;
    exercise(m, &s, EAXSOURCE_DOPPLERFACTOR, &negative, sizeof(negative), false);
    CHECK(memcmp(&s.eax4SourceProp.flDopplerFactor, &negative, sizeof(negative)) == 0);
}

static void slotCases(CCodaEAX& m, EAXSOURCE_tag& s)
{
    GUID slots[3];
    memset(slots, 0, sizeof(slots));
    exercise(m, &s, EAXSOURCE_ACTIVEFXSLOTID, 0, sizeof(GUID), true);
    exercise(m, &s, EAXSOURCE_ACTIVEFXSLOTID, slots, sizeof(GUID)-1, true);
    exercise(m, &s, EAXSOURCE_ACTIVEFXSLOTID, slots, sizeof(GUID), false);
    slots[0].Data1 = 123; slots[1].Data2 = 456; slots[2].Data3 = 789;
    exercise(m, &s, EAXSOURCE_ACTIVEFXSLOTID, slots, sizeof(slots), true);
    CHECK(memcmp(slots, s.eax4SourceActiveFXSlotID, 2 * sizeof(GUID)) == 0);
    slots[2].Data4[7] = 5;
    exercise(m, &s, EAXSOURCE_ACTIVEFXSLOTID, slots, sizeof(slots), false);
}

int main()
{
    static double managerStorage[(sizeof(CCodaEAX) + sizeof(double) - 1) / sizeof(double)];
    static double bufferStorage[(sizeof(CEAXBuffer) + sizeof(double) - 1) / sizeof(double)];
    if (!setBufferProperty) { puts("00c51f50_TEST FAIL access"); return 1; }
    CCodaEAX& manager = *reinterpret_cast<CCodaEAX*>(managerStorage);
    EAXSOURCE_tag s;
    memset(&s, 0, sizeof(s));
    s.lpEAXBuffer = bufferStorage;
    exercise(manager, 0, EAXSOURCE_NONE, 0, 0, true);
    exercise(manager, &s, EAXSOURCE_NONE, 0, 0, true, 12);
    exercise(manager, &s, 0x81234567u, 0, 0, true, -18);
    EAXSOURCEPROPERTIES all;
    memset(&all, 0, sizeof(all)); all.lDirect = 307;
    exercise(manager, &s, EAXSOURCE_ALLPARAMETERS, &all, sizeof(all), true, 2);
    exercise(manager, &s, EAXSOURCE_ALLPARAMETERS, &all, sizeof(all), false);
    CHECK(memcmp(&s.eax4SourceProp, &all, sizeof(all)) == 0);
    EAXOBSTRUCTIONPROPERTIES obstruction;
    memset(&obstruction, 0, sizeof(obstruction)); obstruction.lObstruction = -53;
    exercise(manager, &s, EAXSOURCE_OBSTRUCTIONPARAMETERS, &obstruction, sizeof(obstruction), true);
    exercise(manager, &s, EAXSOURCE_OBSTRUCTIONPARAMETERS, &obstruction, sizeof(obstruction), false);
    EAXOCCLUSIONPROPERTIES occlusion;
    memset(&occlusion, 0, sizeof(occlusion)); occlusion.lOcclusion = -53;
    exercise(manager, &s, EAXSOURCE_OCCLUSIONPARAMETERS, &occlusion, sizeof(occlusion), true);
    exercise(manager, &s, EAXSOURCE_OCCLUSIONPARAMETERS, &occlusion, sizeof(occlusion), false);
    EAXEXCLUSIONPROPERTIES exclusion;
    memset(&exclusion, 0, sizeof(exclusion)); exclusion.lExclusion = -53;
    exercise(manager, &s, EAXSOURCE_EXCLUSIONPARAMETERS, &exclusion, sizeof(exclusion), true);
    exercise(manager, &s, EAXSOURCE_EXCLUSIONPARAMETERS, &exclusion, sizeof(exclusion), false);
    scalar(manager, s, EAXSOURCE_DIRECT, &EAXSOURCEPROPERTIES::lDirect, -19L);
    scalar(manager, s, EAXSOURCE_DIRECTHF, &EAXSOURCEPROPERTIES::lDirectHF, -19L);
    scalar(manager, s, EAXSOURCE_ROOM, &EAXSOURCEPROPERTIES::lRoom, -19L);
    scalar(manager, s, EAXSOURCE_ROOMHF, &EAXSOURCEPROPERTIES::lRoomHF, -19L);
    scalar(manager, s, EAXSOURCE_OBSTRUCTION, &EAXSOURCEPROPERTIES::lObstruction, -19L);
    scalar(manager, s, EAXSOURCE_OBSTRUCTIONLFRATIO, &EAXSOURCEPROPERTIES::flObstructionLFRatio, 0.25f);
    scalar(manager, s, EAXSOURCE_OCCLUSION, &EAXSOURCEPROPERTIES::lOcclusion, -19L);
    scalar(manager, s, EAXSOURCE_OCCLUSIONLFRATIO, &EAXSOURCEPROPERTIES::flOcclusionLFRatio, 0.25f);
    scalar(manager, s, EAXSOURCE_OCCLUSIONROOMRATIO, &EAXSOURCEPROPERTIES::flOcclusionRoomRatio, 0.25f);
    scalar(manager, s, EAXSOURCE_OCCLUSIONDIRECTRATIO, &EAXSOURCEPROPERTIES::flOcclusionDirectRatio, 0.25f);
    scalar(manager, s, EAXSOURCE_EXCLUSION, &EAXSOURCEPROPERTIES::lExclusion, -19L);
    scalar(manager, s, EAXSOURCE_EXCLUSIONLFRATIO, &EAXSOURCEPROPERTIES::flExclusionLFRatio, 0.25f);
    scalar(manager, s, EAXSOURCE_OUTSIDEVOLUMEHF, &EAXSOURCEPROPERTIES::lOutsideVolumeHF, -19L);
    scalar(manager, s, EAXSOURCE_DOPPLERFACTOR, &EAXSOURCEPROPERTIES::flDopplerFactor, 0.25f);
    scalar(manager, s, EAXSOURCE_ROLLOFFFACTOR, &EAXSOURCEPROPERTIES::flRolloffFactor, 0.25f);
    scalar(manager, s, EAXSOURCE_ROOMROLLOFFFACTOR, &EAXSOURCEPROPERTIES::flRoomRolloffFactor, 0.25f);
    scalar(manager, s, EAXSOURCE_AIRABSORPTIONFACTOR, &EAXSOURCEPROPERTIES::flAirAbsorptionFactor, 0.25f);
    scalar(manager, s, EAXSOURCE_FLAGS, &EAXSOURCEPROPERTIES::ulFlags, 321UL);
    sendCases(manager, s);
    slotCases(manager, s);
    partialRecordCases(manager, s);
    if (failed) return 1;
    puts("00c51f50_TEST PASS");
    return 0;
}
