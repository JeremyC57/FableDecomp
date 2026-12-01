// CTCCarryable::GetInterpolatedPickupOffsetAndOrientationAt(const C3DVector&, const CRightHandedSet&, C3DVector*, CRightHandedSet*, bool) -- where the carrier's hand dummy (right hand, else left hand) would be for the given placement; the offset from that placement is written out when either dummy exists
// Leaf: ?GetInterpolatedPickupOffsetAndOrientationAt@CTCCarryable@@ABEXABVC3DVector@@ABVCRightHandedSet@@AAV2@AAV3@_N@Z
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?GetInterpolatedPickupOffsetAndOrientationAt@CTCCarryable@@QAEXABVC3DVector@@ABVCRightHandedSet@@PAV2@PAV3@_N@Z respelled to the
//   Ego_r.pdb / FableWin.pdb spelling ?GetInterpolatedPickupOffsetAndOrientationAt@CTCCarryable@@ABEXABVC3DVector@@ABVCRightHandedSet@@AAV2@AAV3@_N@Z (private const; both out pointers -> references;
//   R489-3: never null-tested, reassigned or indexed); engine/CTCCarryable.h declares it so. Old spelling bound by this row only (tracker rec).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00705190, 168 bytes (`ret 14h`, 0x18-byte frame: the dummy position and the difference temporary).
// Callees: CTCGraphicAppearance::GetDummyObjectAssumingObjectAt(const CCharString&, const C3DVector&, const CRightHandedSet&,
// long, unsigned long, C3DVector*, CRightHandedSet*) @ 0x004C0C80 (twice); the hand names are the global CCharString objects
// PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME @ 0x013BAC30 and SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME @ 0x013BAC34 (names as the landed CTCFireballSpell
// SetWeaponState 0x007C8660).
// Layout: CTCBase ParentThing +0x04; CThing PTCGraphicAppearance +0x64 (retail; PDB +0x74).
// Shape: the dummy flags (0 when the bool is set, else 0x21) are chosen into edi before the first lookup; `||` of the two
// lookups shares the success block -- written as two sequential tests each with its own copy-out (the first returning),
// which VC cross-jumps into one block; the `||` form recolours flags/position (esi/edi) and frames the dummy above the temporary; the difference is a C3DVector temporary built field by field (x first) by an inline
// operator- and copied out through integer registers (no user copy ctor).
// Name fix (agentNF6 2026-11-10): 0x013BAC30 is ?PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME@@3VCCharString@@B (const CCharString "WEAPON_FOCUS_01"; Ego_r.pdb / FableWin.pdb public records and their dynamic initializer names).
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAC34 SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME (global, const; initializer 0x0121E620), was g_LeftHandAttachmentName.
// wfn2 WN2A (2026-12-01): the callee GetDummyObjectAssumingObjectAt 0x004C0C80 moved off the row-local non-const pointer-output
//   NGraphicAppearance::CTCGraphicAppearance model onto the shared engine/NGraphicAppearance_CTCGraphicAppearance.h (FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPER_BODY
//   + FABLE_RETAIL_GRAPHIC_DUMMY_PASS29, the opt-ins of its landed self row, with FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT + STATIC_FOCAL (engine/CEngineGraphic.h branch, not the quarantine header) for the full
//   retail layout, sizeof 0x5C asserted; the accessor names the class NGraphicAppearance-qualified): ?GetDummyObjectAssumingObjectAt@CTCGraphicAppearance@NGraphicAppearance@@QAE_N..PAV4@PAV5@@Z
//   -> the Ego_r.pdb / FableWin.pdb ?GetDummyObjectAssumingObjectAt@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@ABVC3DVector@@ABVCRightHandedSet@@JKAAV4@AAV5@@Z
//   (const; both outputs by reference -- R489-3: the callee writes them, the row passes its own local and its own reference).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
extern const CCharString PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;           // 0x013BAC30
extern const CCharString SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME;            // 0x013BAC34
#include "engine/C3DVector.h"
class CRightHandedSet;
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPER_BODY
#define FABLE_RETAIL_GRAPHIC_DUMMY_PASS29
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

class CTCCarryable { public:
    virtual void v00();
    CThing* ParentThing;                                // +0x04 (CTCBase)
    NGraphicAppearance::CTCGraphicAppearance* GetGraphicAppearance() const { return ParentThing->GetTCGraphicAppearance(); }
private:
    void GetInterpolatedPickupOffsetAndOrientationAt(const C3DVector& position, const CRightHandedSet& orientation,
                                                     C3DVector& outOffset, CRightHandedSet& outOrientation, bool exact) const;
};

void CTCCarryable::GetInterpolatedPickupOffsetAndOrientationAt(const C3DVector& position, const CRightHandedSet& orientation,
                                                               C3DVector& outOffset, CRightHandedSet& outOrientation, bool exact) const
{
    C3DVector dummy;
    unsigned long flags = 0;
    if (!exact)
        flags = 0x21;
    if (GetGraphicAppearance()->GetDummyObjectAssumingObjectAt(PRIMARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME, position, orientation, 0, flags, dummy, outOrientation)) {
        outOffset = dummy - position;
        return;
    }
    if (GetGraphicAppearance()->GetDummyObjectAssumingObjectAt(SECONDARY_HOLDABLE_WEAPON_DUMMY_OBJECT_NAME, position, orientation, 0, flags, dummy, outOrientation))
        outOffset = dummy - position;
}