// CCodaEAX::SetEAX4Buffer(unsigned int property, EAXSOURCE_tag* source, void* pValue, unsigned int size, unsigned int iSWMixer) --
//   cache an EAX 4 source (buffer) property in the source's EAXSOURCE_tag record and, when the value changed (or for EAXSOURCE_NONE),
//   forward it through SetEAX4Source; -4 for an unknown property
// Leaf: ?SetEAX4Buffer@CCodaEAX@@AAEHIPAUEAXSOURCE_tag@@PAXII@Z
// Flags:
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C51F50, 2288 bytes (code to the `ret 14h` at 0x00C527CA and a `lea ecx,[ecx]` pad, then the 28-entry switch jump
//   table that ends at 0x00C52840). Callees: CCodaEAX::SetEAX4Source 0x00C51F00 (the ALLPARAMETERS and ROLLOFFFACTOR calls; the final
//   call is inlined: CEAXBuffer::EAX4Source 0x00C68510, then CCodaEAX::ProcessChanges 0x00C51A20).
// Name: GameCODA 2.10 SDK CODAApi.lib and CODAApiDbg.lib (CodaEAX.obj) define ?SetEAX4Buffer@CCodaEAX@@AAEHIPAUEAXSOURCE_tag@@PAXII@Z
//   (re-read by P50EAX, llvm-nm); no PDB set names it (DESCRIPTIVE one-source:gamecoda-sdk). Was the propagated catalog label
//   CDrawGuildSeal_SetProperty. Local names (ALErrorCode, bSetValue, lEAXVersion, ALSource, lSlotID, ulSends, ulGuids) are the SDK
//   debug object's; lSlotID is 0 in each send loop and the send cases keep the SDK's reused loop index, as retail does.
// Source: Codex (account B) park50 eax/final draft, re-graded at this HEAD by P50EAX. SetEAX4Source is the header inline
//   (FABLE_RETAIL_CODA_EAX_SET_BUFFER_INLINES_PASS30): VC7.1 inlines the last call and emits the out-of-line pick-any copy that
//   retail 0x00C51F00 is (pk_all EQ).
#define FABLE_RETAIL_CODA_EAX_SET_BUFFER_INLINES_PASS30
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXBuffer.h"
#include <string.h>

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
