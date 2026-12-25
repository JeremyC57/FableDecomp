// NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const CThing& look_at_thing, const C3DVector& start_pos, const C3DVector& end_pos, long world_frames, float fov) -- constructor: track the thing and set up a transition that looks at the thing's camera focal point
// Leaf: ??0CScriptModuleTransitionBetweenPoints@NCameraModes@@QAE@ABVCThing@@ABVC3DVector@@1JM@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00852D90, length 128 bytes (116 + int3 padding).
// Callees: NCameraModes::CScriptModuleBase::CScriptModuleBase() @ 0x005ED070,
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, ::SetPItem @ 0x00A01B90, ::GetPItem @ 0x00A01B50,
// CTCGraphicAppearance::GetCameraFocalPos(float) @ 0x004C12D0, CScriptModuleTransitionBetweenPoints::
// SetUpTransitionCamera @ 0x00851ED0 (six arguments).
// Vtables: 0x012759F4 (NCameraModes::CScriptModuleTransitionBetweenPoints), 0x01237F1C (CIntelligentPointer<const CThing>).
// Shape: PThing(&look_at_thing) in the initialiser list; the body is the GoToLookAt ctor (0x00852D10) idiom -- the
// thing in a named local (GetPItem before the focal-point pushes), the focal point in a named frame local
// -- then SetUpTransitionCamera(look_at, look_at, start_pos, end_pos, world_frames, fov). `ret 14h`.
// Layout: PDB (0x90 bytes, see the landed overloads 0x008524C0 / 0x00852510). Parameter names: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h"

NCameraModes::CScriptModuleTransitionBetweenPoints::CScriptModuleTransitionBetweenPoints(const CThing& look_at_thing, const C3DVector& start_pos,
                                                                                         const C3DVector& end_pos, long world_frames, float fov)
    : PThing(&look_at_thing)
{
    const CThing* target = PThing.Get();
    C3DVector look_at = target->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
    SetUpTransitionCamera(look_at, look_at, start_pos, end_pos, world_frames, fov);
}
