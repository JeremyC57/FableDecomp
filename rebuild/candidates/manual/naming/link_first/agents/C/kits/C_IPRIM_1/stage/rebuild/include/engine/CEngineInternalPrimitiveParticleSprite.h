// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLESPRITE
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#ifndef FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#endif
#ifndef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#endif
#endif
#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEPARTICLESPRITE_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEPARTICLESPRITE_H
// New overlay header (row 0x00BBF4A0 CEnginePrimitiveManagerParticleSpriteGroup::RenderSubPrimitive): CEngineInternalPrimitiveParticleSprite
// : CEngineInternalPrimitiveBase, own members with their Ego_r.pdb names and offsets (struct_layouts_egor.tsv, sizeof 0x68; no container,
// retail = Ego_r): WorldPos +0x48 (0x00BC00C3), Size +0x54 (0x00BBFFF7 / 0x00BC000B), Angle +0x5C (0x00BC00E0), Colour +0x60 (B,G,R,A bytes,
// 0x00BC003D..0x00BC004D), Frame +0x64 (0x00BC001F).
#include "rebuild_abi.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLESPRITE
class C3DVector;
class CEnginePrimitive;
#endif
class CEngineInternalPrimitiveParticleSprite : public CEngineInternalPrimitiveBase {
#ifdef FABLE_RETAIL_ENGINE_PRIMITIVE_DEFAULT_CTOR
public:
    // Opt-in (row 0x00BC1420): both PDBs ??0CEngineInternalPrimitiveParticleSprite@@QAE@XZ; expanded in retail. A declaration only, no layout change.
    CEngineInternalPrimitiveParticleSprite();
#endif
#ifdef FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLESPRITE
public:
    virtual void Update(const CEnginePrimitive&, unsigned long);                                                             // slot 5 0x00BBF2B0
    virtual bool GetWorldPosition(C3DVector&);                                                                               // slot 15 0x00BBF300
private:
#endif
public:
    C3DVector     WorldPos;                                              // +0x48
    C2DVector     Size;                                                  // +0x54
    float         Angle;                                                 // +0x5c
    CRGBColour    Colour;                                                // +0x60
    unsigned long Frame;                                                 // +0x64
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CEngineInternalPrimitiveParticleSprite) == 0x68);
#endif
