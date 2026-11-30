// CFilter_Bind3<CThingFilter_OverlappingArea,CThingFilter_HasNavigationInformation,CThingFilter_IsInQuestOrNullQuest>::operator()(const CThing& thing) const -- the combined filter: the thing's ceil-rounded bounding circle overlaps the area, it has navigation information (virtual slot 55, reached through either arm of the physics slot-42 test) and it is in the quest or no quest
// Grade: RELOCATION_MATCH retry1 (retail_asm) -- the Bind3 filter out of line (by-reference filters as GetAllThings 0x00516200 inlines them), landed engine CeilToLong asm helper, area grown in place
// Leaf: ??$?RVCThing@@
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail-asm: 0x00511620 `fadd [ebp-10h]` + 0x00511623 `fistp dword ptr [ebp-8]` -- the engine inline-assembly GFFloatToLongCeil(landed 0x00772720 / 0x006A68F0); VC7.1 C++ (long)x calls _ftol.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongCeil.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005115E0, length 299 bytes (+ int3 padding), `ret 4`, ebp frame. No code or data
//   references (an unreferenced out-of-line instantiation); the parked label is global::parked_005115e0.
// Identity: the out-of-line copy of the Bind3 filter that GetAllThings 0x00516200 inlines (same three filters in the same order,
//   held by reference: this+0 -> the area filter, this+8 -> the quest filter); CFilter_Bind3 is the Ego_r.pdb template.
// Callees: CTCPhysicsBase::GetBoundingInfo(C3DVector&, float&) const @ 0x006AF640, CThingFilter_IsInQuestOrNullQuest::operator()
//   @ 0x006A7C60, __ftol2 @ 0x00BFEA70 (six times).
#include "fable_compiler.h"
#include "engine/CThing.h"

// ---- the overlapping-area filter (inline in retail) ----------------------------------------------------------------
#include "engine/C3DVector.h"
class C2DBoxI { public:
    long X0, Y0, X1, Y1;
    C2DBoxI() {}
    C2DBoxI(const C2DBoxI& o) : X0(o.X0), Y0(o.Y0), X1(o.X1), Y1(o.Y1) {}
};
#define VSLOTS10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
class CTCPhysicsBase {
public:
    VSLOTS10(0) VSLOTS10(1) VSLOTS10(2) VSLOTS10(3)
    virtual void v40(); virtual void v41();
    virtual bool IsNavigationObstacle() const;        // slot 42 (+0xa8)
    void GetBoundingInfo(C3DVector& centre, float& radius) const;   // 0x006AF640 (Ego_r.pdb: const, by reference)
};
// the engine's inline-assembly ceil helper (the landed CTCShop::GetMaxStock 0x00772720 / CThingPhysical::ModifyHealth 0x006A68F0 CeilToLong, verbatim)
#include "engine/GFFloatToLongCeil.h"
// NF537 (2026-11-30; F535-2 / NF533 C2h, R491-6): the inline filter body takes the if-wrapped form (`if (physics) { ... } return false;`, the
//   false exit laid out last) of the landed sibling emitters 0x00511710 / 0x00511810 / 0x00511910 / 0x005163B0 / 0x00516530 / 0x005166B0, so
//   this object's pick-any ??RCThingFilter_OverlappingArea@@QBE_NABVCThing@@@Z copy reads EQ at 0x0050EF30 (242 bytes; the early-return
//   form emitted 238). The inlined leaf is unchanged (raw-equal).
class CThingFilter_OverlappingArea {
public:
    const C2DBoxI* Area;                              // +0x00
    FABLE_FORCEINLINE bool operator()(const CThing& thing) const
    {
        const const CTCPhysicsBase* physics = thing.GetPhysicsTC();
        if (physics) {
            C3DVector centre;
            float radius;
            physics->GetBoundingInfo(centre, radius);
            radius = (float)GFFloatToLongCeil(radius);
            C2DBoxI area(*Area);
            area.X1 = (long)((float)area.X1 + radius);
            area.X0 = (long)((float)area.X0 - radius);
            area.Y0 = (long)((float)area.Y0 - radius);
            area.Y1 = (long)((float)area.Y1 + radius);
            long x = (long)centre.X;
            long y = (long)centre.Y;
            return x >= area.X0 && x < area.X1 && y >= area.Y0 && y < area.Y1;
        }
        return false;
    }
};
// The thing's navigation query (virtual slot 55, +0xdc) reached through two inline paths (physics obstacle or not)
// that both end in the same virtual call, as in retail.
struct CThingVirtuals {
    VSLOTS10(0) VSLOTS10(1) VSLOTS10(2) VSLOTS10(3) VSLOTS10(4)
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual bool HasNavigationInformation() const;    // slot 55 (+0xdc)
};
class CThingFilter_HasNavigationInformation {
public:
    FABLE_FORCEINLINE bool operator()(const CThing& thing) const
    {
        const CTCPhysicsBase* physics = thing.GetPhysicsTC();
        const CThingVirtuals& v = *(const CThingVirtuals*)&thing;
        if (physics && physics->IsNavigationObstacle())
            return v.HasNavigationInformation();
        return v.HasNavigationInformation();
    }
};
class CThingFilter_IsInQuestOrNullQuest {
public:
    const void* QuestSectionName;
    bool operator()(const CThing& thing) const;       // 0x006A7C60
};
template <class A, class B, class C> class CFilter_Bind3 { public:   // the three filters, held by reference
    const A& First;
    const B& Second;
    const C& Third;
    template <class T> bool operator()(const T& thing) const { return First(thing) && Second(thing) && Third(thing); }
};

typedef CFilter_Bind3<CThingFilter_OverlappingArea, CThingFilter_HasNavigationInformation, CThingFilter_IsInQuestOrNullQuest> CNavFilter;
template bool CNavFilter::operator()<CThing>(const CThing&) const;