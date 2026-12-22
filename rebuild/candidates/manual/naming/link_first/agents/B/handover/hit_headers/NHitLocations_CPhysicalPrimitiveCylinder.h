#ifndef FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_H
#define FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_H
// Row 0x0067F770. RTTI .?AVCPhysicalPrimitiveCylinder@NHitLocations@@ : CPhysicalPrimitiveBase, vftable 0x0125BA4C, 12 slots; members, access and the
//   compiler-generated destructor from the FableWin.pdb type record (size 0x10). engine/CDefString.h needs its two opt-ins before this include.
//   The base class and EPhysicalPrimitiveType are those of engine/NHitLocations_CPhysicalPrimitiveSphere.h; its opt-ins apply here.
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"
namespace NHitLocations {
class CPhysicalPrimitiveCylinder : public CPhysicalPrimitiveBase {
public:
 virtual CPhysicalPrimitiveBase* Alloc() const;                            // slot 1  0x0067FDD0
 virtual CCharString GetToken() const;                                     // slot 2  0x0067F740
 virtual EPhysicalPrimitiveType GetType() const;                           // slot 3  0x0067F760
 virtual bool Init(CPersistContext&,const CCharString&);                   // slot 4  0x00816150
 virtual void TransferBinaryIn(CMemoryDataInputStream&);                   // slot 5  0x008156A0
 virtual void TransferBinaryOut(CDataOutputStream&) const;                 // slot 6  0x00815010
 virtual bool GetFirstIntersectionWithFiniteLine(const CThing&,const C3DVector&,const C3DVector&,C3DVector&,C3DVector&,float) const;   // slot 7  0x00815BA0
 virtual bool GetFirstIntersectionWithTriangle(const CThing&,const std::vector<C3DVector>&,C3DVector&,C3DVector&,float) const;   // slot 8  0x00815C40
 virtual bool IsPosInside(const CThing&,const C3DVector&) const;           // slot 9  0x00815CE0
 virtual C3DVector GetClosestPointToPos2D(const CThing&,const C3DVector&,C3DVector&) const;   // slot 10 0x00816410
 virtual void GetBoundingSphere(const CThing&,C3DVector&,float&) const;    // slot 11 0x00815AA0
private:
 CDefString BaseName;                                                      // +0x04
 float Radius;                                                             // +0x08
 float Height;                                                             // +0x0c
};
}
FABLE_STATIC_ASSERT(sizeof(NHitLocations::CPhysicalPrimitiveCylinder)==0x10);
#endif
