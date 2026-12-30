// C3DGroup2::C3DGroup2(const C3DMeshFileGroupChunk& chunk) -- bone index from the chunk, then every vertex blend appended to the array
// Leaf: ??0C3DGroup2@@QAE@ABVC3DMeshFileGroupChunk@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC4150, 128 bytes. Callees: C3DMeshFileGroupChunk::GetBoneIndex 0x00AB9F60,
// ::GetVertexCount 0x00ABA350, ::GetList 0x00ABC370 (the manifest labels of the first two are propagated),
// the array's grow-and-insert 0x00ABEB40 (where, value, tag, count, flag).
// Layout from the PDB (C3DGroup2: BoneIndex +0, VertexBlends CArray<C3DVertexBlend2> +4, 8-byte elements
// {VertexIndex, BlendValue}). The array is a member with an inline constructor (three zero stores through
// `lea esi,[ebp+4]`); it must be the real STLport structure (_Vector_base(const allocator&) zeroing start and
// finish, the end-of-storage pointer in an _STLP_alloc_proxy built from an allocator() temporary) -- a plain
// three-pointer init list schedules `xor eax,eax` / `mov ecx,edi` differently; BoneIndex is a body assignment; push_back is the retail inline form (placement copy
// when there is room, else the out-of-line insert with the empty tag homed in the dead argument slot).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
class C3DVertexBlend2 { public:
    unsigned long VertexIndex;              // +0
    float BlendValue;                       // +4
};
class C3DMeshFileGroupChunk { public:
    long GetBoneIndex() const;                          // 0x00AB9F60
    unsigned long GetCount() const;                     // 0x00ABA350 (Ego_r.pdb + FableWin.pdb ?GetCount@C3DMeshFileGroupChunk@@QBEKXZ)
    const C3DVertexBlend2* GetList() const;             // 0x00ABC370
};

class C3DGroup2 { public:
    long BoneIndex;                                     // +0x00
    CArray<C3DVertexBlend2> VertexBlends;               // +0x04
    C3DGroup2(const C3DMeshFileGroupChunk& chunk);
};

C3DGroup2::C3DGroup2(const C3DMeshFileGroupChunk& chunk)
{
    BoneIndex = chunk.GetBoneIndex();
    unsigned long count = chunk.GetCount();
    const C3DVertexBlend2* blends = chunk.GetList();
    for (unsigned long i = 0; i < count; ++i)
        VertexBlends.push_back(blends[i]);
}