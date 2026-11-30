// C3DMeshFileHelpersChunk::GetChunkDescription() const -- retail 0x00AAACD0: returns "Helpers" as a CCharString (the byte
//   twin of C3DAnimFileHelpersChunk::GetChunkDescription 0x00AAEA90; was modelled under that class's name).
// const method returning a fixed CCharString by value (hidden NRV return slot).
// Leaf: ?GetChunkDescription@C3DMeshFileHelpersChunk@@UBE?BVCCharString@@XZ
// Header port (NF544, 2026-11-30; PLAN2 P5a, NF524's port_onto_header recipe): the row-local model replaced by the shared header
//   engine/C3DMeshFileHelpersChunk.h (retail branch: the switches it names, as the landed 0x00AC62B0 / 0x00AB9C30 GetChunkInfo rows; the header asserts the
//   retail sizeof and C3DMeshFileChunk base 0x2c layout); defined on the real class in the Ego_r.pdb / FableWin.pdb spelling the header
//   declares (virtual, const CCharString by value: NF533-1). Was ?GetChunkDescription@C3DAnimFileHelpersChunk@@QBE?AVCCharString@@XZ (the C3DAnimFile twin's name on a row-local model).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERSCHUNK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DMeshFileHelpersChunk.h"

const CCharString C3DMeshFileHelpersChunk::GetChunkDescription() const
{
    return CCharString("Helpers", -1);
}
