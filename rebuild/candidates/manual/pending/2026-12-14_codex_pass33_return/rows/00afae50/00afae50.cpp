// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_OWNER_PASS32
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_COMPONENT_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_CPARTICLE_BOUNDING_POS_PASS32
// NParticleEngine::CPSCRenderSprite::AddToBoundingSphere -- Expand a sprite bounding sphere to include active sprites and trails.
// Leaf: ?AddToBoundingSphere@CPSCRenderSprite@NParticleEngine@@UAE_NAAVC3DBoundingSphere@@MAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@@Z
// Retail: 0x00AFAE50, 2405 bytes, thiscall.
// Identity: FableWin.pdb ?AddToBoundingSphere@CPSCRenderSprite@NParticleEngine@@UAE_NAAVC3DBoundingSphere@@MAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@@Z;
//   slot 19 of the CPSCRenderSprite vtable (slot 19 AddToBoundingSphere of CPSCBase 0x00AF2A30 and CPSCLight 0x00B18AF0, `ret 10h`).
//   NParticleEngine::GetGraphicBank 0x00AEAAA0 (+ CGraphicDataBank slot 20 GetNoFramesInGraphic 0x00A013E0), CParticleSystem::
//   GetSystemTransform 0x00AF2250 (x3), ClearParticle 0x00AF5090, ScaleParticleDimensions(C2DVector&) 0x00AF8F00, _CIfmod.
//   GFFloatToLongCeil in GetRecordedPos -- the shared engine/GFFloatToLongNear.h / GFFastFloatToLong.h / GFFloatToLongCeil.h.
#define FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_PASS24
#define FABLE_RETAIL_CPARTICLE_BOUNDING_RECORDED_PASS24
#define FABLE_RETAIL_CPARTICLESYSTEM_BOUNDING_TRANSFORM_PASS24
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICINFO_PASS22_SPRITE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_MULASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ADDTOBOUNDS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_C2DVECTOR_INLINE
#define FABLE_RETAIL_CPARTICLE_SPRITE
#define FABLE_RETAIL_CPSCRENDERSPRITE_BOUNDING_PASS24
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/GFPackFloat.h"
#include "engine/GFGetInterpolatedValue.h"
#include "engine/GFFloatToLongCeil.h"
#include "engine/GFFastFloatToLong.h"
#include "engine/CPSCRenderSprite.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicInfoFrame.h"
namespace NParticleEngine {
long FABLE_FASTCALL GetTickRate();
const CGraphicDataBank& FABLE_FASTCALL GetGraphicBank();
bool CPSCRenderSprite::AddToBoundingSphere(C3DBoundingSphere& bsphere, const float interpolate, CParticleSystem& system,
                                           const CParticleUpdateParameters<unsigned long, unsigned long>& params)
{
    if (!SpriteBankIndex && !TrailBankIndex)
        return false;
    const float start_render_size = GFUnpackFloat(StartRenderSize, 11, 0.0f, 20.0f, 2);
    const float end_render_size = GFUnpackFloat(EndRenderSize, 11, 0.0f, 20.0f, 2);
    const float anim_time_secs = GFUnpackFloat(AnimationTimeSecs, 14, 0.1f, 100.0f, 2);
    const float trail_width = GFUnpackFloat(TrailWidth, 10, 0.0f, 10.0f, 2);
    const float trail_max_delay = 2.0f;
    const float trail_length_f = TrailLengthInteger * 0.001f;
    const float one_on_trail_max_delay = 1.0f / trail_max_delay;
    const bool trail_delay_greater_than_max = trail_length_f > trail_max_delay;
    const float trail_delay = trail_delay_greater_than_max ? trail_max_delay : trail_length_f;
    const float trail_stretch = trail_delay * one_on_trail_max_delay;
    const float tick_rate=(float)GetTickRate();
    const float anim_step=1.0f/(anim_time_secs*tick_rate);
    const float normalised_time = system.GetNormalisedTime() < 0.0f ? 0.0f :
        system.GetNormalisedTime() > 1.0f ? 1.0f : system.GetNormalisedTime();
    const CGraphicDataBank& bank = GetGraphicBank();
    const long no_frames_in_graphic = SpriteBankIndex ? bank.GetNoFramesInGraphic(SpriteBankIndex) : 0;
    const long no_frames_in_graphic_sub_one = no_frames_in_graphic - 1;
    float anim_percent = normalised_time;
    if (anim_percent < 0.0f) anim_percent = 0.0f;
    else if (anim_percent > 1.0f - DELTA_NOTIONAL_ZERO) anim_percent = 1.0f - DELTA_NOTIONAL_ZERO;
    float aspect_ratio = 0.0f;
    if (SpriteBankIndex) {
        const CGraphicInfoFrame* graphic_frame=bank.PeekGraphic(SpriteBankIndex)->PeekInfoFrame(0);
        aspect_ratio=(float)graphic_frame->GetHeight()/graphic_frame->GetWidth();
    }
    // The editor tests a second zero flag mask here. Only the half-size arm survives in retail.
    const float size_factor = 0.5f;
    C3DVector pos;
    C3DVector trail_pos2;
    C3DVector trail_pos2_sub_pos;
    C2DVector size;
    bool valid = false;
    // The original local records the two-bank case and drops out of the release build.
    const float sphere_count_multiplier = SpriteBankIndex ? (TrailBankIndex ? 2.0f : 1.0f) : 1.0f;
    for (CParticleSystem::ParticleIterator it_particle = system.GetParticleList().begin(); it_particle != system.GetParticleList().end(); ++it_particle) {
        const CParticle& particle = **it_particle;
        if (particle.IsActive(interpolate)) {
            pos = particle.GetInterpolatedPos(interpolate);
            system.TransformPosIfLocal(pos);
            if (TrailBankIndex) {

                if (trail_delay_greater_than_max) {
                    trail_pos2 = particle.GetRecordedPos(trail_max_delay, interpolate);
                    system.TransformPosIfLocal(trail_pos2);
                    trail_pos2 = pos + (trail_pos2 - pos) * trail_stretch;
                } else {
                    trail_pos2 = particle.GetRecordedPos(trail_length_f, interpolate);
                    system.TransformPosIfLocal(trail_pos2);
                }

                trail_pos2_sub_pos = trail_pos2 - pos;
                bsphere.AddToBounds(pos + trail_pos2_sub_pos * 0.5f,
                    (trail_width > trail_pos2_sub_pos.GetAccurateMagnitude() ?
                        trail_width : trail_pos2_sub_pos.GetAccurateMagnitude()) * 0.5f);
                valid = true;
            }
            if (SpriteBankIndex) {
                float life_timer = particle.GetInterpolatedLifetimer(interpolate);
                if (ForceAnimationTime) {
                    anim_percent = life_timer * anim_step;
                    anim_percent = (float)fmod(anim_percent, 1.0f);
                }

                size.X = GFGetInterpolatedValue(start_render_size, end_render_size, anim_percent);
                size.Y = size.X * aspect_ratio;
                system.ScaleParticleDimensions(size);
                bsphere.AddToBounds(pos, size.GetMagnitude() * size_factor);
                valid = true;
            }
        } else if (particle.GetInterpolatedLifetimer(interpolate) > particle.GetMaxLife())
            system.ClearParticle(it_particle);
    }
    if (!valid) {
        PrimHandle.Clear();
        TrailPrimHandle.Clear();
    }
    return valid;
}
}
