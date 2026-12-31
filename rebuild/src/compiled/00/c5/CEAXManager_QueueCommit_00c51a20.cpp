// CCodaEAX::ProcessChanges(_CHANGES* changes, EAXSOURCE_tag* source) -- walk the EAX translation's change list and push each changed EAX 3.0 property through the manager's property setter: buffer changes (DSPROPSETID_EAX30_BufferProperties, on the voice) and listener changes (DSPROPSETID_EAX30_ListenerProperties); an environment-size change is written with the listener flags cleared and then restored, so the size does not rescale the other reverb properties
// Leaf: ?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z
// Name: GameCODA SDK 2.10 CODAApi.lib CodaEAX.obj; engine/CCodaEAX.h declares it. The property setter 0x00C4F600 keeps its landed name.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C51A20; true length 0x48C = 1164 bytes (0x3CD of code to the `ret 8` at 0x00C51DEA,
// `lea ecx,[ecx]` pad, the 22-entry buffer and 25-entry listener jump tables to 0x00C51EAC). The catalogue extent (1248)
// also holds, after one int3, the separate function 0x00C51EB0..0x00C51EF9 (thiscall `ret 14h`: calls 0x00C68FE0 on the
// +0xE4 listener with a local out word, then this function -- an EAX 4 property setter).
// Identity: the landed callers CCodaEAX::SetEAX4Source 0x00C51F00 and SetEAXParams 0x00C52980 (and
// 0x00C52044 / 0x00C529FA) pass the change list the CEAXListener / CEAXBuffer property setters return and then call this
// (they spell the first parameter `unsigned long dirty`; it is the _CHANGES list: the body reads id +0, property +4, the
// union +8 and the next link +0x94 -- NAME_FIXES.tsv).
// GUIDs: 0x012B9418 a8fa6882-b476-11d3-bdb9-00c0f02ddf87 and 0x012B9428 a8fa6881-... are EAX 3.0 eax.h's
// DSPROPSETID_EAX30_ListenerProperties / _BufferProperties (DEFINE_GUID, extern "C", in the EAX translation's .rdata next
// to _EAX_NULL_GUID 0x012B9438). Property numbers are the 1-based DSPROPERTY_EAX30LISTENER_* / EAX30BUFFER_* ids.
// Callee: the manager's property setter 0x00C4F600 (thiscall: property set, id, voice, data, size; it builds the EAX
// environment preset table on a 0xAFC frame; catalog "PropertySerializer_GetPropertyTypeCode" is propagated, descriptive
// name SetEAXProperty here).
// Shape: two zeroed dword locals (the cached listener flags, read from the manager's EAX30LISTENERPROPERTIES +0xE0 when the
// listener state +4 exists, and an all-clear flags word); buffer arms push their GUID before the shared call, listener
// arms share the `push GUID` (cross-jumped), the third environment-size call shares case FLAGS's tail. Member expressions
// at every call (a local reference to the union member hoists one `lea` for all arms and moves the node out of esi).
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"

extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties;   // 0x012B9418
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties;     // 0x012B9428

struct CEAXVoice;
struct CEAXManager {                                    // the landed name of the setter's class: the same object
    long SetEAXProperty(const GUID* propertySet, unsigned long id, CEAXVoice* voice, void* data, unsigned long size);   // 0x00C4F600
};

