// CCodaEAX::ProcessChanges forwards EAX 3 buffer and listener changes in list order.
// Leaf: ?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties;   // 0x012B9418
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties;     // 0x012B9428


void CCodaEAX::ProcessChanges(_CHANGES* changes, EAXSOURCE_tag* voice)
{
    unsigned long savedFlags = 0;
    unsigned long noFlags = 0;
    for (; changes; changes = changes->next)
    {
        switch (changes->id)
        {
        case EAX3BUFFER:
        {
            switch (changes->property)
            {
            case 1:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 1, voice, &changes->Buffer.eax30BP, sizeof(EAX30BUFFERPROPERTIES)); break;
            case 2:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 2, voice, &changes->Buffer.eax30BP.lObstruction, 8); break;
            case 3:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 3, voice, &changes->Buffer.eax30BP.lOcclusion, 16); break;
            case 4:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 4, voice, &changes->Buffer.eax30BP.lExclusion, 8); break;
            case 5:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 5, voice, &changes->Buffer.eax30BP.lDirect, 4); break;
            case 6:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 6, voice, &changes->Buffer.eax30BP.lDirectHF, 4); break;
            case 7:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 7, voice, &changes->Buffer.eax30BP.lRoom, 4); break;
            case 8:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 8, voice, &changes->Buffer.eax30BP.lRoomHF, 4); break;
            case 9:  EAXSet(&DSPROPSETID_EAX30_BufferProperties, 9, voice, &changes->Buffer.eax30BP.lObstruction, 4); break;
            case 10: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 10, voice, &changes->Buffer.eax30BP.flObstructionLFRatio, 4); break;
            case 11: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 11, voice, &changes->Buffer.eax30BP.lOcclusion, 4); break;
            case 12: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 12, voice, &changes->Buffer.eax30BP.flOcclusionLFRatio, 4); break;
            case 13: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 13, voice, &changes->Buffer.eax30BP.flOcclusionRoomRatio, 4); break;
            case 14: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 14, voice, &changes->Buffer.eax30BP.flOcclusionDirectRatio, 4); break;
            case 15: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 15, voice, &changes->Buffer.eax30BP.lExclusion, 4); break;
            case 16: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 16, voice, &changes->Buffer.eax30BP.flExclusionLFRatio, 4); break;
            case 17: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 17, voice, &changes->Buffer.eax30BP.lOutsideVolumeHF, 4); break;
            case 18: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 18, voice, &changes->Buffer.eax30BP.flDopplerFactor, 4); break;
            case 19: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 19, voice, &changes->Buffer.eax30BP.flRolloffFactor, 4); break;
            case 20: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 20, voice, &changes->Buffer.eax30BP.flRoomRolloffFactor, 4); break;
            case 21: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 21, voice, &changes->Buffer.eax30BP.flAirAbsorptionFactor, 4); break;
            case 22: EAXSet(&DSPROPSETID_EAX30_BufferProperties, 22, voice, &changes->Buffer.eax30BP.ulFlags, 4); break;
            }
            break;
        }
        case EAX3LISTENER:
        {
            switch (changes->property)
            {
            case 1:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 1, 0, &changes->eax30LP, sizeof(EAX30LISTENERPROPERTIES)); break;
            case 2:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 2, 0, &changes->eax30LP.ulEnvironment, 4); break;
            case 3:
                if (m_pEnvFX)
                    savedFlags = m_EAX3State.ulFlags;
                EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 25, 0, &noFlags, 4);
                EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 3, 0, &changes->eax30LP.flEnvironmentSize, 4);
                EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 25, 0, &savedFlags, 4);
                break;
            case 4:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 4, 0, &changes->eax30LP.flEnvironmentDiffusion, 4); break;
            case 5:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 5, 0, &changes->eax30LP.lRoom, 4); break;
            case 6:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 6, 0, &changes->eax30LP.lRoomHF, 4); break;
            case 7:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 7, 0, &changes->eax30LP.lRoomLF, 4); break;
            case 8:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 8, 0, &changes->eax30LP.flDecayTime, 4); break;
            case 9:  EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 9, 0, &changes->eax30LP.flDecayHFRatio, 4); break;
            case 10: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 10, 0, &changes->eax30LP.flDecayLFRatio, 4); break;
            case 11: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 11, 0, &changes->eax30LP.lReflections, 4); break;
            case 12: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 12, 0, &changes->eax30LP.flReflectionsDelay, 4); break;
            case 13: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 13, 0, &changes->eax30LP.vReflectionsPan, sizeof(EAXVECTOR)); break;
            case 14: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 14, 0, &changes->eax30LP.lReverb, 4); break;
            case 15: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 15, 0, &changes->eax30LP.flReverbDelay, 4); break;
            case 16: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 16, 0, &changes->eax30LP.vReverbPan, sizeof(EAXVECTOR)); break;
            case 17: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 17, 0, &changes->eax30LP.flEchoTime, 4); break;
            case 18: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 18, 0, &changes->eax30LP.flEchoDepth, 4); break;
            case 19: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 19, 0, &changes->eax30LP.flModulationTime, 4); break;
            case 20: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 20, 0, &changes->eax30LP.flModulationDepth, 4); break;
            case 21: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 21, 0, &changes->eax30LP.flAirAbsorptionHF, 4); break;
            case 22: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 22, 0, &changes->eax30LP.flHFReference, 4); break;
            case 23: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 23, 0, &changes->eax30LP.flLFReference, 4); break;
            case 24: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 24, 0, &changes->eax30LP.flRoomRolloffFactor, 4); break;
            case 25: EAXSet(&DSPROPSETID_EAX30_ListenerProperties, 25, 0, &changes->eax30LP.ulFlags, 4); break;
            }
            break;
        }
        }
    }
}