// CNavigatorAStar::GetRandomNavigablePos(const C3DVector& pos, float distance, const C2DVector& direction, float spread) const -- a navigable point about `distance` along `direction` from pos
// Leaf: ?GetRandomNavigablePos@CNavigatorAStar@@UBE?AVC3DVector@@ABV2@MABVC2DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) 0x00A1BA10, 642 bytes, `ret 14h`.
// Source (FableWin.pdb ?GetRandomNavigablePos@CNavigatorAStar@@UBE?AVC3DVector@@ABV2@MABVC2DVector@@M@Z, debug copy 0x031AD860): the
//   statements and callees as the debug build has them: GetMyNodeAt(pos), !IsNavigable() -> the (pos, distance, true) overload,
//   C2DVector dir(direction); dir.Normalise(); ahead = pos + dir * distance; GetNodeAt(C2DVector(ahead), 0); on the same / equal /
//   neighbouring node `ahead.Z = FindPosZAt(ahead + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true); return ahead;` (member operator+
//   ??HC3DVector@@QBE?BV0@ABV0@@Z and CNavigatorBase::FindPosZAt), else straight / left / right through GetPosInDirection with
//   Rotate(spread * 0.5) (double constant) and Rotate(-spread).
// Header set: the landed sibling overload 0x00A1B5A0 (same TU, CNavigatorAStar.cpp) define / include block, plus ADD2D, C2DVECTOR_ROTATE
//   and C2DVECTOR_NORMALISE; ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM 0x013D27D0 spelled as that row (anonymous-namespace extern C3DVector).
//   With the old draft's header set and a `const` global the three height fadds took the global first (0x00A1BB07: retail loads ahead.X /
//   ahead.Y first, the global first for Z); this set reproduces retail's operand order, as it does in 0x00A1B5A0 (0x00A1B665 / 0x00A1B9B9).
// Inferred: the `else { }` block round the straight / left / right search is byte-required (scope / frame-slot lifetime; without it
//   DIFFER(642v642) 33 hunks); FableWin's `(x - pos).GetSquaredMagnitude2D()` distance spelling adds the difference temporaries to the
//   frame (DIFFER(640v642)), so the distances are written as the 2D component difference (same values, same calls: none).
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_GFFASTONEOVERSQRT_PORTABLE_SEED_FIELDS_PASS26
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORASTAR_RANDOMPOS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORBASE_LEVEL_PASS27
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#define FABLE_RETAIL_CNAVIGATORBASE_FINDPOSZ_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER_SAMEMAP
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR_ROTATE_ANGLES
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_FLYER_RANDOM_PASS29
#define FABLE_RETAIL_NAV_RANDOM_POS_PASS30
#define FABLE_RETAIL_C3DVECTOR_ADD2D
#define FABLE_RETAIL_C2DVECTOR_ROTATE
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#include "engine/GFFloatRandom.h"
#include "engine/GFRandom.h"
#include "engine/CNavNavigableLeafNode.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CNavigatorAStar.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavigatorExternalInterface.h"

namespace { extern C3DVector ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM; }    // 0x013D27D0 (Ego_d file static in an anonymous namespace)

C3DVector CNavigatorAStar::GetRandomNavigablePos(const C3DVector& pos, float distance, const C2DVector& direction, float spread) const
{
    const CANavQuadTreeNode* node = GetMyNodeAt(pos);
    if (!node)
        return pos;
    if (!node->IsNavigable())
        return GetRandomNavigablePos(pos, distance, true);
    C2DVector dir(direction);
    dir.Normalise();
    C3DVector ahead = pos + dir * distance;
    const CANavQuadTreeNode* ahead_node = NavigationManager.GetNodeAt(C2DVector(ahead), 0);
    if (ahead_node && (ahead_node == node || *ahead_node == *node || ahead_node->IsNeighbourOf(node))) {
        ahead.Z = FindPosZAt(ahead + ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM, true);
        return ahead;
    } else {
        C3DVector straight = GetPosInDirection(pos, dir, distance);
        dir.Rotate(spread * 0.5);
        C3DVector left = GetPosInDirection(pos, dir, distance);
        dir.Rotate(-spread);
        C3DVector right = GetPosInDirection(pos, dir, distance);
        float straight_dist = C2DVector(straight.X - pos.X, straight.Y - pos.Y).GetSquaredMagnitude();
        float left_dist = C2DVector(left.X - pos.X, left.Y - pos.Y).GetSquaredMagnitude();
        float right_dist = C2DVector(right.X - pos.X, right.Y - pos.Y).GetSquaredMagnitude();
        if (straight_dist >= left_dist && straight_dist >= right_dist)
            return straight;
        if (left_dist > straight_dist && left_dist > right_dist)
            return left;
        return right;
    }
}