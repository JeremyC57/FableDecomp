// C3DMeshFileVerticesChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&): read the vertex count, resize the list and read it in one block
// Leaf: ?ReadFromFile@C3DMeshFileVerticesChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Name: Ego_r.pdb and FableWin.pdb; slot 7 of the class table 0x0129ECF8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABD150, 289 bytes.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<C3DVertex2>::erase 0x00A96A90 and _M_fill_insert 0x00A97040 (resize expanded).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE      // _M_fill_insert is a protected member
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#include "fable_string.h"
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileVerticesChunk.h"

// Both are out of line in retail; the declarations keep the compiler from writing copies here.
extern template void std::vector<C3DVertex2, std::allocator<C3DVertex2> >::_M_fill_insert(C3DVertex2*, unsigned int, const C3DVertex2&);   // 0x00A97040
extern template C3DVertex2* std::vector<C3DVertex2, std::allocator<C3DVertex2> >::erase(C3DVertex2*, C3DVertex2*);                       // 0x00A96A90

void C3DMeshFileVerticesChunk::ReadFromFile(CDataInputStream& in, unsigned long, CChunkedFileLoader&)
{
    unsigned long count = in.ReadType<unsigned long>();
    VertexList.resize(count);
    in.Read(VertexList.GetAsCArray(), VertexList.size() * sizeof(C3DVertex2));
}