void CCodaEAX::ProcessChanges(_CHANGES* changes, EAXSOURCE_tag* source)
{
    CEAXManager* const manager = reinterpret_cast<CEAXManager*>(this);
    CEAXVoice* const voice = reinterpret_cast<CEAXVoice*>(source);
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
            case 1:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 1, voice, &changes->Buffer.eax30BP, sizeof(EAX30BUFFERPROPERTIES)); break;
            case 2:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 2, voice, &changes->Buffer.eax30BP.lObstruction, 8); break;
            case 3:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 3, voice, &changes->Buffer.eax30BP.lOcclusion, 16); break;
            case 4:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 4, voice, &changes->Buffer.eax30BP.lExclusion, 8); break;
            case 5:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 5, voice, &changes->Buffer.eax30BP.lDirect, 4); break;
            case 6:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 6, voice, &changes->Buffer.eax30BP.lDirectHF, 4); break;
            case 7:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 7, voice, &changes->Buffer.eax30BP.lRoom, 4); break;
            case 8:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 8, voice, &changes->Buffer.eax30BP.lRoomHF, 4); break;
            case 9:  manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 9, voice, &changes->Buffer.eax30BP.lObstruction, 4); break;
            case 10: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 10, voice, &changes->Buffer.eax30BP.flObstructionLFRatio, 4); break;
            case 11: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 11, voice, &changes->Buffer.eax30BP.lOcclusion, 4); break;
            case 12: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 12, voice, &changes->Buffer.eax30BP.flOcclusionLFRatio, 4); break;
            case 13: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 13, voice, &changes->Buffer.eax30BP.flOcclusionRoomRatio, 4); break;
            case 14: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 14, voice, &changes->Buffer.eax30BP.flOcclusionDirectRatio, 4); break;
            case 15: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 15, voice, &changes->Buffer.eax30BP.lExclusion, 4); break;
            case 16: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 16, voice, &changes->Buffer.eax30BP.flExclusionLFRatio, 4); break;
            case 17: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 17, voice, &changes->Buffer.eax30BP.lOutsideVolumeHF, 4); break;
            case 18: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 18, voice, &changes->Buffer.eax30BP.flDopplerFactor, 4); break;
            case 19: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 19, voice, &changes->Buffer.eax30BP.flRolloffFactor, 4); break;
            case 20: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 20, voice, &changes->Buffer.eax30BP.flRoomRolloffFactor, 4); break;
            case 21: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 21, voice, &changes->Buffer.eax30BP.flAirAbsorptionFactor, 4); break;
            case 22: manager->SetEAXProperty(&DSPROPSETID_EAX30_BufferProperties, 22, voice, &changes->Buffer.eax30BP.ulFlags, 4); break;
            }
            break;
        }
        case EAX3LISTENER:
        {
            switch (changes->property)
            {
            case 1:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 1, 0, &changes->eax30LP, sizeof(EAX30LISTENERPROPERTIES)); break;
            case 2:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 2, 0, &changes->eax30LP.ulEnvironment, 4); break;
            case 3:
                if (m_pEnvFX)
                    savedFlags = m_EAX3State.ulFlags;
                manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 25, 0, &noFlags, 4);
                manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 3, 0, &changes->eax30LP.flEnvironmentSize, 4);
                manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 25, 0, &savedFlags, 4);
                break;
            case 4:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 4, 0, &changes->eax30LP.flEnvironmentDiffusion, 4); break;
            case 5:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 5, 0, &changes->eax30LP.lRoom, 4); break;
            case 6:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 6, 0, &changes->eax30LP.lRoomHF, 4); break;
            case 7:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 7, 0, &changes->eax30LP.lRoomLF, 4); break;
            case 8:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 8, 0, &changes->eax30LP.flDecayTime, 4); break;
            case 9:  manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 9, 0, &changes->eax30LP.flDecayHFRatio, 4); break;
            case 10: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 10, 0, &changes->eax30LP.flDecayLFRatio, 4); break;
            case 11: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 11, 0, &changes->eax30LP.lReflections, 4); break;
            case 12: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 12, 0, &changes->eax30LP.flReflectionsDelay, 4); break;
            case 13: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 13, 0, &changes->eax30LP.vReflectionsPan, sizeof(EAXVECTOR)); break;
            case 14: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 14, 0, &changes->eax30LP.lReverb, 4); break;
            case 15: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 15, 0, &changes->eax30LP.flReverbDelay, 4); break;
            case 16: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 16, 0, &changes->eax30LP.vReverbPan, sizeof(EAXVECTOR)); break;
            case 17: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 17, 0, &changes->eax30LP.flEchoTime, 4); break;
            case 18: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 18, 0, &changes->eax30LP.flEchoDepth, 4); break;
            case 19: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 19, 0, &changes->eax30LP.flModulationTime, 4); break;
            case 20: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 20, 0, &changes->eax30LP.flModulationDepth, 4); break;
            case 21: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 21, 0, &changes->eax30LP.flAirAbsorptionHF, 4); break;
            case 22: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 22, 0, &changes->eax30LP.flHFReference, 4); break;
            case 23: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 23, 0, &changes->eax30LP.flLFReference, 4); break;
            case 24: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 24, 0, &changes->eax30LP.flRoomRolloffFactor, 4); break;
            case 25: manager->SetEAXProperty(&DSPROPSETID_EAX30_ListenerProperties, 25, 0, &changes->eax30LP.ulFlags, 4); break;
            }
            break;
        }
        }
    }
}