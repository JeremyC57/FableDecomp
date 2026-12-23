// C3DMeshFileTrianglesChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the triangle count and the raw triangle array, then the super chunk's sub chunks
// Leaf: ?ReadFromFile@C3DMeshFileTrianglesChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABD280, 308 bytes (virtual, `ret 0Ch`).
// Callees: CDataInputStream::GetPosition (vtable slot 2), ReadWithSrcChunkOverflow 0x00993CA0 (the slow path of the inlined stream Read),
//   vector<C3DTriangle2>::resize(n, x) 0x00A97A50, CChunkedFileSuperChunk::ReadFromFile 0x00AA8830.
// Shape: start position, the count, TriangleList.resize(count) through the one-argument inline resize, then one inlined Read of size() * 6
//   bytes into the array (`size() ? _M_start : this`); the rest of the chunk goes to the base reader.
// Form: every class comes from the shared headers. The bodies of resize 0x00A97A50, _M_fill_insert 0x00A96F00 and _M_insert_overflow
//   0x00A71550 have to be visible and out of line: only then does the compiler know that no callee keeps the address of the unwritten
//   temporary, which shares the frame word of the start position (`sub esp,8`).
// Flags: /GS
// The unit of 0x00A96F00 has that flag (its saved element stands behind the security cookie), and this row holds a copy of that function.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DTRIANGLE2_DEFAULT_CTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#include "fable_string.h"
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileTrianglesChunk.h"

void C3DMeshFileTrianglesChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long start = in.GetPosition();
    unsigned long count = in.ReadULONG();
    TriangleList.resize(count);
    in.Read(TriangleList.GetAsCArray(), TriangleList.size() * sizeof(C3DTriangle2));
    unsigned long used = in.GetPosition() - start;
    CChunkedFileSuperChunk::ReadFromFile(in, chunkSize - used, loader);
}
