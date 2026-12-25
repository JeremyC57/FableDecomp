// NUISystem::CMovie::~CMovie() -- movie component dtor: clear the primitive handle, let the parent viewport drop its handle, and if this is the playing
//   movie stop it, free the movie texture and delete the shared video system; then the member and base destructors.
// Leaf: ??1CMovie@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005483C0, 289 bytes, tail jump to the base destructor.
// Identity: the vtable stores 0x0124881C / 0x012487F4 / 0x012487EC carry RTTI `.?AVCMovie@NUISystem@@`; rtti_bases: CMovie : CChangingStateComponent :
//   CComponent; Ego_r.pdb has `??1CMovie@NUISystem@@UAE@XZ`. The catalog label is right.
// Callees: CVideoSys::Close 0x00A3B380 and ~CVideoSys 0x00A3BC20 (Ego_r.pdb `?Close@CVideoSys@@QAEXXZ` / `??1CVideoSys@@QAE@XZ`, bound so), operator
//   delete 0x00BFE9BC, ~CWideString 0x0099B510 (Movie), ~CBaseClass 0x0099A2E0 (the handle's base),
//   NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0 (tail jump). Virtual calls: the parent viewport's CComponent::ClearHandle
//   (slot 91, +0x16C: the CViewport vtable 0x01249A5C holds the landed ClearHandle body 0x0053FC90 at slot 91, and Ego_r.pdb has
//   `?ClearHandle@CComponent@NUISystem@@UAEXXZ`), CIEngine::FreeTextureFromEngineResourcePools (slot 70, +0x118, inside the inlined protected
//   CMovie::FreeTextures 0x00547B90), the primitive's NotifyReleased (3) and Delete (1).
// Data: the class statics keep their bound spellings (no PDB data symbols): PlayingMovie 0x013B8AB4, PEngine 0x013B8AB8 (as the landed FreeTextures
//   0x00547B90), MovieTexture 0x013B8AC0; the video system pointer g_pVideoSys 0x013B8ABC.
// Layout: Ego_r.pdb CMovie minus 0x30: Playing +0x15C, Handle +0x160, Width +0x168, Height +0x16C, PositionIsCenter +0x170, Movie +0x174, Playback
//   +0x178, Angle +0x190, AttempToPlay +0x194.
// Shape: user body `Handle.Clear(); if (PParentViewport) PParentViewport->ClearHandle(); if (PlayingMovie == this) { if (Playing) g_pVideoSys->Close();
//   PlayingMovie = 0; FreeTextures(); delete g_pVideoSys; g_pVideoSys = 0; }`, then the implicit member dtors in reverse order (CXMVPlaybackInfo has none,
//   ~CWideString, the inline ~CEnginePrimitiveHandle) and the base dtor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CMOVIE
#define FABLE_RETAIL_CMOVIE_MEMBERS
#define FABLE_RETAIL_CMOVIE_FORWARDS
#define FABLE_RETAIL_CMOVIE_OVERRIDES
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CMOVIE_FREETEXTURES
#define FABLE_RETAIL_CVIDEOSYS
#include "engine/CMovie.h"
#include "engine/CVideoSys.h"
extern CVideoSys* g_pVideoSys;                              // 0x013B8ABC
namespace NUISystem {
CMovie::~CMovie()
{
    Handle.Clear();
    if (PParentViewport)
        PParentViewport->ClearHandle();
    if (PlayingMovie == this) {
        if (Playing)
            g_pVideoSys->Close();
        PlayingMovie = 0;
        FreeTextures();
        delete g_pVideoSys;
        g_pVideoSys = 0;
    }
}
}
