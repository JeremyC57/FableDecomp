// Leaf: ??0CAudioResources@@QAE@PAX0@Z
// CAudioResources::CAudioResources(void* owner, void* stream) -- the audio-resource holder's constructor: clears the three resource slots, turns the source positions on for the headphone, mono and stereo outputs, takes the stream resource, runs the library's start-up calls and creates the voice resource
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C700, 157 bytes (`ret 8`). Descriptive name (no PDB covers this library): the
//   manifest's "CParticleMorphs_InitializeEntry" is propagated. Vtable 0x012B3290 (one slot, no RTTI); its destructor is
//   the landed 0x00C1C230 (CTripleResource_00c1c230: releases +0x10, +0xC and +8 through 0x00C33990 / 0x00C33820 /
//   0x00C334F0). Caller 0x00C11E7A.
// Callees (GameCODA 2.10 SDK names): CODA_GetOutputConfig 0x00C33590, CODA_SetCoordinateSystem 0x00C33600 (0), CODA_GetCaps 0x00C33400 (twice into the
//   same block), CODA_SetOutputConfig 0x00C335C0 (1, 0), CODA_SetMacroFXFactor 0x00C33670 (0.0f), CODA_ListenerCreate 0x00C33810, then the no-op member
//   0x00C1C220.
// Shape: the init-list stores (vtable, owner, three zeroed slots, the two flag bytes) are scheduled among the first
//   call's pushes; ebx holds the 0 for every later store and push.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CODA_OUTPUT_CONFIG
#include "engine/CodaCaps.h"
#include "engine/CodaPositionApi.h"   // the CODA C API

#include "libpk/CAudioResources.h"


CAudioResources::CAudioResources(void* owner, void* stream)
    : PManager(static_cast<CSoundEventManager*>(owner)), m_pStream(0), m_pVoice(0), m_pBuffer(0), Headphones(true), SourcePositionsEnabled(false)
{
    COUTPUTCONFIG config;
    int speakerSeparation;
    CODA_GetOutputConfig(&config, &speakerSeparation);
    if (config == C_OUTPUT_HEADPHONES || config == C_OUTPUT_MONO || config == C_OUTPUT_STEREO)
        SourcePositionsEnabled = true;
    m_pStream = stream;
    CODA_SetCoordinateSystem(C_COORDS_LHS);
    _CCAPS caps;
    CODA_GetCaps(&caps);
    CODA_GetCaps(&caps);
    CODA_SetOutputConfig(C_OUTPUT_HEADPHONES, 0);
    CODA_SetMacroFXFactor(0.0f);
    m_pVoice = CODA_ListenerCreate();
    Init();
}
