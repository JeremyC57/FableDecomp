#ifndef FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVEMESH_H
#define FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVEMESH_H
// Base class, virtual functions, members and names from Ego_r.pdb; the slots as in the class table 0x0125B9B0 of Fable.exe (12 slots), the offsets
// as its functions read them. Both PDBs mark the constructors, the destructor and operator= as made by the compiler: they are not declared.
#include "engine/NHitLocations_EPhysicalPrimitiveType.h"
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"
namespace NHitLocations {
class CPhysicalPrimitiveMesh : public CPhysicalPrimitiveBase {
public:
    virtual CPhysicalPrimitiveBase* Alloc() const;                                   // slot 1 0x0067F790
    virtual CCharString GetToken() const;                                            // slot 2 0x0067F5B0
    virtual EPhysicalPrimitiveType GetType() const;                                  // slot 3 0x0067F5D0
    virtual bool Init(CPersistContext& context, const CCharString& params);          // slot 4 0x00814B80
    virtual void TransferBinaryIn(CMemoryDataInputStream& stream);                   // slot 5 0x00814B90
    virtual void TransferBinaryOut(CDataOutputStream& stream) const;                 // slot 6 0x00814BA0
    virtual bool GetFirstIntersectionWithFiniteLine(const CThing& thing, const C3DVector& start, const C3DVector& end,
                                                    C3DVector& position, C3DVector& normal, float radius) const;   // slot 7 0x00815070
    virtual bool GetFirstIntersectionWithTriangle(const CThing& thing, const std::vector<C3DVector>& triangle,
                                                  C3DVector& position, C3DVector& normal, float radius) const;     // slot 8 0x00815770
    virtual bool IsPosInside(const CThing& thing, const C3DVector& pos) const;       // slot 9 0x00814BB0
    virtual C3DVector GetClosestPointToPos2D(const CThing& thing, const C3DVector& pos, C3DVector& direction) const;   // slot 10 0x00814BC0
    virtual void GetBoundingSphere(const CThing& thing, C3DVector& centre, float& radius) const;   // slot 11 0x00815200
};
}
FABLE_STATIC_ASSERT(sizeof(NHitLocations::CPhysicalPrimitiveMesh) == 4);
#endif
