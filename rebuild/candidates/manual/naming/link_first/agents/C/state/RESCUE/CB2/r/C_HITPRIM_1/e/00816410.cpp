// 00816410 NHitLocations::CPhysicalPrimitiveCylinder::GetClosestPointToPos2D -- statements and local names from FableWin.pdb / FableWin 0x024E4760
// Flags: /Gr
// Leaf: ?GetClosestPointToPos2D@CPhysicalPrimitiveCylinder@NHitLocations@@UBE?AVC3DVector@@ABVCThing@@ABV3@AAV3@@Z
// Bracket: `vec_x.Dot(vec_x) - (vec_y.Dot(vec_y))` in the functor arguments -- the no-code PAREN tuple moves VC7.1's 81-tuple scheduling cut so
//   `mov edx,[esp+0x60]` lands where retail 0x00816669 has it (EXTRA_RULES 2026-11-19 owner: grouping brackets are an accepted lever).
// The same-TU instantiation NMaths::GetRootsNumerically<CVeryRandomFunction...> (retail 0x008185B0, landed row) with its body visible.
// The same-source callee GetCylinderBaseAndTop 0x008158D0 (its row is a thin row of this file) has its real body ahead of this function (the in-TU copy is
// byte-identical to retail 0x008158D0, 460 bytes): base reaches GetDummyObject, top does not, so top shares a slot (frame 0x60).
// IsNonZero: FableWin donor 0x01B4F100 order (C3DVECTOR_ISNONZERO_ORIGINAL_YXZ).
// The grouping parentheses round vec_y.Dot(vec_y) leave one no-code PAREN tuple, which puts the end of VC7.1's 81-tuple scheduling
// region right after the closest_pos copy (c2 region trace), so roots._M_finish is loaded after the copy's three stores as at 0x00816669.
// Two copies that come with the included file and that nothing calls: the constructor of _Vector_base<float> 0x00450E3A and the copy
// constructor of vector<float> 0x00477428. Fable.exe keeps the size form of both, so they are compiled for size here.
// The bodies are those of STLport 4.6 (_vector.h, _uninitialized.h); __uninitialized_copy<const float*, float*> is 0x0045EFE5.
// Inline-budget: allocate and the uninitialized_copy dispatch are expanded in the two constructors, as in 0x00450E3A and 0x00477428.
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_DEALLOCATE
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
namespace std {
template<> FABLE_FORCEINLINE float* allocator<float>::allocate(size_t n, const void*) { return n != 0 ? (float*)malloc(n * sizeof(float)) : 0; }
template<> inline float* __uninitialized_copy<const float*, float*>(const float* first, const float* last, float* result, const __true_type&)
{
    return last == first ? result : (float*)((char*)memmove(result, first, (const char*)last - (const char*)first) + ((const char*)last - (const char*)first));
}
template<class I, class O> FABLE_FORCEINLINE O uninitialized_copy(I first, I last, O result)
{
    return __uninitialized_copy(first, last, result, __true_type());
}
template<> inline _Vector_base<float, allocator<float> >::_Vector_base(size_t n, const allocator<float>& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}
}
#pragma optimize("y", off)
namespace std {
template<> inline vector<float>::vector(const vector<float>& x) : _Vector_base<float, allocator<float> >(x.size(), x.get_allocator())
{
    _M_finish = uninitialized_copy((const float*)x._M_start, (const float*)x._M_finish, _M_start);
}
}
#pragma optimize("", on)
#include "../src/compiled/00/81/NMaths_GetRootsNumericallyCVeryRandomFunctionToFindThe_008185b0.cpp"
extern "C" { double __cdecl sqrt(double); }
#pragma intrinsic(sqrt)
extern const float DELTA_NOTIONAL_ZERO;                         // 0x0129BA3C
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_RADIUS
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVECYLINDER_HEIGHT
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
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {

// The same-source callee 0x008158D0 (its row is a thin row of this file; real body, compiled ahead of this function as in retail).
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