// CTCInventoryBase::UpdateInventoryAnim() -- advances the inventory preview thing's rotation: latches last angles and set, steps each axis angle by its gain over the def's per-axis seconds, rotates the right-handed set and wraps the angles past one turn
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BD699, length 405 bytes. Frame-pointer size TU: optimize("s", on).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Shape: the three per-axis steps read the def through a by-value GetPDef() temporary (inc / dec of the def count around each
// read). The temporary's release must be spelled `~CDefPointer() { if (Object) Object->ReleaseReference(); }` with an inline
// `ReleaseReference() { if (--m_count == 0) Destroy(); }` on the pointee: that keeps the Y step's `dec [ecx+4]` between
// `fmul [ecx+78Ch]` and `fdivr [1.0f]` as retail; the direct `if (--Object->m_count == 0) Object->Destroy();` spelling lets the
// lane hoist the dec above the fmul (405v405, one swap). The X/Z steps (gain numerator read through `this`) order the same way
// under both spellings.
// Layout: CTCInventoryBase retail = PDB minus 0x14 at the tail: RH sets +0xcc/+0xe4, angles +0xfc..+0x110, gains +0x114..+0x11c.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bd699 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UpdateInventoryAnim@CTCInventoryBase@NInventory@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_INVENTORY_ANIM_RHSETS_PASS33
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#include "engine/CRightHandedSet.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CInventoryDef.h"
#include "engine/CMainGameComponent.h"
extern C3DVector g_InventoryAnimXAxis;
extern C3DVector g_InventoryAnimYAxis;
extern C3DVector g_InventoryAnimZAxis;

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::UpdateInventoryAnim()
{
    UpdateInventoryAnimXAxis();
    UpdateInventoryAnimZAxis();
    InventoryAnimLastXRotationAngle = InventoryAnimCurrentXRotationAngle;
    InventoryAnimLastRHSet = InventoryAnimCurrentRHSet;
    InventoryAnimLastYRotationAngle = InventoryAnimCurrentYRotationAngle;
    InventoryAnimLastZRotationAngle = InventoryAnimCurrentZRotationAngle;
    float x = InventoryAnimXRotationAngleGain /
        (CMainGameComponent::GetConstantFPS() * GetPDef()->InventoryAnimImageXRotationTime);
    float y = 1.0f /
        (CMainGameComponent::GetConstantFPS() * GetPDef()->InventoryAnimImageYRotationTime);
    float z = InventoryAnimZRotationAngleGain /
        (CMainGameComponent::GetConstantFPS() * GetPDef()->InventoryAnimImageZRotationTime);
    InventoryAnimCurrentRHSet.Rotate(g_InventoryAnimXAxis, -x);
    InventoryAnimCurrentRHSet.Rotate(g_InventoryAnimYAxis, -y);
    InventoryAnimCurrentRHSet.Rotate(g_InventoryAnimZAxis, -z);
    x += InventoryAnimCurrentXRotationAngle;
    InventoryAnimCurrentXRotationAngle = x;
    y += InventoryAnimCurrentYRotationAngle;
    InventoryAnimCurrentYRotationAngle = y;
    z += InventoryAnimCurrentZRotationAngle;
    InventoryAnimCurrentZRotationAngle = z;
    if (x > 1.0f) InventoryAnimCurrentXRotationAngle = x - 1.0f;
    if (y > 1.0f) InventoryAnimCurrentYRotationAngle = y - 1.0f;
    if (z > 1.0f) InventoryAnimCurrentZRotationAngle = z - 1.0f;
}
