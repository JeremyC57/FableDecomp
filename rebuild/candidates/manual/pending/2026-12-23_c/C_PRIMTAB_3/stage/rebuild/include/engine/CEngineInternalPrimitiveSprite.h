#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVESPRITE_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVESPRITE_H
// New header (wfE5; no repo header for the class): Ego_r.pdb CEngineInternalPrimitiveSprite, 0x88 bytes, : CEngineInternalPrimitiveBase
// (0x48) -- member names, types and offsets from ghidra_out/struct_layouts_egor.tsv. RenderSingleSprite 0x00BC04F0 reads WorldPos +0x48,
// BankIndex +0x54, Frame +0x5C, SizeX/Y +0x60/+0x64, OffsetFactorX/Y +0x68/+0x6C, BSphereRadius +0x70, Angle +0x74, BlendMode +0x78,
// BlendOp +0x7C, Colour +0x80 and the flag byte +0x84 (Modulate2X 1, Lit 2, Sprite3D 4, RotateAroundCentre 8, RotateAroundZAxis 0x10,
// IsParticle 0x20, ZBuffer 0x40). No own virtuals are modelled (the base's vptr is the class's).
#include "rebuild_abi.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
class CTexture;
class CEngineInternalPrimitiveSprite : public CEngineInternalPrimitiveBase {
public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_VIRTUAL_MODEL
    // Opt-in (GEN5, GEN_GDEL_2): this class's overrides in retail vftable 0x012A5444, declarations only, no layout change. Needs
    // FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED and FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER.
    virtual void Update(const CEnginePrimitive&, unsigned long);   // slot 5 0x00BAD670
    virtual bool GetWorldPosition(C3DVector&);   // slot 15 0x00BB16E0
    virtual bool GetBoundingSphereWorldSpace(C3DBoundingSphere&);   // slot 18 0x00BACF00
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_TYPE_CTOR
protected:
    // Opt-in: FableWin.pdb ??0CEngineInternalPrimitiveSprite@@IAE@W4EEnginePrimitiveType@@K@Z, for the derived flare sprite; expanded in 0x00BCDF50. No layout change.
    CEngineInternalPrimitiveSprite(EEnginePrimitiveType type, unsigned long flags) : CEngineInternalPrimitiveBase(type, flags) { }
public:
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_CTOR
    // Opt-in (B6, B_PRIMHANDLE_4): the default constructor, inline in retail's CreateInternalPrimitive 0x00BACF90 and AddSprite 0x00BAE160
    // (0x00BAE17A `push 200000h ; push 7`, call 0x00B8FF00, store of table 0x012A5444). No layout change.
    CEngineInternalPrimitiveSprite() : CEngineInternalPrimitiveBase(7, 0x200000) { }
#endif
    C3DVector                 WorldPos;                                  // +0x48
    unsigned long             BankIndex;                                 // +0x54
    CTexture*                 Texture;                                   // +0x58
    unsigned long             Frame;                                     // +0x5c
    float                     SizeX;                                     // +0x60
    float                     SizeY;                                     // +0x64
    float                     OffsetFactorX;                             // +0x68
    float                     OffsetFactorY;                             // +0x6c
    float                     BSphereRadius;                             // +0x70
    float                     Angle;                                     // +0x74
    EEnginePrimitiveBlendMode BlendMode;                                 // +0x78
    EEnginePrimitiveBlendOp   BlendOp;                                   // +0x7c
    CRGBColour                Colour;                                    // +0x80
    unsigned char             Modulate2X : 1;                            // +0x84 bit 0
    unsigned char             Lit : 1;                                   //        bit 1
    unsigned char             Sprite3D : 1;                              //        bit 2
    unsigned char             RotateAroundCentre : 1;                    //        bit 3
    unsigned char             RotateAroundZAxis : 1;                     //        bit 4
    unsigned char             IsParticle : 1;                            //        bit 5
    unsigned char             ZBuffer : 1;                               //        bit 6
};
FABLE_STATIC_ASSERT_AT(44, sizeof(CEngineInternalPrimitiveSprite) == 0x88);
#endif // FABLE_ENGINE_CENGINEINTERNALPRIMITIVESPRITE_H
