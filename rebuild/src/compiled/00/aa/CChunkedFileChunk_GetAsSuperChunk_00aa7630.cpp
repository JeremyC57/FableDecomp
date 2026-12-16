// CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk() -- a plain chunk is no super chunk: return 0
// Leaf: ?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7630, 3 bytes: `xor eax,eax ; ret`.
// Identity (P4A_E3D): slot 6 (+0x18), the non-const overload of the vftables of the chunks that derive CChunkedFileChunk directly (e.g.
//   C3DMeshFileXTextureIndexChunk 0x0129E1F8); Ego_r.pdb ?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ (0x00C1BE10) and the FableWin.pdb name set; declared by
//   engine/CChunkedFileChunk.h (FABLE_RETAIL_CCHUNKEDFILECHUNK). The const / non-const pair keeps the PDBs' order (0x00AA7640 is the other
//   overload). Was the free stand-in ?CChunkedFileChunk_GetAsSuperChunk@@YIHXZ, one name for both addresses.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#include "engine/CChunkedFileChunk.h"

CChunkedFileSuperChunk* CChunkedFileChunk::GetAsSuperChunk()
{
    return 0;
}
