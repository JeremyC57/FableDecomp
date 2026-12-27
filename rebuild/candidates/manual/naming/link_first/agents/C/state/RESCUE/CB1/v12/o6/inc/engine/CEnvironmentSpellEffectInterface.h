#ifndef FABLE_ENGINE_CENVIRONMENTSPELLEFFECTINTERFACE_H
#define FABLE_ENGINE_CENVIRONMENTSPELLEFFECTINTERFACE_H
// Retail opt-in (Codex pass18): original Ego_r3fd1c/3fd23/3fd2c,
// native timed-entry copy and both PDB nested-type spellings.
#include "engine/C3DVector.h"
#include "engine/CRGBFloatColour.h"
class CEnvironment;
#ifndef FABLE_ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_DEFINED
#define FABLE_ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_DEFINED
enum ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION {ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_INVALID=0,ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_WORLD_SPACE=1,ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_SCREEN_SPACE=2};
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RENDERFRAME
#include "engine/CIDrawEnvironmentScreenEffectParams.h"
#endif
class CEnvironmentSpellEffectInterface {
public:
 // Retail opt-in (PLAN3 S2_RBP, row 0x008857E0): the PDB special members of the two radial-blur records, empty / memberwise and inlined in
 // retail. FableWin.pdb ??0CRadialBlurParams@CEnvironmentSpellEffectInterface@@QAE@XZ (0x0246CC40), ??0CRadialBlurPositionParams@..@@QAE@XZ
 // (0x0246CE70) and @QAE@ABU01@@Z (0x0246D380); Ego_d Environment_Spell_Effect_Interpolator.obj carries both default constructors. With
 // them the records are returned through the hidden result pointer in ecx, as 0x008854A0 / 0x00885680 return them.
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
 struct CRadialBlurParams {
  CRadialBlurParams() {}
  CRGBFloatColour ThresholdColour,IntensityColour;float Length,Fade,Range,Twist;
 };
 struct CRadialBlurPositionParams {
  CRadialBlurPositionParams() {}
  CRadialBlurPositionParams(const CRadialBlurPositionParams& o)
   : AreaCenter(o.AreaCenter), BlurCenter(o.BlurCenter), AreaTrackPos(o.AreaTrackPos), BlurTrackPos(o.BlurTrackPos) {}
  C3DVector AreaCenter,BlurCenter;ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION AreaTrackPos,BlurTrackPos;
 };
#else
 struct CRadialBlurParams {CRGBFloatColour ThresholdColour,IntensityColour;float Length,Fade,Range,Twist;};
 struct CRadialBlurPositionParams {C3DVector AreaCenter,BlurCenter;ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION AreaTrackPos,BlurTrackPos;};
#endif
 struct CDisplacementParams {CRGBFloatColour MonochromeEffectColour;};
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
 struct CScreenFilterParams {
  CScreenFilterParams() { SetToDefault(); }
#ifdef FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
  // FableWin calls this nonconst method to compose the filter at every visited node.
  CScreenFilterParams LerpTo(const CScreenFilterParams& destination, float lerp);
#endif
  void SetToDefault() {
   Brightness = 0.0f;
   Contrast = 0.0f;
   Alpha = 0.0f;
   Saturation = 1.0f;
   Tint.Initialise(1.0f, 1.0f, 1.0f, 1.0f);
  }
  float Alpha, Saturation, Contrast, Brightness;
  CRGBFloatColour Tint;
 };
#else
 struct CScreenFilterParams {float Alpha,Saturation,Contrast,Brightness;CRGBFloatColour Tint;};
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RENDERFRAME
 // Retail opt-in (chunk 2019, row 0x006B42F0 CEnvironment::RenderUpdate): Ego_r.pdb names
 // ?GetRenderFrameInterpolatedRadialBlurParameters@CEnvironmentSpellEffectInterface@@QAE?AUCIDrawEnvironmentRadialBlurParameters@@M@Z,
 // ?GetRenderFrameInterpolatedDisplacementParameters@..@QAE?AUCIDrawEnvironmentDisplacementParameters@@M@Z and
 // ?GetRenderFrameInterpolatedScreenFilterParameters@..@QAE?AUCIDrawEnvironmentScreenFilterParameters@@M@Z, out of line in retail at
 // 0x008857E0 / 0x00885900 / 0x008859F0 (RenderUpdate calls them in that order on SpellEffectInterface +0x1960 with the hidden result
 // pointer and the frame fraction, 0x006B483C / 0x006B485C / 0x006B4889). Declarations only.
 CIDrawEnvironmentRadialBlurParameters GetRenderFrameInterpolatedRadialBlurParameters(float frame_fraction);       // 0x008857E0
 CIDrawEnvironmentDisplacementParameters GetRenderFrameInterpolatedDisplacementParameters(float frame_fraction);   // 0x00885900
 CIDrawEnvironmentScreenFilterParameters GetRenderFrameInterpolatedScreenFilterParameters(float frame_fraction);   // 0x008859F0
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_INTERPOLATE
 // Retail opt-in (PLAN3 S2_RBP, row 0x008857E0 GetRenderFrameInterpolatedRadialBlurParameters): Ego_r.pdb 0x008C4F90 / 0x008C5150 and
 // FableWin.pdb 0x02A57250 / 0x02A57460, public static __fastcall (`SI`), retail 0x008854A0 / 0x00885680 (hidden result pointer in ecx,
 // `from` in edx, t and `to` on the stack). Declarations only; needs the RADIALBLUR_CTORS records.
 static CRadialBlurParams __fastcall InterpolateRadialBlurParams(float t, const CRadialBlurParams& from, const CRadialBlurParams& to);   // 0x008854A0
 static CRadialBlurPositionParams __fastcall InterpolateRadialBlurPositionParams(float t, const CRadialBlurPositionParams& from,
                                                                                const CRadialBlurPositionParams& to);                // 0x00885680
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETRADIALBLURPARAMS
 // Retail opt-in (PLAN3 S2_RBP, row 0x008853A0): Ego_r.pdb 0x008C4AD0 / 0x008C4E00 and FableWin.pdb 0x02A56BD0 / 0x02A56B30, the two
 // SetRadialBlurParams overloads, retail 0x00885070 (vectors) and 0x008853A0 (floats, splat into vectors). Declarations only.
 void SetRadialBlurParams(const C3DVector& strength, float a, const C3DVector& radius, float b, float c, float d, bool e);   // 0x00885070
 void SetRadialBlurParams(float strength, float a, float radius, float b, float c, float d, bool e);                       // 0x008853A0
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETTERS
 // Retail opt-in (PLAN3 G07, rows 0x00884E90 / 0x00884F60 / 0x00884F90 / 0x00884FE0 and their caller 0x006B8640
 // CEnvironmentSpellEffectInterpolator::FrameUpdate): the four record setters, Ego_r.pdb 0x008C48F0 / 0x008C49C0 / 0x008C49F0 / 0x008C4A40
 // and FableWin.pdb 0x02A56D40 / 0x02A56FF0 / 0x02A57040 / 0x02A57120 (records nested: `ABUCRadialBlurParams@1@`; the displacement
 // setter takes the colour itself, ABVCRGBFloatColour@@). Each copies the record into the current slot and, unless `interpolate`, into
 // the PrevFrame slot as well. Declarations only.
 void SetRadialBlurParams(const CRadialBlurParams& params, bool interpolate);                       // 0x00884E90
 void SetRadialBlurPositionParams(const CRadialBlurPositionParams& params, bool interpolate);       // 0x00884F60
 void SetDisplacementMonochromeEffectColour(const CRGBFloatColour& colour, bool interpolate);       // 0x00884F90
 void SetScreenFilterParams(const CScreenFilterParams& params, bool interpolate);                   // 0x00884FE0
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETRADIALBLURCENTERWORLDPOS
 // Retail opt-in (NF201, 2026-11-20, row 0x0079C750 CTCBulletTime::PlayCreatureOnHitEffect): Ego_r.pdb 0x008C4B60 + FableWin.pdb 0x02A56CC0
 // ?SetRadialBlurCenterWorldPos@CEnvironmentSpellEffectInterface@@QAEXABVC3DVector@@_N@Z = retail 0x00885110 (called on
 // SpellEffectInterface +0x1960 with the creature's position and `push 1`, 0x0079C856..0x0079C86B). Declaration only.
 void SetRadialBlurCenterWorldPos(const C3DVector& position, bool immediate);                // 0x00885110
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_FRAMEUPDATE
 // Retail opt-in (NF118, PRIORITY q4757, row 0x006B32A0 CEnvironment::UpdateInterpolation): Ego_r.pdb / FableWin.pdb
 // ?FrameUpdate@CEnvironmentSpellEffectInterface@@QAEXXZ, retail 0x00885010 (landed: copies the four current-frame records into
 // the PrevFrame* slots); UpdateInterpolation tail-jumps to it on SpellEffectInterface +0x1960. Declaration only.
 void FrameUpdate();                                                                          // 0x00885010
#endif
#ifdef FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_CTOR
 // Opt-in (row 0x006B4900): the constructor of both PDBs. Declaration only.
 CEnvironmentSpellEffectInterface(CEnvironment* environment);                                 // 0x008852E0
#endif
private:
 CEnvironment* Environment;
 CRadialBlurParams RadialBlurParams;
 CRadialBlurPositionParams RadialBlurPositionParams;
 CDisplacementParams DisplacementParams;
 CScreenFilterParams ScreenFilterParams;
 CRadialBlurParams PrevFrameRadialBlurParams;
 CRadialBlurPositionParams PrevFrameRadialBlurPositionParams;
 CDisplacementParams PrevFrameDisplacementParams;
 CScreenFilterParams PrevFrameScreenFilterParams;
};
#endif
