// CEngineInternalPrimitiveGroup::GetBoundingBoxWorldSpace(C3DBoundingBox& bbox) -- the union of the world boxes of all child primitives that have one; true if there was any
// Leaf: ?GetBoundingBoxWorldSpace@CEngineInternalPrimitiveGroup@@UAE_NAAVC3DBoundingBox@@@Z
// Flags: /d2inlT119
// Inline-budget: /d2inlT119 -- C3DBoundingBox::ExpandToUnion, expanded in retail at 0x00BC6035..0x00BC60B1; without the flag VC7.1 calls it (136 bytes for 266).
//   119 is the smallest number that expands it (116, 118 do not; 120 to 400 do). No other function of the object changes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC5FF0, 266 bytes.
// Identity: slot 17 of CEngineInternalPrimitiveGroup's vftable 0x012A66E4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: virtual slot 17 (GetBoundingBoxWorldSpace) of each child. Primitives at +0x50; the end pointer is read again after each child.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEGROUP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX_EXPANDTOUNION
#include "engine/CEngineInternalPrimitiveGroup.h"
#include "engine/C3DBoundingBox.h"
bool CEngineInternalPrimitiveGroup::GetBoundingBoxWorldSpace(C3DBoundingBox& bbox)
{
    bool found = false;
    for (CArray<CEnginePrimitiveHandle>::iterator it = Primitives.begin(); it != Primitives.end(); ++it) {
        C3DBoundingBox child;
        if (!it->IsNull() && static_cast<CEngineInternalPrimitiveBase&>(it->GetData()).GetBoundingBoxWorldSpace(child)) {
            if (found) {
                bbox.ExpandToUnion(child);
            } else {
                bbox = child;
                found = true;
            }
        }
    }
    return found;
}
