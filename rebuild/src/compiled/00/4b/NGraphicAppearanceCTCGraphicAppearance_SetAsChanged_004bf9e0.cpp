// NGraphicAppearance::CTCGraphicAppearance::SetAsChanged(unsigned char reasons) -- re-queue the owner for rendering; a reason-8 change drops the existing primitives once (when none was pending), then the reasons are OR-ed in
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 31 (family c703): ClearAllPrimitives 0x004BF9A0 is protected (?ClearAllPrimitives@CTCGraphicAppearance@NGraphicAppearance@@IAEXXZ,
//   Ego_r.pdb / FableWin.pdb); was bound as the public QAE spelling
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BF9E0, length 55 bytes. Callees: CThing::AddToRenderList @ 0x004C7AC0 on
// ParentThing, CTCGraphicAppearance::ClearAllPrimitives @ 0x004BF9A0 (landed).
// Shape: the reasons byte held in bl; the pending-reasons byte read once before the reason-8 test and re-read after the
// optional ClearAllPrimitives call; the list emptiness test is the STLport `head->next == head` (`cmp [eax],eax`).
// Layout (Ego_r.pdb CTCGraphicAppearance, 116 bytes; retail 0x5c: the two STLport maps 12 bytes, the two STLport lists one
// header-node pointer each): CTCBase +0x00..+0x0b (ParentThing +0x04), MeshEffects +0x0c, TintColours +0x18, PTCAnimation +0x24,
// CachedStaticFocalPosOffset +0x28, Scale +0x34, Primitives +0x38, Components +0x3c, LightingChannel +0x40, MainGraphic +0x44,
// ActivePersistenceFlags +0x52, FrameUpdatedWasRenderedFlag +0x54, UpdatePrimitiveReasons +0x58, the flag bits +0x59
// (SelfIlluminating 0, ForceResendEveryRenderFrame 1, ResendPrimsEveryRenderFrame 2, DisableOcclusionTesting 3, DrawAfterWater 4,
// CachedStaticFocalPos 5, RenderedLastFrame 6, PrimitivesDrawn 7), Alpha +0x5a, ByPassColorFilter +0x5b.
// No engine header exists for CTCGraphicAppearance: local model.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007d3f80/respell/004bf9e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?SetAsChanged@CTCGraphicAppearance@NGraphicAppearance@@QAEXK@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_LIGHTINGCHANNEL
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_GRAPHIC_APPEARANCE_DIRTY_PASS33
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ORIGINAL_CURSOR_HELPERS
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
void NGraphicAppearance::CTCGraphicAppearance::SetAsChanged(unsigned long reasons)
{
    
    GetParentThing().AddToRenderList();
    if ((reasons & 8) && !(UpdatePrimitiveReasons & 8) && !Primitives.empty())
        ClearAllPrimitives();
    UpdatePrimitiveReasons |= reasons;
}
