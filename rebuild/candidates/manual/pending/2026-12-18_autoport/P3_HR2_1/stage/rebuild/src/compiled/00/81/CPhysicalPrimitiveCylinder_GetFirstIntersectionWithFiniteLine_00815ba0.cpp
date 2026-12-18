// CPhysicalPrimitiveCylinder::GetFirstIntersectionWithFiniteLine(CThing* thing, const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal, long unused) -- build the world cylinder (the transformed dummy-object axis, radius or the thing's physics radius when unset) and intersect the segment with it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815BA0, length 158 bytes (+ int3 padding).
// Leaf: ?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveCylinder@@QBE_NPAVCThing@@ABVC3DVector@@1PAV3@2J@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Callees: CPhysicalPrimitiveCylinder::GetDummyObjectOriginTransformed(CThing*, C3DVector&, C3DVector&) @ 0x008158D0,
// CThingCreatureBase::GetCombatRadius @ 0x00661F90, CCylinder::GetFirstIntersectionWithFiniteLine @ 0x00A59FD0.
// Constant: 0.0001f @ 0x0129BA3C (the "radius unset" threshold).
// Layout: Ego_r.pdb CPhysicalPrimitiveCylinder {vptr, CDefString BaseName +4, float Radius +8, float Height +0xc};
// CCylinder {Radius, AxisBottom, AxisTop}; the thing as in CPhysicalPrimitiveSphere 0x00814D10 (def +0x60, flags +0x6c).
// Shape: as the sphere rows -- the radius kept on the x87 stack (`fcom`, then-arm `fstp st(0)`), the inline physics radius
// reading the def radius before the creature-flag test; the CCylinder temporary takes the radius, then both axis points;
// the last argument is unused; `ret 18h`.
#include "engine/C3DVector.h"
struct CThingDef_Physics {                         // the thing's definition (only the collision radius is read)
    unsigned char _pad[0x34];
    float         CollisionRadius;                 // +0x34
};
class CThing { public:
    unsigned char      _pad00[0x60];
    CThingDef_Physics* m_pDef;                     // +0x60
    unsigned char      _pad64[0x08];
    unsigned char      m_flags;                    // +0x6c (bit 3: a creature)
    float GetPhysicsRadius();
};
class CThingCreatureBase : public CThing { public:
    float GetCombatRadius() const;                       // 0x00661F90   // naming step 3: ?GetCombatRadius@CThingCreatureBase@@QBEMXZ (PDB access/const)
};
inline float CThing::GetPhysicsRadius()
{
    float radius = m_pDef->CollisionRadius;
    if (m_flags & 8)
        radius = ((CThingCreatureBase*)this)->GetCombatRadius();
    return radius;
}
struct CCylinder {
    float     Radius;                              // +0x00
    C3DVector AxisBottom;                          // +0x04
    C3DVector AxisTop;                             // +0x10
    CCylinder(float radius, const C3DVector& bottom, const C3DVector& top) : Radius(radius), AxisBottom(bottom), AxisTop(top) { }
    bool GetFirstIntersectionWithFiniteLine(const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal) const;   // 0x00A59FD0
    bool GetFirstIntersectionWithTriangle(const void* triangle, C3DVector* point, C3DVector* normal) const;                           // 0x00A593F0
};
class CDefString { public: long TablePos; };
struct CPhysicalPrimitiveCylinder {
    virtual void v00();
    CDefString BaseName;                           // +0x04
    float      Radius;                             // +0x08
    float      Height;                             // +0x0c
    void GetDummyObjectOriginTransformed(CThing* thing, C3DVector& bottom, C3DVector& top) const;   // 0x008158D0
    float GetRadius(CThing* thing) const
    {
        float radius = Radius;
        if (radius < 0.0001f)
            radius = thing->GetPhysicsRadius();
        return radius;
    }
    bool GetFirstIntersectionWithFiniteLine(CThing* thing, const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal, long unused) const;
    bool GetFirstIntersectionWithTriangle(CThing* thing, const void* triangle, C3DVector* point, C3DVector* normal, long unused) const;
};

namespace NHitLocations { class CPhysicalPrimitiveCylinder { public: void GetCylinderBaseAndTop(CThing const&, C3DVector&, C3DVector&) const; }; }   // 0x008158D0 (PDB spelling ?GetCylinderBaseAndTop@CPhysicalPrimitiveCylinder@NHitLocations@@QBEXABVCThing@@AAVC3DVector@@1@Z) bodiless declaration: the class has no shared header yet
bool CPhysicalPrimitiveCylinder::GetFirstIntersectionWithFiniteLine(CThing* thing, const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal, long unused) const
{
    C3DVector bottom;
    C3DVector top;
    reinterpret_cast<const NHitLocations::CPhysicalPrimitiveCylinder*>(this)->NHitLocations::CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop(*(thing), bottom, top);
    CCylinder cylinder(GetRadius(thing), bottom, top);
    return cylinder.GetFirstIntersectionWithFiniteLine(start, end, point, normal);
}