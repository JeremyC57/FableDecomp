#ifndef FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_H
#define FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_H
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CThing;class CPersistContext;class CMemoryDataInputStream;class CDataOutputStream;
namespace NHitLocations{enum EPhysicalPrimitiveType;}
namespace NHitLocations{class CPhysicalPrimitiveBase {
public:
 virtual ~CPhysicalPrimitiveBase();
 virtual NHitLocations::CPhysicalPrimitiveBase * Alloc() const = 0;
 virtual CCharString GetToken() const = 0;
 virtual NHitLocations::EPhysicalPrimitiveType GetType() const = 0;
 virtual bool Init(CPersistContext & p0, const CCharString & p1) = 0;
 virtual void TransferBinaryIn(CMemoryDataInputStream & p0) = 0;
 virtual void TransferBinaryOut(CDataOutputStream & p0) const = 0;
 virtual bool GetFirstIntersectionWithFiniteLine(const CThing & p0, const C3DVector & p1, const C3DVector & p2, C3DVector & p3, C3DVector & p4, float p5) const = 0;
 virtual bool GetFirstIntersectionWithTriangle(const CThing & p0, const std::vector<C3DVector,std::allocator<C3DVector> > & p1, C3DVector & p2, C3DVector & p3, float p4) const = 0;
 virtual bool IsPosInside(const CThing & p0, const C3DVector & p1) const = 0;
 virtual C3DVector GetClosestPointToPos2D(const CThing & p0, const C3DVector & p1, C3DVector & p2) const = 0;
 virtual void GetBoundingSphere(const CThing & p0, C3DVector & p1, float & p2) const = 0;
#ifndef FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS   // both PDBs mark these three as made by the compiler
 CPhysicalPrimitiveBase(const NHitLocations::CPhysicalPrimitiveBase & p0);
 CPhysicalPrimitiveBase();
 NHitLocations::CPhysicalPrimitiveBase & operator=(const NHitLocations::CPhysicalPrimitiveBase & p0);
#endif
};}
FABLE_STATIC_ASSERT_AT(26, sizeof(NHitLocations::CPhysicalPrimitiveBase)==4);
#ifdef FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
// Opt-in (CX1 CX1_PPBASE_1, 2026-12-20, row 0x0067F560): the empty virtual destructor defined inline, as retail's header most likely did: retail's
// deleting destructors 0x0067F570 (this class) and 0x0067F770 (CPhysicalPrimitiveCylinder) expand it (the vftable store) instead of calling
// 0x0067F560, and the landed 0x0067FDD0 already emits it as a pick-any copy. 0x0067F560 is that pick-any COMDAT (FableWin.pdb
// ??1CPhysicalPrimitiveBase@NHitLocations@@UAE@XZ). Off by default; placed after the class so no default-path line moves; no layout change.
inline NHitLocations::CPhysicalPrimitiveBase::~CPhysicalPrimitiveBase() {}
#endif
#endif
