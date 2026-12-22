#ifndef FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVEMESH_H
#define FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVEMESH_H
// Row 0x0067F7B0. RTTI .?AVCPhysicalPrimitiveMesh@NHitLocations@@ : CPhysicalPrimitiveBase, vftable 0x0125B9B0, 12 slots; no members (FableWin.pdb and
//   Ego_r.pdb: size 4) and a compiler-generated destructor.
//   The base class and EPhysicalPrimitiveType are those of engine/NHitLocations_CPhysicalPrimitiveSphere.h; its opt-ins apply here.
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"
namespace NHitLocations {
class CPhysicalPrimitiveMesh : public CPhysicalPrimitiveBase {
public:
 virtual CPhysicalPrimitiveBase* Alloc() const;                            // slot 1  0x0067F790
 virtual CCharString GetToken() const;                                     // slot 2  0x0067F5B0
 virtual EPhysicalPrimitiveType GetType() const;                           // slot 3  0x0067F5D0
 virtual bool Init(CPersistContext&,const CCharString&);                   // slot 4  0x00814B80
 virtual void TransferBinaryIn(CMemoryDataInputStream&);                   // slot 5  0x00814B90
 virtual void TransferBinaryOut(CDataOutputStream&) const;                 // slot 6  0x00814BA0
 virtual bool GetFirstIntersectionWithFiniteLine(const CThing&,const C3DVector&,const C3DVector&,C3DVector&,C3DVector&,float) const;   // slot 7  0x00815070
 virtual bool GetFirstIntersectionWithTriangle(const CThing&,const std::vector<C3DVector>&,C3DVector&,C3DVector&,float) const;   // slot 8  0x00815770
 virtual bool IsPosInside(const CThing&,const C3DVector&) const;           // slot 9  0x00814BB0
 virtual C3DVector GetClosestPointToPos2D(const CThing&,const C3DVector&,C3DVector&) const;   // slot 10 0x00814BC0
 virtual void GetBoundingSphere(const CThing&,C3DVector&,float&) const;    // slot 11 0x00815200
};
}
FABLE_STATIC_ASSERT(sizeof(NHitLocations::CPhysicalPrimitiveMesh)==4);
#endif
