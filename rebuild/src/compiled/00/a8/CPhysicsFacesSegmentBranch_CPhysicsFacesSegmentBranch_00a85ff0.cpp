// CPhysicsFacesSegmentBranch::~CPhysicsFacesSegmentBranch() -- deletes both child segments through their virtual deleting destructor (slot 3), clears the
//   pointers, then the inline base destructor restores the interface vtable
// Leaf: ??1CPhysicsFacesSegmentBranch@@MAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85FF0, 59 bytes (+5 int3 padding); no caller in the exe (every `delete` goes through the 79-byte
//   `??_G` 0x00A86F60, which expands this body).
// Identity: Ego_r.pdb 0x00C09420 and FableWin.pdb 0x033E3F90 ??1CPhysicsFacesSegmentBranch@@MAE@XZ (protected virtual). Was
//   ??1CPhysicsFacesSegmentBranch@@UAE@XZ on a row-local model.
// TU (Option S unit, pass 34 r01): retail 0x00A85F90..0x00A87140 is one object: the CIPhysicsFacesSegmentBase / CPhysicsFacesSegmentBranch /
//   CPhysicsFacesSegmentLeaf members in one contiguous run, in the order Ego_r.pdb lists them (0x00C093B0..0x00C0A1A0), with only the TU's own
//   pick-any COMDATs between them. This file holds the out-of-line bodies of that unit that have landed rows, in retail address order; the thin rows
//   0x00A85F90 (base `??_G`), 0x00A86B10 (Leaf ctor), 0x00A86B30 (Branch ctor), 0x00A86F60 (Branch `??_G`), 0x00A870F0 (CArray<unsigned short> copy), 0x00A87120 (Leaf `??_G`)
//   and 0x00A87140 (Leaf destructor) include it. The static functions 0x00A86110, 0x00A868C0 and 0x00A86CD0 stand in the row of 0x00A868C0, which has a flag. Measured:
//   with the destructor defined out of line in this TU, VC7.1 expands it into the `??_G` beside the vftable (79 bytes, retail 0x00A86F60); declared
//   only, or as an inline body, the `??_G` is a 30-byte call to `??1` (probes in pending/2026-12-15_advisor_work/r01/README.md).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTBRANCH_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33           // the leaf's destructor 0x00A87140, called by the deleting destructor 0x00A87120
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CPlane.h"
#include "engine/C3DTriangle2.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#include "engine/CPhysicsFacesSegmentBranch.h"

// 0x00A85FF0. The null test belongs to `delete` (the clear lands after the join on both paths); the derived vtable store is scheduled into the first
// test and the base's inline empty destructor stores 0x0129DE70 last.
CPhysicsFacesSegmentBranch::~CPhysicsFacesSegmentBranch()
{
    delete PositiveChild;
    PositiveChild = 0;
    delete NegativeChild;
    NegativeChild = 0;
}

// 0x00A86B30 (thin row): CPhysicsFacesSegmentBranch(const CArray<C3DTriangle2>&, const CArray<C3DVector>&, const CPlane&, const CArray<unsigned short>&,
//   const CArray<unsigned short>&, long), 409 bytes, `ret 18h`, Ego_r 0x00C09D20. Stores the dividing plane through CPlane's member-wise copy, then builds
//   each child: a further branch when Calculate 0x00A868C0 splits the face set again (`depth + 1` written at each use; VC computes it once), else a
//   leaf (the inline CPhysicsFacesSegmentLeaf ctor expands: vftable 0x0129DEA4, then the inline CArray copy calls the vector<unsigned short> copy
//   0x00A87090). The child arrays are cleared between the two children: STLport clear() = erase(begin(), end()), whose POD copy folds to
//   finish = start. No EH frame (the TU has no /EHsc).
CPhysicsFacesSegmentBranch::CPhysicsFacesSegmentBranch(const CArray<C3DTriangle2>& triangles, const CArray<C3DVector>& vertices, const CPlane& plane,
                                                       const CArray<unsigned short>& positive, const CArray<unsigned short>& negative, long depth)
    : ChildDividingPlane(plane)
{
    CArray<unsigned short> childPositive;
    CArray<unsigned short> childNegative;
    CPlane childPlane;
    if (Calculate(triangles, vertices, positive, depth + 1, childPlane, childPositive, childNegative))
        PositiveChild = new CPhysicsFacesSegmentBranch(triangles, vertices, childPlane, childPositive, childNegative, depth + 1);
    else
        PositiveChild = new CPhysicsFacesSegmentLeaf(positive);
    childPositive.clear();
    childNegative.clear();
    if (Calculate(triangles, vertices, negative, depth + 1, childPlane, childPositive, childNegative))
        NegativeChild = new CPhysicsFacesSegmentBranch(triangles, vertices, childPlane, childPositive, childNegative, depth + 1);
    else
        NegativeChild = new CPhysicsFacesSegmentLeaf(negative);
}
