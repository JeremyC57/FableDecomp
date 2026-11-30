// CThingFilter_In2DRangeLimit::operator()(const CThing& thing) const -- true when the thing has a physics component and its XY distance from Pos is at least MinRange and below MaxRange
// Leaf: ??RCThingFilter_In2DRangeLimit@@QBE_NABVCThing@@@Z
// NF535 (2026-11-30; NF533-2, R489-3): the parameter retyped `T*` -> `const T&` (operator() const) inside the row-local
//   filter model (the filter class has no engine header; DEBT); the self is now its Ego_r.pdb + FableWin.pdb spelling. The const CThing::GetPhysicsTC() const returns the component as const.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A7700, length 115 bytes (+ int3 padding).
// Callees: none (x87 only).
// Layout: PDB CThingFilter_In2DRangeLimit { C3DVector Pos; float MinRange (+0x0c); float MaxRange (+0x10); } (20 bytes).
// Retail CThing holds PhysicsTC at +0x60; the component's position is the C3DVector at +0x0C (same model as the
// landed sibling CThingFilter_In2DRange 0x006A76B0).
// Shape: each range test recomputes both deltas from memory, so the test is a file-static inline helper over two
// C3DVector references (a member helper or one function body lets VC7.1 CSE the deltas through the frame);
// `return !A && B;` gives the int `mov eax,1` / `xor eax,eax` tails, the absent component the byte `xor al,al`.
#include "engine/C3DVector.h"

class CTCPhysicsBase { public:
    void*     __vftable;
    unsigned char _pad04[8];
    C3DVector m_position;                           // +0x0c
};

#include "engine/CThing.h"

class CThingFilter_In2DRangeLimit { public:
    C3DVector Pos;                                  // +0x00
    float     MinRange;                             // +0x0c
    float     MaxRange;                             // +0x10
    bool operator()(const CThing& thing) const;
};

static inline bool In2DRange(const C3DVector& a, const C3DVector& b, float range)
{
    float dx = a.X - b.X;
    float dy = a.Y - b.Y;
    return dx * dx + dy * dy < range * range;
}

bool CThingFilter_In2DRangeLimit::operator()(const CThing& thing) const
{
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    if (physics) {
        return !In2DRange(Pos, physics->m_position, MinRange) && In2DRange(Pos, physics->m_position, MaxRange);
    }
    return false;
}