#ifndef FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_H
#define FABLE_ENGINE_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_H
// Base class, virtual functions, members and names from Ego_r.pdb; the slots as in the class table 0x0125BA4C of Fable.exe (12 slots), the offsets
// as its functions read them. Both PDBs mark the constructors, the destructor and operator= as made by the compiler: they are not declared.
#include "engine/CDefString.h"
#include "engine/NHitLocations_EPhysicalPrimitiveType.h"
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"
namespace NHitLocations {
class CPhysicalPrimitiveCylinder : public CPhysicalPrimitiveBase {
public:
    virtual CPhysicalPrimitiveBase* Alloc() const;                                   // slot 1 0x0067FDD0
    virtual CCharString GetToken() const;                                            // slot 2 0x0067F740
    virtual EPhysicalPrimitiveType GetType() const;                                  // slot 3 0x0067F760
    virtual bool Init(CPersistContext& context, const CCharString& params);          // slot 4 0x00816150
    virtual void TransferBinaryIn(CMemoryDataInputStream& stream);                   // slot 5 0x008156A0
    virtual void TransferBinaryOut(CDataOutputStream& stream) const;                 // slot 6 0x00815010
    virtual bool GetFirstIntersectionWithFiniteLine(const CThing& thing, const C3DVector& start, const C3DVector& end,
                                                    C3DVector& position, C3DVector& normal, float radius) const;   // slot 7 0x00815BA0
    virtual bool GetFirstIntersectionWithTriangle(const CThing& thing, const std::vector<C3DVector>& triangle,
                                                  C3DVector& position, C3DVector& normal, float radius) const;     // slot 8 0x00815C40
    virtual bool IsPosInside(const CThing& thing, const C3DVector& pos) const;       // slot 9 0x00815CE0
    virtual C3DVector GetClosestPointToPos2D(const CThing& thing, const C3DVector& pos, C3DVector& direction) const;   // slot 10 0x00816410
    virtual void GetBoundingSphere(const CThing& thing, C3DVector& centre, float& radius) const;   // slot 11 0x00815AA0
    float GetCylinderRadius(const CThing& thing) const;    // expanded by its callers in Fable.exe
    float GetCylinderHeight(const CThing& thing) const;    // expanded by its callers in Fable.exe
    void GetCylinderBaseAndTop(const CThing& thing, C3DVector& base, C3DVector& top) const;   // 0x008158D0
private:
    CDefString BaseName;    // +0x04
    float Radius;           // +0x08
    float Height;           // +0x0C
};
}
FABLE_STATIC_ASSERT(sizeof(NHitLocations::CPhysicalPrimitiveCylinder) == 16);
#ifdef FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS   // needs CThing, CThingCreatureBase and CTCPhysicsBase
inline float NHitLocations::CPhysicalPrimitiveCylinder::GetCylinderRadius(const CThing& thing) const
{
    float radius = Radius;
    if (radius < DELTA_NOTIONAL_ZERO) {
        radius = thing.GetPhysicsTC()->GetRadius();
        if (thing.GetTypeFlags() & 8)
            radius = static_cast<const CThingCreatureBase&>(thing).GetCombatRadius();
    }
    return radius;
}
#endif
#ifdef FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_HEIGHT   // needs CThing and CThingBaseDef
inline float NHitLocations::CPhysicalPrimitiveCylinder::GetCylinderHeight(const CThing& thing) const
{
    CDefPointer<const CThingBaseDef> def = thing.GetPBaseDef();
    float height = Height;
    if (height < DELTA_NOTIONAL_ZERO)
        height = def->MeshHeight;
    return height;
}
#endif
#endif
