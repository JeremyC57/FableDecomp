// CEnginePrimitiveManagerSprites::AddSprite(CTexture* texture, const C3DVector& position, float sizeX, float sizeY, float angle, EEnginePrimitiveBlendMode blendMode, unsigned char alpha, bool lit, bool sprite3D, float offsetX, float offsetY, bool persistent) -- create a sprite primitive (half sizes, offsets as fractions of the half sizes, bank/frame 0, non-persistent unless asked), register it with the manager and return its handle
// Leaf: ?AddSprite@CEnginePrimitiveManagerSprites@@QAE?AVCEnginePrimitiveHandle@@PAVCTexture@@ABVC3DVector@@MMMW4EEnginePrimitiveBlendMode@@E_N3MM3@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAE160, length 364 bytes, `ret 34h` (hidden result + 12 dwords).
// Name: FableWin.pdb `?AddSprite@CEnginePrimitiveManagerSprites@@QAE?AVCEnginePrimitiveHandle@@PAVCTexture@@ABVC3DVector@@MMMW4EEngine
//   PrimitiveBlendMode@@E_N3MM3@Z` -- the 12 parameters + hidden result fit `ret 34h`, and each lands on the Ego_r.pdb member of the
//   created object, whose vtable 0x012A5444 is RTTI CEngineInternalPrimitiveSprite. Label correction: the catalog label
//   "CParticleMorphs_CEntry_Constructor" (_global) is wrong. Parameter names are descriptive (the PDB name set carries none).
// Callees: operator new 0x00BFEA1A (0x88 bytes), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long, unsigned long)
//   0x00B8FF00 (landed; type 7, render-layer mask 0x200000 from the sprite's inline default constructor), CBaseClass::CBaseClass
//   0x0099A2D0 / ~CBaseClass 0x0099A2E0 (the handle's base), CEnginePrimitiveManager::AddPrimitive(CEngineInternalPrimitiveBase&,
//   unsigned long) 0x00BACDD0 (FableWin name; catalog "_Cons_val<...CParticleMorphs::CEntry...>"); the primitive's virtual slots
//   3 (+0x0C, CEnginePersistentPrimitiveBase::NotifyReleased(const CEnginePrimitiveHandle&)) and 1 (+0x04,
//   CIVCountedPointeeBase::Delete() const). Vtable 0x0122F598 CEnginePrimitiveHandle. Constant 0.5f @ 0x0122F59C.
// Inlines (FableWin.pdb names): CEnginePrimitiveHandle ctor / copy ctor / dtor -> Clear(); CIVCountedPointer<CEnginePersistent
//   PrimitiveBase> copy ctor, IsNull, GetRefCount, Release, Reset (adopts: no AddRef, as the landed SetData 0x00B38780);
//   CIVCountedPointeeBase::AddRef / Release / GetRefCount. Shape: the handle dtor must be __forceinline (VC7.1 otherwise calls an
//   out-of-line copy); the pointee's Release() decrements, tests its own count and calls Delete() (`mov edi,[ecx+4] ; lea eax,
//   [ecx+4] ; dec edi ; mov edx,edi ; test edx,edx`); the stores follow the source order WorldPos, sizes, Texture, Angle,
//   BlendMode (Angle/BlendMode/Texture or texture-first orders schedule the loads differently).
// Layout: Ego_r.pdb CEngineInternalPrimitiveBase (Alpha +0x27, Enable/NonPersistent bits +0x34) and CEngineInternalPrimitiveSprite
//   (WorldPos +0x48, BankIndex +0x54, Texture +0x58, Frame +0x5C, SizeX/SizeY +0x60/+0x64, OffsetFactorX/Y +0x68/+0x6C, Angle +0x74,
//   BlendMode +0x78, Lit/Sprite3D bits 1/2 of +0x84); CIVCountedPointeeBase IVRefCount +0x04. The flattened engine headers
//   carry the vptr as a data member, so the polymorphic classes are modelled locally. Slots 2 to 4 are CollectStats, NotifyReleased and
//   WasRendered, overridden by CEngineInternalPrimitiveBase as in retail's table (GEN5, 2026-12-22). The type-7 enumerator is a literal.
// Copies (GEN5, 2026-12-22): the destructors of this unit's local class models are inline, as retail's deleting destructors of CEngineInternalPrimitiveSprite prove; the pick-any copies this unit emits now equal their homes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH   // SetNonPersistent
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_VIRTUAL_MODEL
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESPRITE_CTOR
#include "engine/CEngineInternalPrimitiveSprite.h"
#include "engine/CEnginePrimitiveHandle.h"
class CEnginePrimitiveManager { public:
    void AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags);   // 0x00BACDD0
};
class CEnginePrimitiveManagerSprites : public CEnginePrimitiveManager { public:
    CEnginePrimitiveHandle AddSprite(CTexture* texture, const C3DVector& position, float sizeX, float sizeY, float angle,
                                     EEnginePrimitiveBlendMode blendMode, unsigned char alpha, bool lit, bool sprite3D,
                                     float offsetX, float offsetY, bool persistent);
};
CEnginePrimitiveHandle CEnginePrimitiveManagerSprites::AddSprite(CTexture* texture, const C3DVector& position, float sizeX, float sizeY, float angle,
                                                                 EEnginePrimitiveBlendMode blendMode, unsigned char alpha, bool lit, bool sprite3D,
                                                                 float offsetX, float offsetY, bool persistent)
{
    CEngineInternalPrimitiveSprite* sprite = new CEngineInternalPrimitiveSprite;
    sprite->WorldPos = position;
    sprite->SizeX = sizeX * 0.5f;
    sprite->SizeY = sizeY * 0.5f;
    sprite->Texture = texture;
    sprite->Angle = angle;
    sprite->BlendMode = blendMode;
    sprite->Alpha = alpha;
    sprite->Lit = lit;
    sprite->Sprite3D = sprite3D;
    sprite->SetNonPersistent(!persistent);
    sprite->BankIndex = 0;
    sprite->Frame = 0;
    sprite->OffsetFactorX = offsetX / sprite->SizeX;
    sprite->OffsetFactorY = offsetY / sprite->SizeY;
    CEnginePrimitiveHandle handle;
    handle.SetData(sprite);
    AddPrimitive(*sprite, 0);
    return handle;
}