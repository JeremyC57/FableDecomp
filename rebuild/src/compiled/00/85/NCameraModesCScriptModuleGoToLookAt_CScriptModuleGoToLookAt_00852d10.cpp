// NCameraModes::CScriptModuleGoToLookAt::CScriptModuleGoToLookAt(const C3DVector& goTo, const CThing& thing) -- constructor: track the thing, go to goTo and look at the thing's camera focal point
// Leaf: ??0CScriptModuleGoToLookAt@NCameraModes@@QAE@ABVC3DVector@@ABVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00852D10, length 128 bytes (125 + int3 padding).
// Callees: NCameraModes::CScriptModuleBase::CScriptModuleBase() @ 0x005ED070,
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, ::SetPItem @ 0x00A01B90, ::GetPItem @ 0x00A01B50,
// CTCGraphicAppearance::GetCameraFocalPos(float) @ 0x004C12D0 (C3DVector by hidden pointer).
// Vtables: 0x012657D8 (NCameraModes::CScriptModuleGoToLookAt), 0x01237F1C (CIntelligentPointer<const CThing>).
// Shape: initialiser list PThing(thing) (base ctor, vtable, SetPItem) and GoTo(goTo) through the
// memberwise user copy ctor (direct stores to +0x54..); the body takes the thing into a named local
// (retail calls GetPItem BEFORE pushing the focal-point arguments) and the by-value focal point into a
// named local (re-read from the frame, not from eax), then assigns LookAt with the implicit copy through
// `lea edx,[esi+60h]`. The thing's graphic-appearance component is cached at +0x64.
// Layout: PDB NCameraModes::CScriptModuleGoToLookAt (0x6c bytes): PThing +0x4c, GoTo +0x54, LookAt +0x60;
// the landed two-vector overload 0x007187C0 uses the same model.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CScriptModuleGoToLookAt.h"

NCameraModes::CScriptModuleGoToLookAt::CScriptModuleGoToLookAt(const C3DVector& go_to, const CThing& thing)
    : PThing(&thing), GoTo(go_to)
{
    const CThing* target = PThing.Get();
    C3DVector focal = target->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
    LookAt = focal;
}
