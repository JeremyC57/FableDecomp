// CEngineEnvironment::CEngineEnvironment() -- engine environment (wind) state: base ctor, own vtable, the three wind vectors (1,0,0), zero speeds/frame/flags, then both 64-entry wind-skew histories cleared
// Leaf: ??0CEngineEnvironment@@QAE@XZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8CEE0, 224 bytes incl. padding (plain `ret`). The manifest label
//          "CBlendedEnvironmentTheme::CBlendedEnvironmentTheme" is propagated and wrong: vtable 0x012A3C68 is
//          CEngineEnvironment (rtti-vtables.tsv: slot 1 FrameStart 0x00B8C830, slot 7 WorldFrameUpdate 0x00B8CCF0).
// Callees: the 12-byte base constructor @ 0x00B59710 (manifest "CNavigationLayer::CNavigationLayer", propagated).
// Layout (Ego_r.pdb CEngineEnvironment, 0x654; rebuild/include/engine/CEngineEnvironment.h has no vtable/base
//          so a local model is used): +0xC..+0x18 interpolations (not set here), +0x1C WindSkewHistory[64],
//          +0x31C InterpolatedWindSkewHistory[64], +0x61C/+0x628/+0x634 Current/Next/PreviousWindVector,
//          +0x640..+0x648 speeds, +0x64C CurrentRenderFrame, +0x650 EnvironmentalEffectsAlwaysUpdate, +0x651 ShowWindVector.
// Shape: C3DVector has a user ctor and a user copy ctor but no operator=, so each history slot is written through a
//          pointer register (`lea ebx,[eax-300h]`); the two zero temporaries are hoisted to the frame and re-read.
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINEENVIRONMENT
#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND
#define FABLE_RETAIL_ENVIRONMENT_FRAMESTART_PASS30
#define FABLE_RETAIL_CENGINEENVIRONMENT_WORLDFRAMEUPDATE_PASS26
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CEngineEnvironment.h"

CEngineEnvironment::CEngineEnvironment()
    : CurrentWindVector(1.0f, 0.0f, 0.0f), NextWindVector(1.0f, 0.0f, 0.0f), PreviousWindVector(1.0f, 0.0f, 0.0f),
      CurrentWindSpeed(0.0f), NextWindSpeed(0.0f), PreviousWindSpeed(0.0f), CurrentRenderFrame(0),
      EnvironmentalEffectsAlwaysUpdate(false), ShowWindVector(false)
{
    for (long i = 0; i < 64; ++i) {
        WindSkewHistory[i] = C3DVector(0.0f, 0.0f, 0.0f);
        InterpolatedWindSkewHistory[i] = C3DVector(0.0f, 0.0f, 0.0f);
    }
}
