// C3DMeshFileGroupChunk::AddVertex(const C3DVertexBlend2&) -- merge the weight into the last entry when it has the same bone, else push_back
// Leaf: ?AddVertex@C3DMeshFileGroupChunk@@QAEXABVC3DVertexBlend2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABCC20, length 96 bytes.
// Callees: 0x00ABEB40 vector<C3DVertexBlend2>::_M_insert_overflow(where, value, tag, count, flag)
// push_back is inlined: `new (m_end) T(v)` carries the compiler's placement-new null test, the grow path
// passes an empty tag temporary homed in the dead argument slot (lea esi,[esp+10h]).
//
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
class C3DVertexBlend2 { public:
    unsigned long VertexIndex;              // +0
    float BlendValue;                       // +4
};
class C3DMeshFileGroupChunk { public:
    unsigned char _base[0x2c];              // C3DMeshFileChunk
    long BoneIndex;                         // +0x2c
    CArray<C3DVertexBlend2> VertexList;     // +0x30
    void AddVertex(const C3DVertexBlend2& vertex);
};
void C3DMeshFileGroupChunk::AddVertex(const C3DVertexBlend2& vertex)
{
    if (!VertexList.empty() && VertexList.back().VertexIndex == vertex.VertexIndex)
        VertexList.back().BlendValue += vertex.BlendValue;
    else
        VertexList.push_back(vertex);
}
