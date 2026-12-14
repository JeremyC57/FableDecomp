// CTCHeroMorph::OnInitialActivate() -- marks the hero morph changed, builds the custom tattoos and uploads the texture morphs to the engine
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071C790, 39 bytes (+9 int3 padding). CTCHeroMorph vtable 0x01265CF4 slot 6.
// Callees: CTCHeroMorph::InitialiseCustomTattoos() @ 0x0071C360,
//          CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine*, set<long>*, bool, float) @ 0x006CA7F0.
// Globals: the application object @ 0x013B86A0 (+0x28 display, its +0x2C the CIEngine).
//
// Shape: the Changed byte stored before the first call; the engine chain loaded through eax/ecx/edx and pushed
// after the three zero immediates (null set, false, 0.0f -- a float literal 0 is `push 0`).
// Layout: Changed is +0x3D in retail (PDB +0x55): the two particle-emitter lists ahead of it are 4-byte head
// pointers (PDB 12) and the Tattoos vector / CustomToBankIndex map are 4 bytes smaller each; a local model.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF47 (round 7): 0x013B86A0 is ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static, read through the inline
//   CMainGameComponent::Get(), engine/CMainGameComponent.h), its display engine (PDisplayEngine +0x28, FableWin.pdb ?GetDisplayEngine@CMainGameComponent@@QAEAAVCDisplayEngine@@XZ) and that engine's Engine3D +0x2C (FableWin.pdb ?Get3DEngine@CDisplayEngine@@QAEAAVCIEngine@@XZ); was the stand-in CApplication_Retail* g_pApplication with its CDisplay_Retail stand-in.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0071c790 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnInitialActivate@CTCHeroMorph@@UAEXXZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_HERO_ACTIVATE_PASS33
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"

void CTCHeroMorph::OnInitialActivate()
{
    Changed = true;
    InitialiseCustomTattoos();
    UploadTextureMorphsToEngine(CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine(), 0, false, 0.0f);
}
