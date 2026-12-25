#ifndef FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
#define FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
// CLocalDetailPrimitiveMesh : CLocalDetailPrimitiveBase : CMovableResource (RTTI in Fable.exe), 0x74 bytes. Names and members: Ego_r.pdb and FableWin.pdb.
// Class table 0x012A7E04, 10 slots; the slots 1, 2, 3, 4, 6 and 7 are the base's. Needs the switches of engine/CLocalDetailPrimitiveMeshZSpriteBatch.h.
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
class CLocalDetailPrimitiveMesh : public CLocalDetailPrimitiveBase {
public:
    CLocalDetailPrimitiveMesh(const CLocalDetailObjectCollectionType* type, CLocalDetailCacheMap* map);   // 0x00BDFB50
    virtual ~CLocalDetailPrimitiveMesh();                                // slot 0  0x00BDFD60, body 0x00BDFD80
    virtual void AddObjectsToPrimitiveRenderer();                        // slot 5  0x00BFA920
    virtual bool Load(CDataInputStream& stream);                         // slot 8  0x00BFA0F0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;                 // slot 9  0x00BDFBA0
    static void __fastcall operator delete(void* block, CMovableResource* owner);   // 0x00BF9920
    static void __fastcall operator delete(void* block) { operator delete(block, (CMovableResource*)0); }   // FableWin.pdb ??3CLocalDetailPrimitiveMesh@@SIXPAX@Z, expanded in 0x00BDFD60
private:
    CMatrix3x4 Matrix;                                                   // +0x38
    float Scale;                                                         // +0x68
    CEnginePrimitiveHandle PrimitiveHandle;                              // +0x6C
};
FABLE_STATIC_ASSERT(sizeof(CLocalDetailPrimitiveMesh) == 0x74);
#endif // FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
