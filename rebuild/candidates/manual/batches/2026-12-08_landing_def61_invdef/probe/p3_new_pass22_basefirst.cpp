// CTCInventory::GlobalUpdate(bool) -- base update, then spins the inventory's 3D item one rotation step and blinks the quick-access highlight
// Leaf: ?GlobalUpdate@CTCInventory@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00591E8C, 214 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`), `ret 4`.
// Name (DEF60 2026-12-08, run inv; was ?GlobalUpdate@CTCInventory@@QAEX_N@Z on a local CTCInventory / CTCInventoryBase / CInventoryDef model):
//   Ego_r.pdb and FableWin.pdb ?GlobalUpdate@CTCInventory@@UAEX_N@Z (public virtual, the CTCBase slot-26 override); engine/CTCInventory.h
//   declares it virtual. The landed constructor 0x00590D32 emits it in vftable slot 26.
// Callees: NInventory::CTCInventoryBase::GlobalUpdate(bool) @ 0x005BDD39 (qualified), CRightHandedSet::Rotate(const C3DVector&, float)
//          @ 0x00A22F80, _ftol2 @ 0x00BFEA70, CTCInventory::UpdateContextSensitiveItems() @ 0x00591B7F; globals
//          CMainGameComponent::ConstantFPS @ 0x01375550 (inline GetConstantFPS) and the (0, -1, 0) rotation axis @ 0x0137CC74.
// Shape: FableWin's twin (0x02121878) reads both def values through the inline GetPDef() temporary (GetPDef, operator->, ~CDefPointer)
//   and GetConstantFPS. The temporaries' release is the CIVCountedPointeeBase::Release form (FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE,
//   the inventory screens' opt-in): it keeps retail's `dec [ecx+4] ; jne` after the fmul; the in-place form schedules it before.
// Layout: the shared header's complete class (FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22): OldObjectRHSet +0x190,
//   CurrentObjectRHSet +0x1AC, QuickAccessFlashState +0x1CE, QuickAccessFlashTimer +0x1D0; CTCInventoryBase PDef +0x68; the full
//   engine/CInventoryDef.h (NumberOfSecondsForObjectRotation +0x1DC, MainQuickAccessItemFlashTime +0xA30). The base takes the GlobalUpdate
//   opt-in (FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE), not ORIGINAL_COMPLETE_METHODS_PASS22, whose NInventory enums collide with the full
//   CInventoryDef's EInventoryIdentifier stub.
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_IMPLICIT_GENERATED_SPECIALS_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22   // probe
#define FABLE_RETAIL_CINVENTORYDEF_BASE_ENUMS   // probe
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventory.h"
#include "engine/CInventoryDef.h"
extern C3DVector g_inventoryItemRotationAxis;        // 0x0137CC74 (0, -1, 0); descriptive (rebuild/oracles/descriptive_names.tsv)

void CTCInventory::GlobalUpdate(bool paused)
{
    NInventory::CTCInventoryBase::GlobalUpdate(paused);
    OldObjectRHSet = CurrentObjectRHSet;
    OldRotationAngle = CurrentRotationAngle;
    float step = 1.0f / (GetPDef()->NumberOfSecondsForObjectRotation * CMainGameComponent::GetConstantFPS());
    CurrentObjectRHSet.Rotate(g_inventoryItemRotationAxis, -step);
    CurrentRotationAngle += step;
    if (--QuickAccessFlashTimer <= 0) {
        QuickAccessFlashTimer = (long)(GetPDef()->MainQuickAccessItemFlashTime * CMainGameComponent::GetConstantFPS());
        QuickAccessFlashState = !QuickAccessFlashState;
    }
    UpdateContextSensitiveItems();
}
