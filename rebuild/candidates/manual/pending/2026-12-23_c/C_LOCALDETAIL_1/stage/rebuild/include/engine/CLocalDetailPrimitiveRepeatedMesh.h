#ifdef FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#ifndef FABLE_ENGINE_CLOCALDETAILPRIMITIVEREPEATEDMESH_H
#define FABLE_ENGINE_CLOCALDETAILPRIMITIVEREPEATEDMESH_H
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
#include "engine/C4DVector.h"
#include "engine/RepeatedStaticMeshSubsection.h"
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC
#include "engine/NEnginePrimitiveManagerRepeatedStaticMeshes_CAddMeshDesc.h"
#endif

// Ego_r TPI 0x5b54f; matching fields and virtual overrides in FableWin.
class CLocalDetailPrimitiveRepeatedMesh : public CLocalDetailPrimitiveBase {
public:
    CLocalDetailPrimitiveRepeatedMesh(const CLocalDetailObjectCollectionType*, CLocalDetailCacheMap*);
    virtual ~CLocalDetailPrimitiveRepeatedMesh();
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_DELETE
    // Opt-in: both names stand in FableWin.pdb; expanded in 0x00BFBC50.
    static void __fastcall operator delete(void* block, CMovableResource* owner);
    static void __fastcall operator delete(void* block) { operator delete(block, (CMovableResource*)0); }
#endif
    virtual void AddObjectsToPrimitiveRenderer();
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;
    virtual bool Load(CDataInputStream& stream);
    void SetupWindAnimation();
    virtual void OnPostRelocation();
    virtual void RelocateData(long, void*, void*, long);
private:
#ifdef FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC
    // Opt-in (rows 0x00BF9BC0, 0x00BF9CC0, 0x00BFABA0): private in Ego_r.pdb and FableWin.pdb.
    NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc SetupPrimitiveDesc();   // 0x00BF9BC0
#endif
    float MaxObjectScale;
    long ObjectCount;
    long SubSectionsCount;
    NEnginePrimitiveManagerRepeatedStaticMeshes::CSubsectionElement* SubSections;
    C4DVector* ObjectMatricies;
    C4DVector* ObjectOffsets;
    unsigned char* WindDelayArray;
    float* LandscapeNormalArray;
    CEnginePrimitiveHandle PrimitiveHandle;
};
FABLE_STATIC_ASSERT_AT(30, sizeof(CLocalDetailPrimitiveRepeatedMesh) == 0x60);
FABLE_STATIC_ASSERT_AT(31, sizeof(NEnginePrimitiveManagerRepeatedStaticMeshes::CSubsectionElement) == 0x50);
#endif
#endif
