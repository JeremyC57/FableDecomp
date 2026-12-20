// CChunkedFileSaver::~CChunkedFileSaver() -- the chunked-file saver base destructor: nothing to release; it re-installs the class vftable
//   (`mov dword ptr [ecx],129E46Ch ; ret`), the store the derived savers' deleting destructors reach through it.
// Leaf: ??1CChunkedFileSaver@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7580, 7 bytes, thiscall. Called by the deleting destructors 0x00A9A2C0 (C3DAnimFileSaver) and
//   0x00A9CE00 (C3DMeshFileSaver) of the two derived savers.
// Identity: Ego_r.pdb + Ego_d (egod_carved_names) ??1CChunkedFileSaver@@UAE@XZ, a virtual destructor (UAE); the vftable it stores,
//   0x0129E46C, is ??_7CChunkedFileSaver@@6B@ (reloc_bindings, witness the landed deleting destructor 0x00AA8D30, RTTI .?AVCChunkedFileSaver@@).
// The class is the shared engine/CChunkedFile.h model (FABLE_RETAIL_CCHUNKEDFILESAVER opt-in; one virtual slot: the destructor).
// Defining the destructor out of line here also emits the class vftable and its deleting destructor (pick-any copies; the deleting
// destructor inlines this body, as retail's 0x00AA8D30 does).
#define FABLE_RETAIL_CCHUNKEDFILESAVER
#include "engine/CChunkedFile.h"                // CChunkedFileSaver: the shared Ego_r.pdb model (vftable 0x0129E46C, destructor 0x00AA7580)

CChunkedFileSaver::~CChunkedFileSaver()
{
}
