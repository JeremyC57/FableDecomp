// CSalOpenAL::EAXGet(const GUID* guid, int property, void* value, int size) -- slot 9 of the OpenAL platform, the virtual EAX getter: EAXGet with no source (EAXGetGlobal), the OpenAL error translated into a GameCODA result
// Leaf: ?EAXGet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55F60, 127 bytes, thiscall, ret 10h. No call site; its one absolute reference is slot 9 of
//   vftable 0x012B8C18.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAXGet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z (the virtual overload;
//   the five-argument non-virtual ?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z is 0x00C558F0): the same instruction sequence as retail over
//   the row length (127 bytes both, 41 / 41 instructions, 0 structural differences, 3 layout-only), and slot 9 of the SDK
//   ??_7CSalOpenAL@@6B@. Its twin EAXSet (slot 8, 0x00C564F0) has the same shape; this row pushes "EAXGet" 0x012B8B88 and caches into
//   +0xF4. No PDB set names it. Was the stand-in ?GetEAXGlobalProperty@CAudioContext@@QAEJPBXKPAXK@Z on a row-local model (NFB32 run vs2).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 ("EAXGet"), then the resolved entry point (cdecl, five arguments,
//   source 0, `add esp,14h`).
// Shape: the header inlines EAXGetGlobal -> EAXGet (lazy resolve, call) and EAXErrorToCRESULT, as in slot 8.
// Model: engine/CSalOpenAL.h (B's header; B's opt-in FABLE_RETAIL_CSALOPENAL_EAXGET for the slot and the inline EAXGet; opt-ins
//   FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS of NFB32 run vs1 for the virtual and FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS of run vs2 for the
//   inline EAXGetGlobal and EAXErrorToCRESULT), reached through engine/CSalOpenALVoice.h (RN-NFB30-1).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_EAX_ERRORS
#define FABLE_RETAIL_CSALOPENAL_EAXGET
#define FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::EAXGet(const GUID* guid, int property, void* value, int size)
{
    return EAXErrorToCRESULT(EAXGetGlobal(guid, property, value, size));
}
