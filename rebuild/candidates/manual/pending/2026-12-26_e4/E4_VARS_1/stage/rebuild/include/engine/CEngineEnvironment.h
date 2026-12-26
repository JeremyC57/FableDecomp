#ifndef FABLE_ENGINE_CENGINEENVIRONMENT_H
#define FABLE_ENGINE_CENGINEENVIRONMENT_H
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT
// Retail branch (chunk 731, 2026-11-03): RTTI .?AVCEngineEnvironment@@ (vtable 0x012A3C68) : CEngineComponent (+0x0); sizeof 0x654 from
// CEngine::Initialise 0x00B26360 (`new` of 0x654 bytes before the constructor call). Constructor ??0CEngineEnvironment@@QAE@XZ 0x00B8CEE0 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEngineEnvironment@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CEngineComponent.h"
class CEngineInit;
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_WIND
// Retail opt-in (chunk 2031, row 0x00B54E30 CEngineWeatherRenderer::RenderSnow): the Ego_r.pdb members (no containers, so the Ego_r
// offsets are retail's: RenderSnow reads CurrentWindVector +0x61C..+0x624 and CurrentWindSpeed +0x640; the landed WorldFrameUpdate
// 0x00B52B30 reads NextWindVector +0x628 / NextWindSpeed +0x644) and FableWin.pdb
// ?GetClampedScaledCurrentWindVector@CEngineEnvironment@@QBE?AVC3DVector@@MMM@Z, inline in retail (no Ego_r.pdb copy; expanded at
// 0x00B55130..0x00B5518C: the speed scaled, clamped below by the minimum and above by the maximum, times the current wind vector).
// FABLE_FORCEINLINE (owner 2026-11-01 rule for Lionhead header helpers): no out-of-line copy; plain `inline` leaves it called (c2 inline
// trace: c1 73, score 83 at f 0.5 in RenderSnow; the Next twin in WorldFrameUpdate 0x00B52B30 sits at f 0.75, score 76.5; threshold 74).
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#endif
class CEngineEnvironment : public CEngineComponent {
public:
#ifdef FABLE_RETAIL_ENVIRONMENT_FRAMESTART_PASS30
    // Ego_r and FableWin name the public virtual. Dispatch is slot 1 in the retail environment table.
    virtual void FrameStart(const CEngineComponentParams& params);
#endif
    CEngineEnvironment();                      // 0x00B8CEE0 ??0CEngineEnvironment@@QAE@XZ
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_WORLDFRAMEUPDATE_PASS26
    // Pass26 00b8ccf0; Ego_r/FableWin virtual WorldFrameUpdate(bool) override.
    virtual void WorldFrameUpdate(bool time_for_full_update);
#endif
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_WIND
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_ALWAYSUPDATE_SET
    // Retail opt-in (row 0x00B23B90 CEngine::SetEnvironmentalEffectsAlwaysUpdate): FableWin.pdb
    // ?SetEnvironmentalEffectsAlwaysUpdate@CEngineEnvironment@@QAEX_N@Z, inline in retail (the byte store at +0x650).
    void SetEnvironmentalEffectsAlwaysUpdate(bool on) { EnvironmentalEffectsAlwaysUpdate = on; }
#endif
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_INTERPOLATEDWINDSKEW
    // Retail opt-in (row 0x00B990B0 UpdateBoneMatrixForWindSheer): FableWin.pdb
    // ?PeekInterpolatedWindSkewHistory@CEngineEnvironment@@QBEPBVC3DVector@@XZ, inline in retail (the address +0x31c).
    const C3DVector* PeekInterpolatedWindSkewHistory() const { return InterpolatedWindSkewHistory; }
#endif
    // The clamp is spelled as WorldFrameUpdate 0x00B52B30 spells its own (below the minimum: the minimum; above the maximum: the maximum).
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_NEXT_WIND_PASS26
    // FableWin 02D3A480 reads +650, and 02D3A4A0 clamps the scaled +644 wind speed.
    const bool PeekEnvironmentalEffectsAlwaysUpdate() { return EnvironmentalEffectsAlwaysUpdate; }
#ifdef FABLE_RETAIL_CENGINEENVIRONMENT_NEXT_WIND_FORCEINLINE
    // Retail opt-in (row 0x00B52B30): the same body, expanded there in retail (0x00B52D39..0x00B52DC1); plain `inline` leaves the call.
    FABLE_FORCEINLINE
#endif
    C3DVector GetClampedScaledNextWindVector(float scale, float min_speed, float max_speed) const {
        float speed=NextWindSpeed*scale;
        return NextWindVector*(speed < min_speed ? min_speed : (speed > max_speed ? max_speed : speed));
    }
#endif
#ifdef FABLE_RETAIL_SKY_WORLDFRAME_PASS29
    // FableWin constructs the return value by copying the scaled vector.
    // Inline-budget: retail expands both calls in WorldFrameUpdate; ordinary inline leaves both calls.
    FABLE_FORCEINLINE C3DVector GetClampedScaledCurrentWindVector(float scale, float min, float max) const
    {
        float speed = CurrentWindSpeed * scale;
        return C3DVector(CurrentWindVector * (speed < min ? min : (speed > max ? max : speed)));
    }
#else
    FABLE_FORCEINLINE C3DVector GetClampedScaledCurrentWindVector(float scale, float min_speed, float max_speed) const
    {
        float speed = CurrentWindSpeed * scale;
        return CurrentWindVector * (speed < min_speed ? min_speed : (speed > max_speed ? max_speed : speed));
    }
#endif
private:
    float         CurrentInterpolation;                      // +0x0c
    float         BulletTimeInterpolation;                   // +0x10
    float         PausedInterpolation;                       // +0x14
    float         NonPausedInterpolation;                    // +0x18
    C3DVector     WindSkewHistory[64];                       // +0x1c
    C3DVector     InterpolatedWindSkewHistory[64];           // +0x31c
    C3DVector     CurrentWindVector;                         // +0x61c
    C3DVector     NextWindVector;                            // +0x628
    C3DVector     PreviousWindVector;                        // +0x634
    float         CurrentWindSpeed;                          // +0x640
    float         NextWindSpeed;                             // +0x644
    float         PreviousWindSpeed;                         // +0x648
    long          CurrentRenderFrame;                        // +0x64c
    bool          EnvironmentalEffectsAlwaysUpdate;          // +0x650
    bool          ShowWindVector;                            // +0x651
#else
private:
    unsigned char _pad_0xc[0x648];              // +0xc members not modelled yet (Ego_r.pdb names; retail STLport sizes)
#endif
};
FABLE_STATIC_ASSERT_AT(57, sizeof(CEngineEnvironment) == 0x654);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEngineEnvironment = 0x654.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CEngineEnvironment {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    float         CurrentInterpolation;                      // +0x0c
    float         BulletTimeInterpolation;                   // +0x10
    float         PausedInterpolation;                       // +0x14
    float         NonPausedInterpolation;                    // +0x18
    unsigned char WindSkewHistory[0x300];                    // +0x1c C3DVector[64]
    unsigned char InterpolatedWindSkewHistory[0x300];        // +0x31c C3DVector[64]
    float         CurrentWindVector_X;                       // +0x61c C3DVector::X
    float         CurrentWindVector_Y;                       // +0x620 C3DVector::Y
    float         CurrentWindVector_Z;                       // +0x624 C3DVector::Z
    float         NextWindVector_X;                          // +0x628 C3DVector::X
    float         NextWindVector_Y;                          // +0x62c C3DVector::Y
    float         NextWindVector_Z;                          // +0x630 C3DVector::Z
    float         PreviousWindVector_X;                      // +0x634 C3DVector::X
    float         PreviousWindVector_Y;                      // +0x638 C3DVector::Y
    float         PreviousWindVector_Z;                      // +0x63c C3DVector::Z
    float         CurrentWindSpeed;                          // +0x640
    float         NextWindSpeed;                             // +0x644
    float         PreviousWindSpeed;                         // +0x648
    long          CurrentRenderFrame;                        // +0x64c
    bool          EnvironmentalEffectsAlwaysUpdate;          // +0x650
    bool          ShowWindVector;                            // +0x651
    unsigned char _pad_0x652[0x2];                           // +0x652
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(98, sizeof(CEngineEnvironment) == 0x654);
FABLE_STATIC_ASSERT_AT(99, offsetof(CEngineEnvironment, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(100, offsetof(CEngineEnvironment, CurrentInterpolation) == 0xc);
FABLE_STATIC_ASSERT_AT(101, offsetof(CEngineEnvironment, BulletTimeInterpolation) == 0x10);
FABLE_STATIC_ASSERT_AT(102, offsetof(CEngineEnvironment, PausedInterpolation) == 0x14);
FABLE_STATIC_ASSERT_AT(103, offsetof(CEngineEnvironment, NonPausedInterpolation) == 0x18);
FABLE_STATIC_ASSERT_AT(104, offsetof(CEngineEnvironment, WindSkewHistory) == 0x1c);
FABLE_STATIC_ASSERT_AT(105, offsetof(CEngineEnvironment, InterpolatedWindSkewHistory) == 0x31c);
FABLE_STATIC_ASSERT_AT(106, offsetof(CEngineEnvironment, CurrentWindVector_X) == 0x61c);
FABLE_STATIC_ASSERT_AT(107, offsetof(CEngineEnvironment, CurrentWindVector_Y) == 0x620);
FABLE_STATIC_ASSERT_AT(108, offsetof(CEngineEnvironment, CurrentWindVector_Z) == 0x624);
FABLE_STATIC_ASSERT_AT(109, offsetof(CEngineEnvironment, NextWindVector_X) == 0x628);
FABLE_STATIC_ASSERT_AT(110, offsetof(CEngineEnvironment, NextWindVector_Y) == 0x62c);
FABLE_STATIC_ASSERT_AT(111, offsetof(CEngineEnvironment, NextWindVector_Z) == 0x630);
FABLE_STATIC_ASSERT_AT(112, offsetof(CEngineEnvironment, PreviousWindVector_X) == 0x634);
FABLE_STATIC_ASSERT_AT(113, offsetof(CEngineEnvironment, PreviousWindVector_Y) == 0x638);
FABLE_STATIC_ASSERT_AT(114, offsetof(CEngineEnvironment, PreviousWindVector_Z) == 0x63c);
FABLE_STATIC_ASSERT_AT(115, offsetof(CEngineEnvironment, CurrentWindSpeed) == 0x640);
FABLE_STATIC_ASSERT_AT(116, offsetof(CEngineEnvironment, NextWindSpeed) == 0x644);
FABLE_STATIC_ASSERT_AT(117, offsetof(CEngineEnvironment, PreviousWindSpeed) == 0x648);
FABLE_STATIC_ASSERT_AT(118, offsetof(CEngineEnvironment, CurrentRenderFrame) == 0x64c);
FABLE_STATIC_ASSERT_AT(119, offsetof(CEngineEnvironment, EnvironmentalEffectsAlwaysUpdate) == 0x650);
FABLE_STATIC_ASSERT_AT(120, offsetof(CEngineEnvironment, ShowWindVector) == 0x651);

#endif // FABLE_RETAIL_CENGINEENVIRONMENT
#endif // FABLE_ENGINE_CENGINEENVIRONMENT_H
