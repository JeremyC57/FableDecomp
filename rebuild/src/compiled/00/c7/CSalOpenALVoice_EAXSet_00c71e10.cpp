// CSalOpenALVoice::EAXSet(const _GUID* guid, int property, void* pValue, int size) -- set an EAX property on this voice's OpenAL
//   source through the OpenAL EAXSet extension and translate the AL error into a GameCODA result
// Leaf: ?EAXSet@CSalOpenALVoice@@UAEHPBU_GUID@@HPAXH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C71E10, 126 bytes, thiscall, `ret 10h`; slot 15 of vtable 0x012BEE40 (CSalOpenALVoice,
//   as 0x00C724F0), overriding CSalBaseVoice::EAXSet 0x00C597E0. Twin of EAXGet 0x00C71E90 (only the entry point differs).
// Name: GameCODA SDK (one source): the CSalVoice / CSalBaseVoice slot-15 virtual (engine/CSalBaseVoice.h); no PDB set names it.
// Shape: CSalOpenAL::EAXSet is the SDK inline (lazy "EAXSet" 0x012B8B80 resolution through the out-of-line ALGetProcAddress
//   0x00C4D740 into g_OpenAL+0xF0, then the cdecl call with the voice's source m_uiVoice +0x58). The switch is the landed
//   0x00C564F0 tree (AL_INVALID_NAME / AL_INVALID_VALUE one body, AL_INVALID_OPERATION its own; the default is the header's
//   EnumToCRESULT). -3 is C_ERR_INVALIDPARAM, retail's own name for it (CodaGetErrorString 0x00C3CBD0).
// Headers: FABLE_RETAIL_CCODACONTEXT_PROCESS selects the CCodaObject.h model so CodaEnvironment.h (via CSalOpenAL.h) and CSalVoice.h
//   agree on CCodaObject; it changes no byte here (no vftable, ctor or dtor is emitted; the TU emits only the leaf).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_EAX_ERRORS
#include "engine/CSalOpenALVoice.h"

int CSalOpenALVoice::EAXSet(const _GUID* guid, int property, void* pValue, int size)
{
    int error = GetOpenAL().EAXSet(guid, property, m_uiVoice, pValue, size);
    switch (error) {
    case AL_NO_ERROR:
        return C_OK;
    case AL_INVALID_NAME:
    case AL_INVALID_VALUE:
        return C_ERR_INVALIDPARAM;
    case AL_INVALID_OPERATION:
        return C_ERR_INVALIDPARAM;
    default:
        return GetOpenAL().EnumToCRESULT(error);
    }
}