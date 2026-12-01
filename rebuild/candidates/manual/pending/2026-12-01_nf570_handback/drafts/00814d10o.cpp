// CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine(CThing* thing, const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal, long unused) -- build the world sphere (dummy-object origin, radius or the thing's physics radius when unset) and intersect the segment with it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814D10, length 127 bytes.
// Leaf: ?GetFirstIntersectionWithFiniteLine@CPhysicalPrimitiveSphere@@QBE_NPAVCThing@@ABVC3DVector@@1PAV3@2J@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Callees: CPhysicalPrimitiveSphere::GetDummyObjectOrigin(CThing*) @ 0x00814C70 (C3DVector by hidden pointer),
// CThingCreatureBase::GetCombatRadius @ 0x00661F90, CSphere::GetFirstIntersectionWithFiniteLine @ 0x00A58790.
// Constant: 0.0001f @ 0x0129BA3C (the "radius unset" threshold).
// Layout: Ego_r.pdb CPhysicalPrimitiveSphere {vptr, CDefString BaseName +4, float Radius +8}; CSphere {Radius, Base}.
// The thing is modelled locally (retail CThing is smaller than the PDB one): def +0x60 (collision radius at def+0x34),
// flags byte +0x6c (bit 3 = creature).
// Shape: the radius stays on the x87 stack (`fcom` without pop; the then-arm drops it with `fstp st(0)`); the thing's
// radius reads the def radius first and replaces it by the creature's combat radius under the flag (an inline
// GetPhysicsRadius); the CSphere temporary takes the radius then the centre; the sixth argument is unused; `ret 18h`.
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
public:
    float GetCombatRadius() const;   // 0x00661F90
};
inline float CThing::GetPhysicsRadius()
{
    float radius = m_pDef->CollisionRadius;
    if (m_flags & 8)
        radius = ((CThingCreatureBase*)this)->GetCombatRadius();
    return radius;
}
// Naming (NF570, 2026-12-01): callee-only rebind of the two callees to their PDB spellings (T1 tracker; the target self rows' Leaf):
//   0x00A58790 ?GetFirstIntersectionWithFiniteLine@CSphere@NBBBMaths@@QBE_NABVC3DVector@@0AAV3@1@Z (was
//     ?GetFirstIntersectionWithFiniteLine@CSphere@@QBE_NABVC3DVector@@0PAV2@1@Z): the row-local sphere takes engine/CSphere.h's
//     namespace and reference parameters (NF544-1; the header's constructor is out of line, retail builds the temporary inline,
//     so the local inline constructor stays); the out pointers are passed as references (never null-tested or reseated here).
//   0x00814C70 ?GetSphereBase@CPhysicalPrimitiveSphere@NHitLocations@@QBE?AVC3DVector@@ABVCThing@@@Z (was
//     ?GetDummyObjectOrigin@CPhysicalPrimitiveSphere@@QBE?AVC3DVector@@PAVCThing@@@Z): engine/NHitLocations_CPhysicalPrimitiveSphere.h
//     declares it public; bodiless declaration here (the header pulls STLport and the shared CThing), called on the same `this`.
namespace NBBBMaths {
class CSphere { public:
    float     Radius;                              // +0x00
    C3DVector Base;                                // +0x04
    CSphere(const C3DVector& base, float radius) : Radius(radius), Base(base) { }   // engine/CSphere.h / FableWin.pdb order
    bool GetFirstIntersectionWithFiniteLine(const C3DVector& start, const C3DVector& end, C3DVector& point, C3DVector& normal) const;   // 0x00A58790
};
}
namespace NHitLocations {
class CPhysicalPrimitiveSphere { public: C3DVector GetSphereBase(const CThing& thing) const; };   // 0x00814C70
}
class CDefString { public: long TablePos; };
struct CPhysicalPrimitiveSphere {
    virtual void v00();
    CDefString BaseName;                           // +0x04
    float      Radius;                             // +0x08
    float GetRadius(CThing* thing) const
    {
        float radius = Radius;
        if (radius < 0.0001f)
            radius = thing->GetPhysicsRadius();
        return radius;
    }
    bool GetFirstIntersectionWithFiniteLine(CThing* thing, const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal, long unused) const;
    bool IsPosInside(CThing* thing, const C3DVector& pos) const;
    void GetBoundingSphere(CThing* thing, C3DVector& centre, float& radius) const;
};

bool CPhysicalPrimitiveSphere::GetFirstIntersectionWithFiniteLine(CThing* thing, const C3DVector& start, const C3DVector& end, C3DVector* point, C3DVector* normal, long unused) const
{
    C3DVector centre = reinterpret_cast<const NHitLocations::CPhysicalPrimitiveSphere*>(this)->GetSphereBase(*thing);
    NBBBMaths::CSphere sphere(centre, GetRadius(thing));
    return sphere.GetFirstIntersectionWithFiniteLine(start, end, *point, *normal);
}