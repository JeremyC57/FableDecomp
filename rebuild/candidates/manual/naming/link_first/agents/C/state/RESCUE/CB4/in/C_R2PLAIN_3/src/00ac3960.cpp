// Leaf: ?C3DMeshFilePartitionChunk_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
#include "engine/CCountedPointer.h"
class CUnprovenPointee_00a94c70;
template <> CCountedPointer<CUnprovenPointee_00a94c70>::~CCountedPointer<CUnprovenPointee_00a94c70>();   // 0x00A94C70
#pragma optimize("t", on)
class CChunkedFileChunk {
public:
    virtual ~CChunkedFileChunk();   // 0x00AA75C0
};
void* __fastcall C3DMeshFilePartitionChunk_CompositeScalarDeletingDestructor(void* chunk, int, unsigned int flags)
{
    ((CCountedPointer<CUnprovenPointee_00a94c70>*)(static_cast<unsigned char*>(chunk) + 16))->~CCountedPointer();
    ((CChunkedFileChunk*)(chunk))->CChunkedFileChunk::~CChunkedFileChunk();
    if (flags & 1)
        operator delete(chunk);
    return chunk;
}
