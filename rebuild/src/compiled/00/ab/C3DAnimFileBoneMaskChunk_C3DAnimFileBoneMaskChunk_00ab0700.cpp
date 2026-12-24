// C3DAnimFileBoneMaskChunk::C3DAnimFileBoneMaskChunk() -- a "AMSK" CChunkedFileChunk with an empty EnableMask
// Leaf: ??0C3DAnimFileBoneMaskChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB0700, 34 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x0129E980 (RTTI .?AVC3DAnimFileBoneMaskChunk@@ : CChunkedFileChunk : CBaseClassNonCopyable : CBaseClass); FableWin.pdb / Ego_r.pdb
//   ??0C3DAnimFileBoneMaskChunk@@QAE@XZ; callers C3DAnimFileLoader::C3DAnimFileLoader 0x00A999B0; Ego_r.pdb member EnableMask (CArray<bool>) at +0x10.
// Callees: CChunkedFileChunk::CChunkedFileChunk(const char*) 0x00AA7590 (literal 0x0129E8F8 "AMSK").
// One unit per class: the functions of C3DAnimFileBoneMaskChunk that stand next to each other in Fable.exe are defined here as ordinary functions of one file, on the
//   class of the shared header. 0x00AB0730 (CreateNewInstance) and 0x00AB0B50 (deleting destructor) are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DANIMFILEBONEMASKCHUNK
#include "engine/C3DAnimFileBoneMaskChunk.h"

C3DAnimFileBoneMaskChunk::C3DAnimFileBoneMaskChunk()
    : CChunkedFileChunk("AMSK")
{
}

CChunkedFileChunk* C3DAnimFileBoneMaskChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DAnimFileBoneMaskChunk);
}
