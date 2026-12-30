#ifndef FABLE_ENGINE_C3DGROUP2_H
#define FABLE_ENGINE_C3DGROUP2_H
#ifdef FABLE_RETAIL_C3DGROUP2
// New header (chunk 1017, row 0x00AE3920 CParticleProgram::RemapBoneIndices): one skinning group of a particle program / mesh.
// Ego_r.pdb (struct_layouts_egor.tsv) BoneIndex long +0x00, VertexBlends CArray<C3DVertexBlend2> +0x04: 16 bytes in retail (the
// STLport vector is 12; the PDB's 20 is the Dinkumware 16). Member functions: Ego_r.pdb / FableWin.pdb ?SetBoneIndex@C3DGroup2@@QAEXJ@Z
// (out of line, retail 0x00AC4070, bound by the landed CParticleProgram::AddGroup 0x00AE37D0), ?GetBoneIndex@C3DGroup2@@QBEJXZ (inline).
// The implicit copy constructor / destructor are the member-wise ones (the vector's).
#include "engine/CArray.h"
#include "engine/C3DVertexBlend2.h"
#ifdef FABLE_RETAIL_C3DPRIMITIVE2_LOADER
class C3DMeshFileGroupChunk;
#endif
class C3DGroup2 {
public:
#ifdef FABLE_RETAIL_C3DPRIMITIVE2_LOADER
    C3DGroup2(const C3DMeshFileGroupChunk& chunk);           // 0x00AC4150
#endif
#ifdef FABLE_RETAIL_C3DGROUP2_ADDVERTEXBLEND
    // Opt-in (rows 0x00AE37D0 0x00AE8490): Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Declarations only.
    C3DGroup2();                                             // 0x00AC40C0
    void AddVertexBlend(const C3DVertexBlend2& blend);       // 0x00AC4110
    // FableWin.pdb and Ego_d.pdb, inline.
    long GetVertexBlendCount() const { return VertexBlends.size(); }
    const C3DVertexBlend2& PeekVertexBlend(unsigned long index) const { return VertexBlends[index]; }
#endif
    long GetBoneIndex() const { return BoneIndex; }
#ifdef FABLE_RETAIL_C3DGROUP2_VERTEXBLENDS
    // Opt-in (LF3 link-first, 2026-12-19, rows 0x00AC4080 / 0x00AC40A0): Ego_r.pdb + FableWin.pdb ?GetVertexBlends@C3DGroup2@@QAEPAVC3DVertexBlend2@@XZ
    // and ?PeekVertexBlends@C3DGroup2@@QBEPBVC3DVertexBlend2@@XZ (public, in this order in both PDBs), out of line in retail; the landed
    // callers 0x00AE3A60 / 0x00AE0680 bind them there. Declarations only.
    C3DVertexBlend2* GetVertexBlends();                      // 0x00AC4080
    const C3DVertexBlend2* PeekVertexBlends() const;         // 0x00AC40A0
#endif
    void SetBoneIndex(long bone_index);                      // 0x00AC4070
#ifdef FABLE_RETAIL_C3DGROUP2_RESIZE
    // Opt-in (row 0x00AC41D0): Ego_r.pdb and FableWin.pdb ?Resize@C3DGroup2@@QAEXK@Z. Declaration only.
    void Resize(unsigned long size);                         // 0x00AC41D0
#endif
private:
    long BoneIndex;                                          // +0x00
    CArray<C3DVertexBlend2> VertexBlends;                    // +0x04
};
FABLE_STATIC_ASSERT_AT(19, sizeof(C3DGroup2) == 0x10);
#endif
#endif // FABLE_ENGINE_C3DGROUP2_H
