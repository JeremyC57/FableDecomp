// C3DMeshFileXAnimatedPrimitiveBlockChunk::AddVertex(unsigned long vertex, const CArray<C3DIndexedBoneWeight>& weights) -- append a vertex index to the block's vertex list and each of its bone weights to the bone-weight array
// Leaf: ?AddVertex@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA65A0, 152 bytes, thiscall `ret 8`.
// Identity: Ego_r.pdb `?AddVertex@C3DMeshFileXAnimatedPrimitiveBlockChunk@@QAEXKABV?$CArray@VC3DIndexedBoneWeight@@@@@Z`;
//   no direct caller in retail (an unreferenced out-of-line copy). The targets are VertexList +0x48 (4-byte elements) and
//   BoneWeights +0x54 (8-byte C3DIndexedBoneWeight {BoneIndex, Weight}), the retail offsets the landed destructor
//   0x00AA7480 frees. The catalog's "ParticleEffectParameter_InsertData" is a guess.
// Callees: vector<unsigned long>::_M_insert_overflow 0x00464ACE and vector<C3DIndexedBoneWeight>::_M_insert_overflow
//   0x00A96C20 (pos, x, tag, 1, true each).
// Layout (retail, STLport 12-byte arrays): CChunkedFileSuperChunk base 0x2C bytes, GroupBlock +0x2C (0x18),
//   BonesPerVertex +0x44, VertexList +0x48, BoneWeights +0x54 -- the engine header is the Ego_r layout, so modelled locally.
// Shape: STLport `VertexList.push_back(vertex)` inline (the value store under the null test, `add [ecx+4],4`; the overflow
//   takes &vertex and homes the empty tag in that same slot), then `for (unsigned long i = 0; i < weights.size(); ++i)
//   BoneWeights.push_back(weights[i]);` with the member pointer hoisted (`add esi,54h`), size() re-read after every push
//   (`sar ecx,3`, unsigned `jb`) and &weights[i] formed before the capacity test.
// Inline-budget: noinline by switch (FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30), needed for the size body of 0x00464ACE only -- the two push_back
//   calls go to _M_insert_overflow 0x00464ACE (size code) and 0x00A96C20 with their bodies in sight: retail homes the empty tag in the live `vertex` slot.
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30   // 0x00464ACE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27        // 0x00464ACE expands allocate
#include "engine/CArray.h"
#include "engine/C3DIndexedBoneWeight.h"

class CChunkedFileSuperChunk {                          // retail 0x2C bytes
public:
    virtual ~CChunkedFileSuperChunk();
    unsigned char _body[0x28];                          // +0x04 chunk header, SubChunks, RegisteredSubChunkTypes, CurrentChunkIndex
};

class CVertexGroupBlock {                               // retail 0x18 bytes
public:
    unsigned char _body[0x18];
};

class C3DMeshFileXAnimatedPrimitiveBlockChunk : public CChunkedFileSuperChunk {
public:
    CVertexGroupBlock               GroupBlock;         // +0x2c
    unsigned long                   BonesPerVertex;     // +0x44
    CArray<unsigned long>           VertexList;         // +0x48
    CArray<C3DIndexedBoneWeight>    BoneWeights;        // +0x54
    void AddVertex(unsigned long vertex, const CArray<C3DIndexedBoneWeight>& weights);
};

void C3DMeshFileXAnimatedPrimitiveBlockChunk::AddVertex(unsigned long vertex, const CArray<C3DIndexedBoneWeight>& weights)
{
    VertexList.push_back(vertex);
    for (unsigned long i = 0; i < weights.size(); ++i)
        BoneWeights.push_back(weights[i]);
}