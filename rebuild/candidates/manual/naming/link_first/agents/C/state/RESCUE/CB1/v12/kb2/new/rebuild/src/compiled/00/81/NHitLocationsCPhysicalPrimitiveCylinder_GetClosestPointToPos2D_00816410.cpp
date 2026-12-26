// 00816410 NHitLocations::CPhysicalPrimitiveCylinder::GetClosestPointToPos2D -- statements and local names from FableWin.pdb / FableWin 0x024E4760
// Flags: /Gr
// Leaf: ?GetClosestPointToPos2D@CPhysicalPrimitiveCylinder@NHitLocations@@UBE?AVC3DVector@@ABVCThing@@ABV3@AAV3@@Z
// Bracket: `vec_x.Dot(vec_x) - (vec_y.Dot(vec_y))` in the functor arguments -- the no-code PAREN tuple moves VC7.1's 81-tuple scheduling cut so
//   `mov edx,[esp+0x60]` lands where retail 0x00816669 has it (EXTRA_RULES 2026-11-19 owner: grouping brackets are an accepted lever).
// The same-TU instantiation NMaths::GetRootsNumerically<CVeryRandomFunction...> (retail 0x008185B0, landed row) with its body visible.
// The same-source callee GetCylinderBaseAndTop 0x008158D0 (landed row) has its real body ahead of this function (the in-TU copy is
// byte-identical to retail 0x008158D0, 460 bytes): base reaches GetDummyObject, top does not, so top shares a slot (frame 0x60).
// IsNonZero: FableWin donor 0x01B4F100 order (C3DVECTOR_ISNONZERO_ORIGINAL_YXZ).
// The grouping parentheses round vec_y.Dot(vec_y) leave one no-code PAREN tuple, which puts the end of VC7.1's 81-tuple scheduling
// region right after the closest_pos copy (c2 region trace), so roots._M_finish is loaded after the copy's three stores as at 0x00816669.
// Pick-any: ??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@IABV?$allocator@M@1@@Z (bound 0x00450E3A, NEQ, not referenced by the
// leaf) comes with the landed 0x008185B0 source this row includes; the landed row's own object holds the identical copy (bytes and
// relocations); debt already at HEAD (EXTRA_RULES 2026-11-21).
#include "../src/compiled/00/81/NMaths_GetRootsNumericallyCVeryRandomFunctionToFindThe_008185b0.cpp"
extern "C" { double __cdecl sqrt(double); }
#pragma intrinsic(sqrt)
extern const float DELTA_NOTIONAL_ZERO;                         // 0x0129BA3C
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATRADIUS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CDefString.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NHitLocations_CPhysicalPrimitiveBase.h"

namespace NHitLocations {
class CPhysicalPrimitiveCylinder : public CPhysicalPrimitiveBase {
public:
    CDefString    BaseName;                                     // +0x04
    float         Radius;                                       // +0x08
    float         Height;                                       // +0x0c
    float GetCylinderHeight(const CThing& thing) const
    {
        CDefPointer<const CThingBaseDef> def = thing.GetPBaseDef();
        float height = Height;
        if (height < DELTA_NOTIONAL_ZERO)
            height = def->MeshHeight;
        return height;
    }
    float GetCylinderRadius(const CThing& thing) const
    {
        float radius = Radius;
        if (radius < DELTA_NOTIONAL_ZERO) {
            radius = thing.GetPhysicsTC()->GetRadius();
            if (thing.GetTypeFlags() & 8)
                radius = static_cast<const CThingCreatureBase&>(thing).GetCombatRadius();
        }
        return radius;
    }
    void GetCylinderBaseAndTop(const CThing& thing, C3DVector& base, C3DVector& top) const;   // 0x008158D0
    virtual C3DVector GetClosestPointToPos2D(const CThing& owner, const C3DVector& pos, C3DVector& line_out) const;
};

// The same-source callee 0x008158D0 (landed row; real body, compiled ahead of this function as in retail).
void CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop(const CThing& thing, C3DVector& base, C3DVector& top) const
{
    const CTCPhysicsBase* physics = thing.GetPhysicsTC();
    CDefPointer<const CThingBaseDef> def = thing.GetPBaseDef();
    if (BaseName == "") {
        const CRightHandedSet& rhs = physics->GetRHSet();
        C3DVector up = rhs.GetUp();
        base = up * def->MeshHeightOffset + physics->GetPosition();
        top = up * def->MeshHeight + base;
    }
    else {
        CRightHandedSet rhs;
        {
            CCharString name = BaseName.GetString();
            thing.GetTCGraphicAppearance()->GetDummyObject(name, 0, 0, base, rhs, 1.0f);
        }
        C3DVector up = rhs.GetUp();
        top = up * GetCylinderHeight(thing) + base;
    }
}

C3DVector CPhysicalPrimitiveCylinder::GetClosestPointToPos2D(const CThing& owner, const C3DVector& pos, C3DVector& line_out) const
{
    C3DVector base;
    C3DVector top;
    GetCylinderBaseAndTop(owner, base, top);
    float rad = GetCylinderRadius(owner);
    C3DVector axis = top - base;
    axis.Z = 0.0f;
    float mag = axis.GetAccurateMagnitude();
    C3DVector ellipse_centre = base + axis / 2.0f;
    float min_amp = rad;
    float max_amp;
    C3DVector ax_maj;
    C3DVector ax_min;
    if (mag > rad) {
        ax_maj = axis / mag;
        ax_min = ax_maj.CrossWithUp();
        max_amp = mag / 2.0f;
    } else {
        ax_maj = C3DVector(1.0f, 0.0f, 0.0f);
        ax_min = C3DVector(0.0f, 1.0f, 0.0f);
        max_amp = rad;
    }
    C3DVector vec_x = ax_maj * max_amp;
    C3DVector vec_y = ax_min * min_amp;
    C3DVector out_vector = ellipse_centre - pos;
    out_vector.Z = 0.0f;
    std::vector<float> roots = NMaths::GetRootsNumerically(0.0f, 1.0f,
        CVeryRandomFunctionToFindThePointOnAnElipseThatIsClosestToAPoint(vec_x.Dot(out_vector), -vec_y.Dot(out_vector),
                                                                         vec_x.Dot(vec_x) - (vec_y.Dot(vec_y))), 2, 0);
    C3DVector closest_pos(pos);
    if (roots.size() == 2) {
        float thet1 = roots[0];
        float thet2 = roots[1];
        C3DVector extreme_pos1 = ellipse_centre + vec_x * GFSin(thet1) + vec_y * GFCos(thet1);
        C3DVector extreme_pos2 = ellipse_centre + vec_x * GFSin(thet2) + vec_y * GFCos(thet2);
        if ((extreme_pos1 - pos).GetSquaredMagnitude() < (extreme_pos2 - pos).GetSquaredMagnitude())
            closest_pos = extreme_pos1;
        else
            closest_pos = extreme_pos2;
    }
    line_out = closest_pos - ellipse_centre;
    line_out.Z = 0.0f;
    if (line_out.IsNonZero())
        line_out.AccurateNormalise();
    return closest_pos;
}
}