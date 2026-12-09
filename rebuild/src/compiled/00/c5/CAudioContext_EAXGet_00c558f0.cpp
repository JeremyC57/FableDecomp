// CSalOpenAL::EAXGet(const GUID* guid, unsigned int property, unsigned int source, void* value, unsigned int size) -- EAXGet on a property set: resolve and cache the "EAXGet" entry point on first use (always through alGetProcAddress), then forward the five arguments
// Leaf: ?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C558F0, 67 bytes, thiscall, ret 14h. No retail call site and no absolute reference (raw scan):
//   this is the out-of-line copy of an SDK header inline that the callers expand.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z (an SDK header inline emitted there as a COMDAT):
//   the same instruction sequence as retail over the row length (67 bytes both, 22 / 22 instructions, 0 structural differences,
//   3 layout-only differences: the entry-point slots sit 4 bytes higher in retail). The SDK member EAXSet is the same shape; what tells this row from it is the string it pushes, "EAXGet" 0x012B8B88, and the slot it caches into, +0xF4.
//   No PDB set names it. Was the stand-in ?EAXGet@CAudioContext@@QAEJPBXKKPAXK@Z on a row-local platform model (NFB31 run eaxa).
// Callees: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 (was the stand-in ?GetProcAddress@CAudioContext@@QAEPAXPBD@Z here), then
//   the resolved entry point (cdecl, five arguments).
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_EAXGET_OUTOFLINE of NFB31 run eaxa makes the member a declaration for
//   this row), reached through engine/CSalOpenALVoice.h (RN-NFB30-1: a direct include of engine/CSalOpenAL.h cannot be graded through
//   a header overlay).
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_EAXGET
#define FABLE_RETAIL_CSALOPENAL_EAXGET_OUTOFLINE
#include "engine/CSalOpenALVoice.h"

int CSalOpenAL::EAXGet(const GUID* guid, unsigned int property, unsigned int source, void* value, unsigned int size)
{
    if (!m_pEAXGet)
        m_pEAXGet = (int (__cdecl*)(const GUID*, unsigned int, unsigned int, void*, unsigned int))ALGetProcAddress((unsigned char*)"EAXGet");
    return m_pEAXGet(guid, property, source, value, size);
}
