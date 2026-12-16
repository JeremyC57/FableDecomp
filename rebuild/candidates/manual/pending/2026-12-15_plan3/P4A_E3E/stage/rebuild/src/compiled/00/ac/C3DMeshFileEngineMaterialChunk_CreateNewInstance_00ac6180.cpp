// C3DMeshFileEngineMaterialChunk::CreateNewInstance() const -- registers `new C3DMeshFileEngineMaterialChunk` (out-of-line ctor @ 0x00AC56F0, 0x54 bytes) through slot 10 InitNewInstance
// Leaf: ?CreateNewInstance@C3DMeshFileEngineMaterialChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3E): slot 9 of C3DMeshFileEngineMaterialChunk's vftable 0x0129EFC8; the Ego_r.pdb and FableWin.pdb name sets (a public const virtual: the
//   prototype chunk creates its sibling). Was the made-up ?CreateNewInstance@C3DMeshFileEngineMaterialChunkFactory@@QAEPAUC3DMeshFileChunk@@XZ on a factory stand-in whose
//   slot-10 RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The class is the shared engine/C3DMeshFileEngineMaterialChunk.h retail branch
//   (constructor out of line, as retail calls it) on the shared retail engine/CChunkedFileChunk.h / engine/CChunkedFileSuperChunk.h; the row-local
//   chunk, factory and CCharString models are gone. The out-of-line constructor stores the vptr, so this TU emits no vftable.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC6180, length 46 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AC56F0 C3DMeshFileEngineMaterialChunk ctor, vslot +0x28
//
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DMESHFILEENGINEMATERIALCHUNK
#include "engine/C3DMeshFileEngineMaterialChunk.h"

CChunkedFileChunk* C3DMeshFileEngineMaterialChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileEngineMaterialChunk);
}
