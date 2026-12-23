// NParticleEngine::CPSCDecalRenderer::DatabaseCopy(const CPSCBase& other) -- copy another decal-renderer component's settings field by field: life, bank, the packed blend/fade/size/animation/flicker bit-fields, the colours, the pooling flags and limits, the stencil cube width
// Leaf: ?DatabaseCopy@CPSCDecalRenderer@NParticleEngine@@UAEXABVCPSCBase@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B1B810, length 512 bytes (509 + int3 padding), `ret 4`. No callees.
// Name: Ego_r.pdb + FableWin.pdb (virtual, reference parameter); was a non-virtual member with a pointer parameter.
// Layout: engine/CPSCDecalRenderer.h, Ego_r.pdb CPSCDecalRenderer (retail offsets equal the PDB): DecalLifeSecs +0x0c, DecalBankIndex +0x10, colours
//   +0x14/+0x18/+0x1c, ulong bit-field words +0x20 (BlendMode:3, BlendOp:3, Flags:10, FadeInEndInteger:10), +0x24
//   (FadeOutBeginInteger:10, StartRenderSize:11, AlphaFadeMinimum:7), +0x28 (EndRenderSize:11, AnimationTimeSecs:14,
//   SizeFadeMinimum:7), +0x2c (three Use*Colour bits, FlickerBias:8, FlickerMinAlphaInteger:10, FlickerMinSizeInteger:10),
//   +0x30 (FlickerSpeed:12), uchar flag bytes +0x34 (eight enables) / +0x35 (PoolIncreaseFrameEnable), pool limits
//   +0x38..+0x44, StencilCubeWidth +0x48.
// Shape: one bit-field assignment per setting in the editor's order (not declaration order); each compiles to VC7.1's
//   `xor ; and mask ; xor` merge, and a field ending at the top bit of its unit uses the `& ~mask ^ src` form.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CPSCDecalRenderer.h"

void NParticleEngine::CPSCDecalRenderer::DatabaseCopy(const CPSCBase& other)
{
    const CPSCDecalRenderer& source = static_cast<const CPSCDecalRenderer&>(other);
    DecalLifeSecs = source.DecalLifeSecs;
    DecalBankIndex = source.DecalBankIndex;
    ForceAnimationTime = source.ForceAnimationTime;
    AnimationTimeSecs = source.AnimationTimeSecs;
    StartRenderSize = source.StartRenderSize;
    EndRenderSize = source.EndRenderSize;
    BlendMode = source.BlendMode;
    BlendOp = source.BlendOp;
    FadeInEndInteger = source.FadeInEndInteger;
    FadeOutBeginInteger = source.FadeOutBeginInteger;
    AlphaFadeEnable = source.AlphaFadeEnable;
    AlphaFadeMinimum = source.AlphaFadeMinimum;
    SizeFadeEnable = source.SizeFadeEnable;
    SizeFadeMinimum = source.SizeFadeMinimum;
    UseStartColour = source.UseStartColour;
    UseMidColour = source.UseMidColour;
    UseEndColour = source.UseEndColour;
    StartColour = source.StartColour;
    MidColour = source.MidColour;
    EndColour = source.EndColour;
    Flags = source.Flags;
    FlickerEnable = source.FlickerEnable;
    FlickerSpeed = source.FlickerSpeed;
    FlickerBias = source.FlickerBias;
    FlickerMinAlphaInteger = source.FlickerMinAlphaInteger;
    FlickerMinSizeInteger = source.FlickerMinSizeInteger;
    PoolingEnable = source.PoolingEnable;
    PoolIncreaseAlphaEnable = source.PoolIncreaseAlphaEnable;
    PoolIncreaseSizeEnable = source.PoolIncreaseSizeEnable;
    PoolIncreaseLifeEnable = source.PoolIncreaseLifeEnable;
    MaxPoolSize = source.MaxPoolSize;
    MaxPoolAlpha = source.MaxPoolAlpha;
    MaxPoolLife = source.MaxPoolLife;
    PoolIncreaseFrameEnable = source.PoolIncreaseFrameEnable;
    PoolFrameIncreaseRate = source.PoolFrameIncreaseRate;
    StencilCubeWidth = source.StencilCubeWidth;
}
