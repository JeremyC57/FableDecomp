// QuadricOptimiserInternals::COptimisedVertex::InterpolateGroups(const COptimisedVertex& other, float t) -- blend the vertex's bone-group weights towards another vertex's: scale every own weight by (1 - t), then add t times each of the other's weights (creating missing groups at 0)
// Leaf: ?InterpolateGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV12@M@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC8720, 251 bytes, thiscall `ret 8`.
// Identity: Ego_r.pdb `?InterpolateGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV12@M@Z`; the walked map at
//   +0x9C is COptimisedVertex::Groups (map<unsigned long, float>, Ego_r +0xA0 less the 4 bytes CIndexList FaceList
//   loses as a 12-byte STLport vector), and the inserter it calls is the landed map<unsigned long, float>
//   _Rb_tree::insert_unique(const value_type&) 0x00AD3EF0. The catalog's "QuadricOptimiser_UpdateQuadricCosts" is
//   descriptive.
// Callees: _Rb_tree<unsigned long, pair<const unsigned long, float>, ...>::insert_unique(const value_type&) @ 0x00AD3EF0
//   ({iterator, bool} through the hidden pointer); the iterator increments are STLport's _Rb_global::_M_increment inline.
// Layout: engine/QuadricOptimiserTypes.h (COptimisedVertex): Position/Normal/TextureCoord +0/+0xC/+0x18,
//   PositionError (CQuadric) +0x28, Cost +0x80, FaceList +0x84 (12-byte vector), Exists +0x90, UniqueIndex +0x94,
//   OutputIndex +0x98, Groups +0x9C, PairContractions +0xA8.
// Shape: `w = other weight * t; Groups.insert(value_type(key, 0)).first->second += w` -- the weight is a named local
//   computed before the call; the value_type temporary's 0.0f store is hoisted out of the loop only when VC7.1 can see
//   that neither insert_unique nor _M_insert writes the value: the unit has the STLport bodies of both (their own rows
//   are 0x00AD3EF0 and 0x00AD3440); VC7.1 keeps the calls without any inline control.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include "stlport/fable_map.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {
void COptimisedVertex::InterpolateGroups(const COptimisedVertex& other, float t)
{
    std::map<unsigned long, float>::iterator it;
    for (it = Groups.begin(); it != Groups.end(); ++it)
        it->second *= 1.0f - t;
    for (std::map<unsigned long, float>::const_iterator o = other.Groups.begin(); o != other.Groups.end(); ++o) {
        float weight = o->second * t;
        Groups.insert(std::map<unsigned long, float>::value_type(o->first, 0.0f)).first->second += weight;
    }
}
}
