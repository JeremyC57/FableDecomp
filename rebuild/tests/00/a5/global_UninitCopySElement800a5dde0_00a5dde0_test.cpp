// Link test for 0x00A5DDE0: the source object's std::__uninitialized_copy (first, last, result, const __false_type&) copies
// 8-byte vertex stream elements in place and returns the advanced destination.
#include <cstdio>
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL      // declared only: the call goes to the row's object
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
typedef CVertexStreamFormat::CDataElement Element;
int main()
{
    Element src[3] = { Element(1, VERTEX_STREAM_DATA_TYPE_FLOAT3), Element(3, VERTEX_STREAM_DATA_TYPE_D3DCOLOR), Element(5, VERTEX_STREAM_DATA_TYPE_SHORT4) };
    Element dst[3] = { Element(0, VERTEX_STREAM_DATA_TYPE_FLOAT1), Element(0, VERTEX_STREAM_DATA_TYPE_FLOAT1), Element(9, VERTEX_STREAM_DATA_TYPE_SHORT2) };
    std::__false_type tag;
    Element* e = std::__uninitialized_copy((const Element*)src, (const Element*)src + 2, (Element*)dst, tag);
    int ok = e == dst + 2 && dst[0].Register == 1 && dst[0].DataType == VERTEX_STREAM_DATA_TYPE_FLOAT3 && dst[1].Register == 3
        && dst[1].DataType == VERTEX_STREAM_DATA_TYPE_D3DCOLOR && dst[2].Register == 9 && dst[2].DataType == VERTEX_STREAM_DATA_TYPE_SHORT2;
    ok = ok && std::__uninitialized_copy((const Element*)src, (const Element*)src, (Element*)dst + 1, tag) == dst + 1;
    if (!ok) { std::printf("00a5dde0_TEST FAIL\n"); return 1; }
    std::printf("00a5dde0_TEST PASS\n");
    return 0;
}
