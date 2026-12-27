// NCameraModes::CPCMouseLook::CPCMouseLook(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) -- PC mouse-look camera mode: base mode, empty mouse-input list, current-state recentre timer -1
// Leaf: ??0CPCMouseLook@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail 0x00874E00, 0x49 bytes (+ int3 padding), thiscall `ret 8`. Manifest label "CActionParam_Constructor" is a propagated
// auto label; the only caller is NCameraModes::CPCMouseLook::CPCMouseLookInit::Alloc 0x00874770 (landed: `new(0x10C)` then a
// sibling jmp here) and FableWin.pdb names ??0CPCMouseLook@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z.
// Callees: NCameraModes::CBase::CBase(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) @ 0x0084E420 (also
// labelled "CActionParam_Constructor" by propagation), malloc @ 0x00BFEA0E (STLport list sentinel). Vtable 0x01277784
// (rtti-vtables: NCameraModes::CPCMouseLook).
// Layout (Ego_r CPCMouseLook less the 36 bytes the retail CBase saves -- 0xA4 vs 0xC8 -- with STLport's 4-byte list):
// MouseInputs list<C2DVector> +0xA4 (0x10-byte nodes), AxisX/Y/Z +0xA8/+0xB4/+0xC0, StateCurrent +0xCC (its RecentreTimer
// +0xDC), StateLast +0xEC; sizeof 0x10C (Alloc's new).
// Shape: base constructor, vtable store, the inline STLport list constructor (zero, malloc, self-link via a local), the
// C3DVector and state-packet members have empty inline constructors, then the body's `StateCurrent.RecentreTimer = -1`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#include "engine/NCameraModes_CPCMouseLook.h"

NCameraModes::CPCMouseLook::CPCMouseLook(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def)
    : CBase(cam_man, cam_mode_def)
{
    StateCurrent.RecentreTimer = -1;
}
