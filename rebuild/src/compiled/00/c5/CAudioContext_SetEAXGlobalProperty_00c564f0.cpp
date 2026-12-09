// CSalOpenAL::EAXSet(const GUID* guid, int property, void* value, int size) -- slot 8 of the OpenAL platform, the virtual EAX setter: EAXSet with no source (EAXSetGlobal), the OpenAL error translated into a GameCODA result
// Leaf: ?EAXSet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C564F0, 127 bytes, thiscall, ret 10h. No call site; its one absolute reference is slot 8 of
//   vftable 0x012B8C18.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAXSet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z (the virtual overload;
//   the five-argument non-virtual ?EAXSet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z is 0x00C558A0): the same instruction sequence as retail over
//   the row length (127 bytes both, 41 / 41 instructions, 0 structural differences, 3 layout-only), and slot 8 of the SDK
//   ??_7CSalOpenAL@@6B@. Its twin EAXGet (slot 9, 0x00C55F60) has the same shape; this row pushes "EAXSet" 0x012B8B80 and caches into
//   +0xF0. No PDB set names it. Was the stand-in ?SetEAXGlobalProperty@CAudioContext@@UAEJPBXKPAXK@Z on a row-local model (NFB32 run vs2).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 ("EAXSet"), then the resolved entry point (cdecl, five arguments,
//   source 0, `add esp,14h`).
// Shape: the header inlines EAXSetGlobal -> EAXSet (lazy resolve, call) and EAXErrorToCRESULT (compare tree pivoting on 0xA003;
//   AL_INVALID_NAME / AL_INVALID_VALUE one body, AL_INVALID_OPERATION its own; default EnumToCRESULT: `sete ; lea [ecx*4-9]`).
// Model: engine/CSalOpenAL.h (B's header; opt-ins FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS of NFB32 run vs1 for the virtual and
//   FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS of run vs2 for EAXErrorToCRESULT), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_EAX_ERRORS
#define FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::EAXSet(const GUID* guid, int property, void* value, int size)
{
    return EAXErrorToCRESULT(EAXSetGlobal(guid, property, value, size));
}
