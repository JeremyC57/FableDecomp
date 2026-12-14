// CEnginePrimitiveOcclusionManager::Set(const SOcclusionSetup* setup, const SOcclusionFade* fade) -- copy a setup record: the mode word always, the head record and both ranges when the mode is non-zero (else only the fallback value), then the fade record
// Vendor naming wave V1 (one address, one name): 0x00C1BD60 ?SetX@CFloatPair@@QAEXM@Z (was ?SetFirst@SRange@@QAEXM@Z); 0x00C1BD70 ?SetY@CFloatPair@@QAEXM@Z (was ?SetSecond@SRange@@QAEXM@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C34370, length 160 bytes (146 + int3 padding).
// Callees: the 8-byte range's SetFirst @ 0x00C1BD60 (`[ecx] = arg`) and SetSecond @ 0x00C1BD70
// (`[ecx+4] = arg`), each called twice, out of line.
// Identity: the manifest label "CScriptModuleBase::SetCoordAxis" is propagated and wrong -- the only
// caller is the 0x00C21BA0 CScriptModuleBase constructor's sibling initialiser at 0x00C21CBC, which calls it
// on the 0x40-byte member at +0x38 whose constructor is 0x00C34320 (manifest
// "CEnginePrimitiveOcclusionManager", kept here as the class name; the layout below follows that ctor:
// head record +0 built by 0x00C20390, mode +0x10, range (1.0, 10.0) +0x14, range (0, 0) +0x1c, +0x24, +0x28,
// four 1.0f floats +0x2c..+0x38, two shorts +0x3c/+0x3e). Member names are descriptive.
// Shape: plain record assignments (implicit operator=); `if ((m_mode = setup->mode) != 0)` tests the loaded
// register (`test eax,eax`) -- a separate `if (setup->mode)` re-reads memory with `cmp [esi],0`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c34370 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Set@CQuadHolder@@QAEXPBUSPKPlaybackRequest@@PBUSVoiceLevels@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: copy the playback request and voice levels at event +0x38.
#define FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"

void CQuadHolder::Set(const SPKPlaybackRequest* request, const SVoiceLevels* levels)
{
    if ((m_mode = request->Is3D) != 0) {
        Value = request->Position;
        Distance.SetX(request->MinDistance);
        Distance.SetY(request->MaxDistance);
        Fade.SetX(0.0f);
        Fade.SetY(request->FadeEnd);
        Reserved24 = request->m_callback;
    } else {
        m_pan = request->Pan;
    }
    Levels = *levels;
}
