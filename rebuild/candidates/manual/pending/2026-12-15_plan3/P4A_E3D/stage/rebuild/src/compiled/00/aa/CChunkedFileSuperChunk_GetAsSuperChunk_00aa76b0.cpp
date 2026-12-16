// CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk() -- a super chunk is its own super chunk: return this
// Leaf: ?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA76B0, 3 bytes: `mov eax,ecx ; ret`.
// Identity (P4A_E3D; T3 nf422): slot 6 (+0x18), the non-const overload of the CChunkedFileSuperChunk vftables (every mesh / anim super chunk's
//   vftable, e.g. C3DMeshFileXAnimatedPrimitiveChunk 0x0129E278 and C3DMeshFileTransformationChunk 0x0129EB54); Ego_r.pdb ?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ
//   (0x00C1BE90) and the FableWin.pdb name set; declared by engine/CChunkedFileSuperChunk.h (FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK). The const /
//   non-const pair keeps the PDBs' order (0x00AA76C0 is the other overload). Was the free stand-in ?CChunkedFileSuperChunk_GetAsSuperChunk@@YIPAXPAX@Z,
//   one name for both addresses.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"

CChunkedFileSuperChunk* CChunkedFileSuperChunk::GetAsSuperChunk()
{
    return this;
}
