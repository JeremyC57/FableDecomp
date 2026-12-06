// CThingManager::PreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info) -- prepare every thing on the render list (bullet-time things get a rescaled copy of the info) and drop the ones no longer rendered
// Leaf: ?PreparePrimitivesForEngine@CThingManager@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051EAB0, length 276 bytes (+ int3 padding), `ret 4`.
// Callees: CCamera copy constructor @ 0x0049D380 (out of line), CBulletTimeManager::ConvertInterpolateToBulletTimeInterpolate
// @ 0x004C6010 (landed), CThing::IsRenderedThisFrame @ 0x004C78F0 (landed), CThing::IsAffectedByBulletTime @ 0x004C9920,
// CThing virtual slot 36 (+0x90, PreparePrimitivesForEngine), CThingManager::RemoveFromRenderList @ 0x0051E000 (landed).
// Globals: 0x013B8A14 the primitive force-resend latch (landed name g_LatchForceResendPrimitives, read by
// CTCGraphicAppearance::PrepareForRenderIfNeeded 0x004BE490), set from FirstRenderOfFrame.
// Layout (retail CThingManager, as the landed RemoveFromRenderList / AllocateNewThingUID rows): PWorld +0x24,
// FirstRenderOfFrame +0x56, RenderList head +0x84, UpdateAndRenderAllFlag +0x99; CWorld bullet time +0x68 (active byte
// +0x0c, controller +0x04, the landed IsActive() model); CThing render next +0x80, Dead bit +0x91.0.
// CEnginePrimitivePrepareInfo (Ego_r.pdb, 0x74 bytes = retail): Interpolate (13 dwords, rep movsd), Engine +0x34,
// Edit2DEngine +0x38, Camera +0x3c (CCamera, user copy ctor) -- the implicit copy is the frame block at esp+14h.
// Shape: the bullet-time flag is a named bool in frame byte 3; the Current/Last WFInterpolate of the copy are rescaled.
// The bullet-time object is reached through the inline CWorld::GetBulletTimeManager() each time (a held pointer would load
// the argument first and let VC cross-jump the two virtual calls into one).
// Agent BEH16 port (PRIORITY beh16, R522-7): every row-local model is gone. CThingManager is engine/CThingManager.h
// (World +0x24 = the CWorld& member, FirstRenderOfFrame +0x56, RenderList +0x84 typed ThingLList under _ADDTORENDERLIST,
// UpdateAndRenderAllFlag +0x99; PreparePrimitivesForEngine under FABLE_RETAIL_CTHINGMANAGER), so the callee binds the PDB
// spelling ?RemoveFromRenderList@CThingManager@@QAEXAAVCThing@@@Z (Ego_r 0x00527F20 / FableWin 0x01D40AE0; landed 0x0051E000)
// declared by _ADDDEADLIST, not the row-local `CThing*` second spelling. CThing is engine/CThing.h (RenderListNext +0x80,
// IsDead() on the +0x91 bit 0, the ORIGINAL_VTABLE slot 36 DrawPreparePrimitivesForRendering, IsRenderedThisFrame QBE under
// _MOREACCESS, IsAffectedByBulletTime QBE under _STATEACCESS). CWorld::GetBulletTimeManager (FableWin, inline) and
// CBulletTimeManager::IsBulletTimeActive / ConvertInterpolateToBulletTimeInterpolate are the shared headers' (_INTERPOLATE:
// Override +0x0C then the map's node count +4, as the 0x007EA2F0 precedent). CEnginePrimitivePrepareInfo / CCamera are the
// shared headers' (CCamera copy ctor 0x0049D380 under FABLE_RETAIL_CCAMERA_CTORS); the default CEnginePrimitivePrepareInfo
// keeps Interpolate opaque (+0x00, 0x34 bytes), so the copy's interpolation is viewed as engine/CInterpolationInfo.h's class
// (HEADER_REQUESTS: a typed non-const Interpolate opt-in would remove the cast).
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CCAMERA_CTORS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"
#include "engine/CBulletTimeManager.h"
#include "engine/CInterpolationInfo.h"
#include "engine/CEnginePrimitivePrepareInfo.h"

extern bool g_LatchForceResendPrimitives;                      // 0x013B8A14

void CThingManager::PreparePrimitivesForEngine(const CEnginePrimitivePrepareInfo& info)
{
    g_LatchForceResendPrimitives = FirstRenderOfFrame;
    CEnginePrimitivePrepareInfo bulletTimeInfo = info;
    CInterpolationInfo& bulletTimeInterpolate = *reinterpret_cast<CInterpolationInfo*>(bulletTimeInfo.Interpolate);
    bool bulletTime;
    if (!World.GetBulletTimeManager().IsBulletTimeActive()) {
        bulletTime = false;
    } else {
        bulletTime = true;
        bulletTimeInterpolate.Current.WFInterpolate =
            World.GetBulletTimeManager().ConvertInterpolateToBulletTimeInterpolate(bulletTimeInterpolate.Current.WFInterpolate);
        bulletTimeInterpolate.Last.WFInterpolate =
            World.GetBulletTimeManager().ConvertInterpolateToBulletTimeInterpolate(bulletTimeInterpolate.Last.WFInterpolate);
    }
    CThing* thing = RenderList.Head;
    while (thing) {
        CThing* next = thing->RenderListNext;
        if (!thing->IsDead() && (thing->IsRenderedThisFrame() || UpdateAndRenderAllFlag)) {
            if (bulletTime && thing->IsAffectedByBulletTime())
                thing->DrawPreparePrimitivesForRendering(bulletTimeInfo);
            else
                thing->DrawPreparePrimitivesForRendering(info);
            if (!thing->IsRenderedThisFrame() && !UpdateAndRenderAllFlag)
                RemoveFromRenderList(*thing);
        } else {
            RemoveFromRenderList(*thing);
        }
        thing = next;
    }
    FirstRenderOfFrame = false;
}
