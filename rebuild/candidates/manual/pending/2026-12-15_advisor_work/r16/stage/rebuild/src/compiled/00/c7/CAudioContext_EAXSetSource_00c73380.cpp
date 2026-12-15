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
// Owner port (advisor kit r16, RULINGS A4.2 / g52 HEAD_DUPLICATES): this row was the strong out-of-line definition (opt-in EAX3SETSOURCE_OUTOFLINE) of a
//   CSalOpenAL inline that 2 to 12 landed audio rows also emit pick-any, a link-level duplicate (R-LNK2005-HEADER). It now takes the
//   header's in-class body under the opt-ins those emitters use, and a scaffolding helper takes the member's address so this object
//   emits the same pick-any COMDAT as every includer (the nf86 / nf88 form). The bytes are the same.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
#define FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/CCodaSource.h"
#include "engine/CSalOpenALVoice.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef int (CSalOpenAL::*EAX3SetSourcePtr)(unsigned int,unsigned int,void*,unsigned int);
EAX3SetSourcePtr AddressOfEAX3SetSource() { return &CSalOpenAL::EAX3SetSource; }
}
