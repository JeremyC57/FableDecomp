// C3DAnimFileHelpersChunk::GetChunkDescription() const -- retail 0x00AAEA90: returns "Helpers" as a CCharString
// const method returning a fixed CCharString by value (hidden NRV return slot).
// Leaf: ?GetChunkDescription@C3DAnimFileHelpersChunk@@UBE?BVCCharString@@XZ
// Header port (NF544, 2026-11-30; PLAN2 P5a, NF524's port_onto_header recipe): the row-local model replaced by the shared header
//   engine/C3DAnimFileHelpersChunk.h (retail branch: the switches it names, as the landed 0x00AC62B0 / 0x00AB9C30 GetChunkInfo rows; the header asserts the
//   retail sizeof and C3DMeshFileChunk base 0x2c layout); defined on the real class in the Ego_r.pdb / FableWin.pdb spelling the header
//   declares (virtual, const CCharString by value: NF533-1). Was ?GetChunkDescription@C3DAnimFileHelpersChunk@@QBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DANIMFILEHELPERSCHUNK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DAnimFileHelpersChunk.h"

const CCharString C3DAnimFileHelpersChunk::GetChunkDescription() const
{
    return CCharString("Helpers", -1);
}
