// CEngineSubPrimitive2DSprite::CEngineSubPrimitive2DSprite(CEngineInternalPrimitive2DSprite* parent) -- the sub-primitive base (parent kept, no next sub-primitive) and this class's vtable
// Leaf: ??0CEngineSubPrimitive2DSprite@@QAE@PAVCEngineInternalPrimitive2DSprite@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00bace50, 34 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x012A5438 (RTTI .?AVCEngineSubPrimitive2DSprite@@ : CEngineSubPrimitiveBase); Ego_r.pdb ??0CEngineSubPrimitive2DSprite@@QAE@PAVCEngineInternalPrimitive2DSprite@@@Z; caller CEnginePrimitiveManager2DSprites::RenderSpritePrim 0x00BB0970 (twice).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Shape (family L116 = landed family K056, 0x00BB1780): CEngineSubPrimitiveBase's inline constructor (Ego_r.pdb Parent +0x0C,
//   NextSubPrimitive +0x10 cleared); the base's own vptr store is dead and dropped, leaving only 0x012A5438.
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS   // the ??_G 0x00B9C110 stores no own vtable and frees through the class operator delete 0x00BEB550
#include "engine/CEngineSubPrimitiveBase.h"
class CEngineInternalPrimitiveBase { };
class CEngineInternalPrimitive2DSprite : public CEngineInternalPrimitiveBase { };   // RTTI: base at offset 0
class CEngineSubPrimitive2DSprite : public CEngineSubPrimitiveBase {
public:
    CEngineSubPrimitive2DSprite(CEngineInternalPrimitive2DSprite* parent);
};
CEngineSubPrimitive2DSprite::CEngineSubPrimitive2DSprite(CEngineInternalPrimitive2DSprite* parent)
    : CEngineSubPrimitiveBase(parent)
{
}