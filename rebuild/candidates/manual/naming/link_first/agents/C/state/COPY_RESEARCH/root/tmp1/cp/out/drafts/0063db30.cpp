// CWorldMap::FindLastUnblockedThemePositionAndReportCollision(const C3DVector& from, const C3DVector& to, C3DVector& result) -- steps along the ground from `from` towards `to` one map cell at a time; where the ground rises above the segment's lower end it looks for a collision point inside the cell and, if found, reports it in `result`; succeeds only when the result lies inside the world area on a map
// Leaf: ?FindLastUnblockedThemePositionAndReportCollision@CWorldMap@@QBE_NABVC3DVector@@0AAV2@@Z
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0063DB30, 461 bytes (+ int3 padding), `ret 0Ch`.
// Callees: CWorldMap::CreateLineSegment 0x0063B3F0 (bool; start, end, next cell point, cell exit), CWorldMap::
//   FindMaxThemeZInCell 0x0063B7F0 (float), CWorldMap::FindThemeCollisionPointWithinCell 0x0063D4A0 (bool), __ftol2
//   0x00BFEA70 (x2), virtual slot 17 GetMapNumberAt(const C2DCoordI&) (+0x44); 1e-4f @ 0x0129BA3C.
// Layout: the shared engine/CWorldMap.h (retail branch), engine/C3DVector.h.
// Shape: `found` lives in the dead `from` argument slot, the lower Z in the dead `to` slot.
// Names (rename1): the cell-height callee is Ego_r.pdb ?FindMaxThemeZInCell@CWorldMap@@IBEMPBVC3DVector@@@Z (landed 0x0063B7F0
//   under that name); the PDB has no FindMaxThemeMinCameraZInCell. The three helpers are protected members (IBE) and this
//   function is the public const ?FindLastUnblockedThemePositionAndReportCollision@CWorldMap@@QBE_NABVC3DVector@@0AAV2@@Z
//   (its virtual Draw* wrapper 0x004FB2A0 jumps here; the ground twin is 0x0063D960).
#define FABLE_RETAIL_CWORLDMAP_COLLISION_CORNERS_PASS23
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LINESEGMENT
#define FABLE_RETAIL_CWORLDMAP_FINDMAXZINCELL
#define FABLE_RETAIL_CWORLDMAP_FINDLASTUNBLOCKEDTHEME
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DCoordI.h"
#include "engine/CPlane.h"
#include "engine/CWorldMap.h"


// Original FableWin01d9e1b0; donor024a8b8c calls its fastcall thunk.
inline float FABLE_FASTCALL GFDotProduct(const C3DVector& a,const C3DVector& b)
{
    float result=a.X*b.X+a.Y*b.Y+a.Z*b.Z;
    return result;
}

// The body of the landed row 0x0063D4A0, called here: VC7.1 sees that it keeps none of its arguments.
inline bool CWorldMap::FindThemeCollisionPointWithinCell(const C3DVector* start_pos, const C3DVector* end_pos, const C3DVector* cell_pos, C3DVector* total_vector, C3DVector* collision_pos) const
{
    C3DVector corner_pos[4];
    CPlane plane;
    C3DVector vector_normal;
    C3DVector plane_normal;
    C3DVector int_cell_pos;
    vector_normal = *total_vector;
    vector_normal.Normalise();
    int_cell_pos.X = (float)(long)cell_pos->X;
    int_cell_pos.Y = (float)(long)cell_pos->Y;
    for (long c1 = 0; c1 < 4; ++c1) {
        corner_pos[c1].X = (float)LineCollisionAround4Square[c1].X + int_cell_pos.X;
        corner_pos[c1].Y = (float)LineCollisionAround4Square[c1].Y + int_cell_pos.Y;
        if (IsPosInMap(corner_pos[c1]))
            corner_pos[c1].Z = GetThemeSizeZAt(corner_pos[c1]);
        else
            corner_pos[c1].Z = 0.0f;
    }
    long base_x = (long)int_cell_pos.X;
    long base_y = (long)int_cell_pos.Y;
    if ((base_x + base_y) % 2 == 1) {
        plane.Initialise(corner_pos[0], corner_pos[1], corner_pos[2]);
        plane_normal = plane.GetNormal();
        bool facing = GFDotProduct(plane_normal,vector_normal) > 0.0f;
        if (facing
            && plane.GetIntersectionWithLine(*start_pos, vector_normal, collision_pos) == true
            && PointIsWithinLineSegment(collision_pos, start_pos, end_pos) == true
            && PointIsWithinCellTR(collision_pos, &int_cell_pos) == true)
            return true;
        plane.Initialise(corner_pos[0], corner_pos[2], corner_pos[3]);
        plane_normal = plane.GetNormal();
        facing = GFDotProduct(plane_normal,vector_normal) > 0.0f;
        if (facing
            && plane.GetIntersectionWithLine(*start_pos, vector_normal, collision_pos) == true
            && PointIsWithinLineSegment(collision_pos, start_pos, end_pos) == true
            && PointIsWithinCellBL(collision_pos, &int_cell_pos) == true)
            return true;
    } else {
        plane.Initialise(corner_pos[0], corner_pos[1], corner_pos[3]);
        plane_normal = plane.GetNormal();
        bool facing = GFDotProduct(plane_normal,vector_normal) > 0.0f;
        if (facing
            && plane.GetIntersectionWithLine(*start_pos, vector_normal, collision_pos) == true
            && PointIsWithinLineSegment(collision_pos, start_pos, end_pos) == true
            && PointIsWithinCellTL(collision_pos, &int_cell_pos) == true)
            return true;
        plane.Initialise(corner_pos[1], corner_pos[2], corner_pos[3]);
        plane_normal = plane.GetNormal();
        facing = GFDotProduct(plane_normal,vector_normal) > 0.0f;
        if (facing
            && plane.GetIntersectionWithLine(*start_pos, vector_normal, collision_pos) == true
            && PointIsWithinLineSegment(collision_pos, start_pos, end_pos) == true
            && PointIsWithinCellBR(collision_pos, &int_cell_pos) == true)
            return true;
    }
    return false;
}

bool CWorldMap::FindLastUnblockedThemePositionAndReportCollision(const C3DVector& from, const C3DVector& to, C3DVector& result) const
{
    C3DVector pos = from;
    result = to;
    bool found = false;
    C3DVector direction;
    direction = to - from;
    if (direction.GetMagnitude() > DELTA_NOTIONAL_ZERO) {
        bool more;
        do {
            C3DVector next;
            C3DVector cell;
            more = CreateLineSegment(&pos, &to, &next, &cell);
            float lowZ = pos.Z < next.Z ? pos.Z : next.Z;
            if (FindMaxThemeZInCell(&cell) > lowZ) {
                C3DVector collision;
                if (FindThemeCollisionPointWithinCell(&pos, &next, &cell, &direction, &collision) == true) {
                    result = collision;
                    found = true;
                    break;
                }
            }
            pos = next;
        } while (more);
    }
    if (Area.TLX <= result.X && Area.BRX > result.X && Area.TLY <= result.Y && Area.BRY > result.Y
        && GetMapNumberAt(C2DCoordI((long)result.X, (long)result.Y)) != 0)
        return found;
    return false;
}