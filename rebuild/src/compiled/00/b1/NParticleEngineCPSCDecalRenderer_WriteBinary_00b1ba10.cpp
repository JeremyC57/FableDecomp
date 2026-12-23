// NParticleEngine::CPSCDecalRenderer::WriteBinary(CDataOutputStream&) const -- serialize the decal renderer: life, bank, the three colours, the packed bit-field integers and flags, the pool floats and the stencil width
// Leaf: ?WriteBinary@CPSCDecalRenderer@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B1BA10, 610 bytes (vtable slot 16 of CPSCDecalRenderer, 0x012A09BC).
// Callees (lane names, as in the landed CPSCAttractor/CPSCLight WriteBinary): WriteFloat 0x00993EE0, WriteLong
//   0x00993EB0, WriteColour(const CRGBColour&) 0x00993F30, WriteULong 0x00993EA0 (propagated label "WriteCBYTE"),
//   WriteEBOOL 0x00993E30.
// Name: Ego_r.pdb + FableWin.pdb (virtual, const, reference parameter); was a non-virtual member with a pointer parameter.
// Layout: engine/CPSCDecalRenderer.h, Ego_r.pdb names/types; retail offsets equal the PDB: unsigned long bit-field words at
//   +0x20 (BlendMode:3 BlendOp:3 Flags:10 FadeInEndInteger:10), +0x24, +0x28, +0x2c (three colour flags, FlickerBias:8,
//   two 10-bit flicker integers), +0x30 FlickerSpeed:12; unsigned char flag bits at +0x34/+0x35.
// Shape: one stream call per member in the original's write order (the flicker integers are written alpha, size,
//   bias, speed, unlike their declaration order); VC7.1 picks byte/word loads for fields at byte boundaries.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CPSCDecalRenderer.h"
#include "engine/CDataOutputStream.h"

void NParticleEngine::CPSCDecalRenderer::WriteBinary(CDataOutputStream& out) const
{
    out.WriteFloat(DecalLifeSecs);
    out.WriteSLONG(DecalBankIndex);
    out.WriteColour(StartColour);
    out.WriteColour(MidColour);
    out.WriteColour(EndColour);
    out.WriteULONG(BlendMode);
    out.WriteULONG(BlendOp);
    out.WriteULONG(Flags);
    out.WriteULONG(FadeInEndInteger);
    out.WriteULONG(FadeOutBeginInteger);
    out.WriteULONG(StartRenderSize);
    out.WriteULONG(AlphaFadeMinimum);
    out.WriteULONG(EndRenderSize);
    out.WriteULONG(AnimationTimeSecs);
    out.WriteULONG(SizeFadeMinimum);
    out.WriteEBOOL(UseStartColour);
    out.WriteEBOOL(UseMidColour);
    out.WriteEBOOL(UseEndColour);
    out.WriteEBOOL(AlphaFadeEnable);
    out.WriteEBOOL(SizeFadeEnable);
    out.WriteEBOOL(ForceAnimationTime);
    out.WriteULONG(FlickerMinAlphaInteger);
    out.WriteULONG(FlickerMinSizeInteger);
    out.WriteULONG(FlickerBias);
    out.WriteULONG(FlickerSpeed);
    out.WriteEBOOL(FlickerEnable);
    out.WriteEBOOL(PoolingEnable);
    out.WriteEBOOL(PoolIncreaseAlphaEnable);
    out.WriteEBOOL(PoolIncreaseSizeEnable);
    out.WriteEBOOL(PoolIncreaseLifeEnable);
    out.WriteFloat(MaxPoolSize);
    out.WriteFloat(MaxPoolAlpha);
    out.WriteFloat(MaxPoolLife);
    out.WriteEBOOL(PoolIncreaseFrameEnable);
    out.WriteFloat(PoolFrameIncreaseRate);
    out.WriteFloat(StencilCubeWidth);
}
