// CSalOpenAL::EAXGetGlobal(const GUID* guid, unsigned int property, void* value, unsigned int size) -- EAXGet on a property set with no source (source 0), through the header inline EAXGet (expanded here)
// Leaf: ?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C55940, 64 bytes, thiscall, ret 10h. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (64 bytes both, 21 / 21 instructions, 0 structural differences,
//   3 layout-only differences: the entry-point slots sit 4 bytes higher in retail). The SDK member EAXSetGlobal is the same shape; what tells this row from it is the string it pushes, "EAXGet" 0x012B8B88, and the slot it caches into, +0xF4.
//   No PDB set names it. Was the stand-in ?EAXGetGlobal@CAudioContext@@QAEJPBXKPAXK@Z on a row-local platform model (NFB31 run eaxb).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here), then
//   the resolved entry point (cdecl, five arguments).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE of NFB31 run eaxb makes the member a declaration for
//   this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1: a direct include of engine/CSalOpenAL.h cannot be graded through
//   a header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_EAXGET
#define FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::EAXGetGlobal(const GUID* guid, unsigned int property, void* value, unsigned int size)
{
    return EAXGet(guid, property, 0, value, size);
}
