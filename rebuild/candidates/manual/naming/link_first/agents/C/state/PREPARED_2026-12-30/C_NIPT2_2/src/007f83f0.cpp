// CTCCreatureItemLevitationNymph::SetTarget(CThing* target, float xyMagnitude, float heightOffset) -- remember the hover target and offsets and point the hover direction from the target towards the nymph (XY plane, normalised)
// Leaf: ?SetTarget@CTCCreatureItemLevitationNymph@@QAEXPAVCThing@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F83F0, length 157 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 (temporary, then PTarget) / GetPItem @ 0x00A01B50 /
// dtor @ 0x00A01C10, CThing::GetPos @ 0x004C73D0 (target, then the parent), C3DVector::AccurateNormalise @ 0x00A14440.
// Shape: `PTarget = target` -- an inline converting ctor (base ctor, vtable store, SetPItem)
// and an inline operator= (`SetPItem(other.GetPItem())`); the direction is a C3DVector(dx, dy, 0) temporary (arguments
// evaluated right to left: the y difference first), normalised (void), then copied into the C2DVector member by the inline
// Initialise(x, y). The parent is read into a local before the two float stores, and the height store is written first (VC7.1
// emits the stores in reverse: +0x24 then +0x20).
// Layout: Ego_r.pdb CTCCreatureItemLevitationNymph (retail 8 bytes lower: the base list is one pointer, PDB 12):
// NymphHoverXYDirectionFromTarget +0x18 (C2DVector), NymphHoverHeightOffset +0x20, NymphHoverXYMagnitude +0x24,
// PTarget +0x28 (CIntelligentPointer<const CThing>, vtable 0x01237F1C). No shared header holds this class; its base is shared.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_INITIALISE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureItemLevitationBase.h"

class CTCCreatureItemLevitationNymph : public CTCCreatureItemLevitationBase {
public:
    void SetTarget(CThing* target, float xyMagnitude, float heightOffset);
private:
    C2DVector NymphHoverXYDirectionFromTarget;      // +0x18
    float NymphHoverHeightOffset;                   // +0x20
    float NymphHoverXYMagnitude;                    // +0x24
    CIntelligentPointer<const CThing> PTarget;      // +0x28
};

void CTCCreatureItemLevitationNymph::SetTarget(CThing* target, float xyMagnitude, float heightOffset)
{
    PTarget = target;
    CThing* parent = ParentThing;
    NymphHoverHeightOffset = heightOffset;
    NymphHoverXYMagnitude = xyMagnitude;
    const C3DVector& targetPosition = target->GetPos();
    const C3DVector& position = parent->GetPos();
    C3DVector direction(position.X - targetPosition.X, position.Y - targetPosition.Y, 0.0f);
    direction.AccurateNormalise();
    NymphHoverXYDirectionFromTarget.Initialise(direction.X, direction.Y);
}
