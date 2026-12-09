// CSalOpenAL::EAX3SetSource(unsigned int source, unsigned int property, void* value, unsigned int size) -- EAXSet on the EAX 3.0 buffer (source) property set ?SAL_EAX30_BufferProperties@@3U_GUID@@B 0x012BEEA0 for one source, through the header inline EAXSet (expanded here)
// Leaf: ?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C73380, 67 bytes, thiscall, ret 10h. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj ?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (67 bytes both, 21 / 21 instructions, 0 structural differences,
//   3 layout-only differences: the entry-point slots sit 4 bytes higher in retail). No other SDK member has this shape (single candidate in the leads file): it pushes the property-set address 0x012BEEA0 and "EAXSet" 0x012B8B80, slot +0xF0. The first argument reaches EAXSet as the source and the second as the property (push order of the body).
//   No PDB set names it. Was the stand-in ?EAXSetSource@CAudioContext@@QAEJKKPAXK@Z on a row-local platform model (NFB31 run eaxa).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here), then
//   the resolved entry point (cdecl, five arguments).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE of NFB31 run eaxa makes the member a declaration for
//   this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1: a direct include of engine/CSalOpenAL.h cannot be graded through
//   a header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::EAX3SetSource(unsigned int source, unsigned int property, void* value, unsigned int size)
{
    return EAXSet(&SAL_EAX30_BufferProperties, property, source, value, size);
}
