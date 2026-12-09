// CSalOpenAL::EAX3SetGlobal(unsigned int property, void* value, unsigned int size) -- EAXSet on the EAX 3.0 listener property set ?SAL_EAX30_ListenerProperties@@3U_GUID@@B 0x012BEE90 with no source, through the header inlines EAXSetGlobal and EAXSet (expanded here)
// Leaf: ?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56590, 64 bytes, thiscall, ret 0Ch. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (64 bytes both, 20 / 20 instructions, 0 structural differences,
//   3 layout-only differences: the entry-point slots sit 4 bytes higher in retail). No other SDK member has this shape: it pushes the property-set address 0x012BEE90 and "EAXSet" 0x012B8B80, slot +0xF0.
//   No PDB set names it. Was the stand-in ?EAXSetListener@CAudioContext@@QAEJKPAXK@Z on a row-local platform model (NFB31 run eaxb).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here), then
//   the resolved entry point (cdecl, five arguments).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_EAX3SETGLOBAL_OUTOFLINE of NFB31 run eaxb makes the member a declaration for
//   this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1: a direct include of engine/CSalOpenAL.h cannot be graded through
//   a header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_EAX3SETGLOBAL_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::EAX3SetGlobal(unsigned int property, void* value, unsigned int size)
{
    return EAXSetGlobal(&SAL_EAX30_ListenerProperties, property, value, size);
}
