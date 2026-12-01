#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _MSC_VER
#define __cdecl
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
// Expose the private SDK entry point to the fixture.
#define private public
// Leaf: ?SetEAX4Buffer@CCodaEAX@@AAEHIPAUEAXSOURCE_tag@@PAXII@Z
// Flags:
// 00c51f50 CCodaEAX::SetEAX4Buffer
// GameCODA debug symbols name the parameters and locals; lSlotID is zero in each send loop.
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXBuffer.h"
#undef private

int CCodaEAX::SetEAX4Source(unsigned int ulEAX4SourceProperty, void* lpValue,
                            unsigned int ulDataLength, EAXSOURCE_tag* source)
{
    int Error = -4;
    EAXSOURCE_tag* ALSource = source;
    if (ALSource) {
        _CHANGES* lpChanges;
        Error = static_cast<CEAXBuffer*>(ALSource->lpEAXBuffer)->EAX4Source(
            ulEAX4SourceProperty, lpValue, ulDataLength, &lpChanges);
        if (Error == 0)
            ProcessChanges(lpChanges, ALSource);
    }
    return Error;
}

int CCodaEAX::SetEAX4Buffer(unsigned int property, EAXSOURCE_tag* source, void* pValue,
                            unsigned int size, unsigned int iSWMixer)
{
    int ALErrorCode = 0;
    char bSetValue = 0;
    int lEAXVersion = 4;
    EAXSOURCE_tag* ALSource = source;
    int lSlotID;
    unsigned int ulSends;
    unsigned int ulGuids;
    unsigned int i;
    bSetValue = 1;
    switch (property & 0x7fffffff)
    {
    case EAXSOURCE_NONE:
        bSetValue = true;
        break;
    case EAXSOURCE_ALLPARAMETERS:
        bSetValue = memcmp(&ALSource->eax4SourceProp, pValue, sizeof(EAXSOURCEPROPERTIES));
        memcpy(&ALSource->eax4SourceProp, pValue, sizeof(EAXSOURCEPROPERTIES));
        if (bSetValue) {
            ALErrorCode = SetEAX4Source(property, pValue, size, source);
            bSetValue = 0;
        }
        break;
    case EAXSOURCE_OBSTRUCTIONPARAMETERS:
        bSetValue = memcmp(&ALSource->eax4SourceProp.lObstruction, pValue, sizeof(EAXOBSTRUCTIONPROPERTIES));
        memcpy(&ALSource->eax4SourceProp.lObstruction, pValue, sizeof(EAXOBSTRUCTIONPROPERTIES));
        break;
    case EAXSOURCE_OCCLUSIONPARAMETERS:
        bSetValue = memcmp(&ALSource->eax4SourceProp.lOcclusion, pValue, sizeof(EAXOCCLUSIONPROPERTIES));
        memcpy(&ALSource->eax4SourceProp.lOcclusion, pValue, sizeof(EAXOCCLUSIONPROPERTIES));
        break;
    case EAXSOURCE_EXCLUSIONPARAMETERS:
        bSetValue = memcmp(&ALSource->eax4SourceProp.lExclusion, pValue, sizeof(EAXEXCLUSIONPROPERTIES));
        memcpy(&ALSource->eax4SourceProp.lExclusion, pValue, sizeof(EAXEXCLUSIONPROPERTIES));
        break;
    case EAXSOURCE_DIRECT:
        bSetValue = ALSource->eax4SourceProp.lDirect != *(const long*)pValue;
        ALSource->eax4SourceProp.lDirect = *(const long*)pValue;
        break;
    case EAXSOURCE_DIRECTHF:
        bSetValue = ALSource->eax4SourceProp.lDirectHF != *(const long*)pValue;
        ALSource->eax4SourceProp.lDirectHF = *(const long*)pValue;
        break;
    case EAXSOURCE_ROOM:
        bSetValue = ALSource->eax4SourceProp.lRoom != *(const long*)pValue;
        ALSource->eax4SourceProp.lRoom = *(const long*)pValue;
        break;
    case EAXSOURCE_ROOMHF:
        bSetValue = ALSource->eax4SourceProp.lRoomHF != *(const long*)pValue;
        ALSource->eax4SourceProp.lRoomHF = *(const long*)pValue;
        break;
    case EAXSOURCE_OBSTRUCTION:
        bSetValue = ALSource->eax4SourceProp.lObstruction != *(const long*)pValue;
        ALSource->eax4SourceProp.lObstruction = *(const long*)pValue;
        break;
    case EAXSOURCE_OBSTRUCTIONLFRATIO:
        bSetValue = ALSource->eax4SourceProp.flObstructionLFRatio != *(const float*)pValue;
        ALSource->eax4SourceProp.flObstructionLFRatio = *(const float*)pValue;
        break;
    case EAXSOURCE_OCCLUSION:
        bSetValue = ALSource->eax4SourceProp.lOcclusion != *(const long*)pValue;
        ALSource->eax4SourceProp.lOcclusion = *(const long*)pValue;
        break;
    case EAXSOURCE_OCCLUSIONLFRATIO:
        bSetValue = ALSource->eax4SourceProp.flOcclusionLFRatio != *(const float*)pValue;
        ALSource->eax4SourceProp.flOcclusionLFRatio = *(const float*)pValue;
        break;
    case EAXSOURCE_OCCLUSIONROOMRATIO:
        bSetValue = ALSource->eax4SourceProp.flOcclusionRoomRatio != *(const float*)pValue;
        ALSource->eax4SourceProp.flOcclusionRoomRatio = *(const float*)pValue;
        break;
    case EAXSOURCE_OCCLUSIONDIRECTRATIO:
        bSetValue = ALSource->eax4SourceProp.flOcclusionDirectRatio != *(const float*)pValue;
        ALSource->eax4SourceProp.flOcclusionDirectRatio = *(const float*)pValue;
        break;
    case EAXSOURCE_EXCLUSION:
        bSetValue = ALSource->eax4SourceProp.lExclusion != *(const long*)pValue;
        ALSource->eax4SourceProp.lExclusion = *(const long*)pValue;
        break;
    case EAXSOURCE_EXCLUSIONLFRATIO:
        bSetValue = ALSource->eax4SourceProp.flExclusionLFRatio != *(const float*)pValue;
        ALSource->eax4SourceProp.flExclusionLFRatio = *(const float*)pValue;
        break;
    case EAXSOURCE_OUTSIDEVOLUMEHF:
        bSetValue = ALSource->eax4SourceProp.lOutsideVolumeHF != *(const long*)pValue;
        ALSource->eax4SourceProp.lOutsideVolumeHF = *(const long*)pValue;
        break;
    case EAXSOURCE_DOPPLERFACTOR:
        bSetValue = ALSource->eax4SourceProp.flDopplerFactor != *(const float*)pValue;
        ALSource->eax4SourceProp.flDopplerFactor = *(const float*)pValue;
        break;
    case EAXSOURCE_ROLLOFFFACTOR:
    {
        bSetValue = ALSource->eax4SourceProp.flRolloffFactor != *(const float*)pValue;
        ALSource->eax4SourceProp.flRolloffFactor = *(const float*)pValue;
        if (bSetValue) {
            ALErrorCode = SetEAX4Source(property, pValue, size, source);
            bSetValue = 0;
        }
        break;
    }
    case EAXSOURCE_ROOMROLLOFFFACTOR:
        bSetValue = ALSource->eax4SourceProp.flRoomRolloffFactor != *(const float*)pValue;
        ALSource->eax4SourceProp.flRoomRolloffFactor = *(const float*)pValue;
        break;
    case EAXSOURCE_AIRABSORPTIONFACTOR:
        bSetValue = ALSource->eax4SourceProp.flAirAbsorptionFactor != *(const float*)pValue;
        ALSource->eax4SourceProp.flAirAbsorptionFactor = *(const float*)pValue;
        break;
    case EAXSOURCE_FLAGS:
        bSetValue = ALSource->eax4SourceProp.ulFlags != *(const unsigned long*)pValue;
        ALSource->eax4SourceProp.ulFlags = *(const unsigned long*)pValue;
        break;
    case EAXSOURCE_SENDPARAMETERS:
    {
        ulSends = size / sizeof(EAXSOURCESENDPROPERTIES);
        for (i = 0; i < ulSends; ++i)
        {
            bSetValue = false;
            for (i = 0; i < ulSends; ++i)
            {
                lSlotID = 0;
                if (ALSource->eax4SourceSendProp[lSlotID].lSend != static_cast<const EAXSOURCESENDPROPERTIES*>(pValue)[i].lSend
                    || ALSource->eax4SourceSendProp[lSlotID].lSendHF !=
                        static_cast<const EAXSOURCESENDPROPERTIES*>(pValue)[i].lSendHF)
                {
                    ALSource->eax4SourceSendProp[lSlotID].lSend = static_cast<const EAXSOURCESENDPROPERTIES*>(pValue)[i].lSend;
                    ALSource->eax4SourceSendProp[lSlotID].lSendHF =
                        static_cast<const EAXSOURCESENDPROPERTIES*>(pValue)[i].lSendHF;
                    bSetValue = true;
                }
            }
        }
        break;
    }
    case EAXSOURCE_ALLSENDPARAMETERS:
    {
        ulSends = size / sizeof(EAXSOURCEALLSENDPROPERTIES);
        bSetValue = false;
        for (i = 0; i < ulSends; ++i)
        {
            lSlotID = 0;

            if (ALSource->eax4SourceOcclusionSendProp[lSlotID].lOcclusion !=
                static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lOcclusion
               
                    || ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionLFRatio !=
                        static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flOcclusionLFRatio
               
                    || ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionRoomRatio !=
                        static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flOcclusionRoomRatio
               
                    || ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionDirectRatio !=
                        static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flOcclusionDirectRatio
               
                    || ALSource->eax4SourceExclusionSendProp[lSlotID].lExclusion !=
                        static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lExclusion
               
                    || ALSource->eax4SourceExclusionSendProp[lSlotID].flExclusionLFRatio !=
                        static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flExclusionLFRatio
                || ALSource->eax4SourceSendProp[lSlotID].lSend !=
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lSend
                || ALSource->eax4SourceSendProp[lSlotID].lSendHF !=
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lSendHF)
            {
                ALSource->eax4SourceOcclusionSendProp[lSlotID].lOcclusion =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lOcclusion;
                ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionLFRatio =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flOcclusionLFRatio;
                ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionRoomRatio =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flOcclusionRoomRatio;
                ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionDirectRatio =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flOcclusionDirectRatio;
                ALSource->eax4SourceExclusionSendProp[lSlotID].lExclusion =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lExclusion;
                ALSource->eax4SourceExclusionSendProp[lSlotID].flExclusionLFRatio =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].flExclusionLFRatio;
                ALSource->eax4SourceSendProp[lSlotID].lSend = static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lSend;
                ALSource->eax4SourceSendProp[lSlotID].lSendHF =
                    static_cast<const EAXSOURCEALLSENDPROPERTIES*>(pValue)[i].lSendHF;
                bSetValue = true;
            }
        }
        break;
    }
    case EAXSOURCE_OCCLUSIONSENDPARAMETERS:
    {
        ulSends = size / sizeof(EAXSOURCEOCCLUSIONSENDPROPERTIES);
        bSetValue = false;
        for (i = 0; i < ulSends; ++i)
        {
            lSlotID = 0;

            if (ALSource->eax4SourceOcclusionSendProp[lSlotID].lOcclusion !=
                static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].lOcclusion
               
                    || ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionLFRatio !=
                        static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].flOcclusionLFRatio
               
                    || ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionRoomRatio !=
                        static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].flOcclusionRoomRatio
               
                    || ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionDirectRatio !=
                        static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].flOcclusionDirectRatio)
            {
                ALSource->eax4SourceOcclusionSendProp[lSlotID].lOcclusion =
                    static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].lOcclusion;
                ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionLFRatio =
                    static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].flOcclusionLFRatio;
                ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionRoomRatio =
                    static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].flOcclusionRoomRatio;
                ALSource->eax4SourceOcclusionSendProp[lSlotID].flOcclusionDirectRatio =
                    static_cast<const EAXSOURCEOCCLUSIONSENDPROPERTIES*>(pValue)[i].flOcclusionDirectRatio;
                bSetValue = true;
            }
        }
        break;
    }
    case EAXSOURCE_EXCLUSIONSENDPARAMETERS:
    {
        ulSends = size / sizeof(EAXSOURCEEXCLUSIONSENDPROPERTIES);
        for (i = 0; i < ulSends; ++i)
        {
            lSlotID = 0;

            if (ALSource->eax4SourceExclusionSendProp[lSlotID].lExclusion !=
                static_cast<const EAXSOURCEEXCLUSIONSENDPROPERTIES*>(pValue)[i].lExclusion
                || ALSource->eax4SourceExclusionSendProp[lSlotID].flExclusionLFRatio !=
                    static_cast<const EAXSOURCEEXCLUSIONSENDPROPERTIES*>(pValue)[i].flExclusionLFRatio)
            {
                ALSource->eax4SourceExclusionSendProp[lSlotID].lExclusion =
                    static_cast<const EAXSOURCEEXCLUSIONSENDPROPERTIES*>(pValue)[i].lExclusion;
                ALSource->eax4SourceExclusionSendProp[lSlotID].flExclusionLFRatio =
                    static_cast<const EAXSOURCEEXCLUSIONSENDPROPERTIES*>(pValue)[i].flExclusionLFRatio;
            }
        }
        break;
    }
    case EAXSOURCE_ACTIVEFXSLOTID:
        if (pValue && size >= sizeof(GUID))
        {
            ulGuids = size / sizeof(GUID);
            bSetValue = false;
            for (i = 0; i < (ulGuids < EAX_MAX_ACTIVE_FXSLOTS ? ulGuids : EAX_MAX_ACTIVE_FXSLOTS); ++i)
            {
                if (memcmp(&static_cast<const GUID*>(pValue)[i], &ALSource->eax4SourceActiveFXSlotID[i], sizeof(GUID)) != 0)
                {
                    memcpy(&ALSource->eax4SourceActiveFXSlotID[i], &static_cast<const GUID*>(pValue)[i], sizeof(GUID));
                    bSetValue = true;
                }
            }
        }
        break;
    default:
        ALErrorCode = -4;
        break;
    }
    if (bSetValue)
        ALErrorCode = SetEAX4Source(property, pValue, size, source);
    return ALErrorCode;
}
static int failed;
#define CHECK(expr) do { if (!(expr)) { printf("line %d: %s\n", __LINE__, #expr); ++failed; } } while (0)

static unsigned int calls, commits;
static unsigned int expectedProperty, expectedSize;
static void* expectedValue;
static EAXSOURCE_tag* expectedSource;
static CCodaEAX* expectedManager;
static int bufferResult;
static _CHANGES changes;
CCodaObjectBase::~CCodaObjectBase() {}
CEAXBuffer::~CEAXBuffer() {}
extern "C" void __cdecl CodaFree(void* p) { free(p); }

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
    int result = m.SetEAX4Buffer(property, s, value, size, 7);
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
    CCodaEAX manager;
    CEAXBuffer buffer;
    EAXSOURCE_tag s;
    memset(&s, 0, sizeof(s));
    s.lpEAXBuffer = &buffer;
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
