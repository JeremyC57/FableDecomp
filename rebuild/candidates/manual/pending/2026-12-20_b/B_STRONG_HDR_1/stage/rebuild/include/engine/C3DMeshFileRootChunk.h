#ifndef FABLE_ENGINE_C3DMESHFILEROOTCHUNK_H
#define FABLE_ENGINE_C3DMESHFILEROOTCHUNK_H
// Retail opt-in (chunk 851, row 0x00A9BBE0 C3DMeshFileLoader::C3DMeshFileLoader): the polymorphic retail class, RTTI
// .?AVC3DMeshFileRootChunk@@ : CChunkedFileSuperChunk (ghidra_out/rtti_bases.tsv); members Ego_r.pdb (struct_layouts_egor.tsv), retail sizeof 0x2C
// (12-byte STLport vectors). Default constructor inline ("3DRT"; C3DMeshFileLoader::C3DMeshFileLoader 0x00A9BBE0 news it); no user destructor (the implicit one runs the member destructors and the base's out-of-line one, as retail tears the temporaries down).
// Codex pass 12 (verified_pending/00a9bbe0) class model, rebased onto our CChunkedFileChunk / CChunkedFileSuperChunk retail branches. Needs FABLE_RETAIL_CCHUNKEDFILECHUNK / FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK.
#include "rebuild_abi.h"
#include "engine/CChunkedFileSuperChunk.h"
class C3DMeshFileRootChunk : public CChunkedFileSuperChunk {
public:
#ifdef FABLE_RETAIL_C3DMESHFILEROOTCHUNK_COUNTS
    // Opt-in (rows 0x00A9B460 / 0x00A9B550): Ego_r.pdb / FableWin.pdb ?CountVertices@..@@QBEKXZ and ?CountTriangles@..@@QBEKXZ. Declarations only.
    unsigned long CountVertices() const;                                     // 0x00A9B460
    unsigned long CountTriangles() const;                                    // 0x00A9B550
#ifndef FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
    CCountedPointer<const class C3DMeshFileSubMeshChunk> FindFirstSubMesh() const;                                                         // 0x00A9B030
    CCountedPointer<const class C3DMeshFileSubMeshChunk> FindNextSubMesh(const CCountedPointer<const class C3DMeshFileSubMeshChunk>&) const; // 0x00A9B0C0
#endif
#endif
#ifdef FABLE_RETAIL_QUADRIC_MESH_CTOR_PASS30
    CCountedPointer<class C3DMeshFileSubMeshChunk> FindFirstSubMesh();
    CCountedPointer<class C3DMeshFileSubMeshChunk> FindNextSubMesh(const CCountedPointer<const class C3DMeshFileSubMeshChunk>&);
#endif
#ifdef FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
    // Both original debugger signatures return a const counted submesh.
    CCountedPointer<const class C3DMeshFileSubMeshChunk> FindFirstSubMesh() const;
    CCountedPointer<const class C3DMeshFileSubMeshChunk> FindNextSubMesh(const CCountedPointer<const class C3DMeshFileSubMeshChunk>&) const;
#endif
    C3DMeshFileRootChunk() : CChunkedFileSuperChunk("3DRT") { }
#ifdef FABLE_RETAIL_C3DMESHFILEROOTCHUNK_HELPERS
    // Retail opt-in (chunk 868, row 0x00A2F740 C3DMeshStats::InitialiseFromFileData): FableWin.pdb ?HasHelpers@C3DMeshFileRootChunk@@QBE_NXZ
    // (retail 0x00A9B2C0, landed: a "HLPR" FindFirstSubChunkOfType result tested for null), ?GetHelpers@..@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileHelpersChunk@@@@XZ
    // (retail 0x00A9B3D0, landed: the same lookup static-cast into the counted pointer) and the non-const QAE GetHelpers. Declarations only.
    bool HasHelpers() const;                                                 // 0x00A9B2C0
    CCountedPointer<const class C3DMeshFileHelpersChunk> GetHelpers() const; // 0x00A9B3D0
    CCountedPointer<class C3DMeshFileHelpersChunk> GetHelpers();
#endif
    virtual const CCharString GetChunkDescription() const;
    virtual CChunkedFileChunk* CreateNewInstance() const;
};
FABLE_STATIC_ASSERT_AT(15, sizeof(C3DMeshFileRootChunk) == 0x2C);
#endif // FABLE_ENGINE_C3DMESHFILEROOTCHUNK_H
