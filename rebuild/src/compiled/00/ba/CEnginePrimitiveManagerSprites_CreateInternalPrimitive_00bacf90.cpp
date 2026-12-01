// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerSprites@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF563 (2026-12-01, NF554-1 slot-named row, slot 1 of vftable 0x012A55B4, RTTI .?AVCEnginePrimitiveManagerSprites@@): the manager onto
//   engine/CEnginePrimitiveManagerSprites.h (FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITES_CLASS, declaration line 14, virtual, slot 1) in the
//   landed NF557 0x00BAA820 form, with the PDB parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEnginePrimitiveManagerSprites@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check
//   (NF542-2): Ego_r's twin 0x00A636C0 (64 bytes, as retail; `ret 4` three times) calls operator new then ??0CEngineInternalPrimitiveBase@@QAE@JK@Z
//   at the same points; Ego_r's vftable 0x010B7204 has retail's slot order (3 FrameStart, 5 RenderSubPrimitive agree_pdb by name).
//   The primitive class keeps HEAD's row-local model (unchanged). Was the row-local non-virtual
//   ?CreateInternalPrimitive@CEnginePrimitiveManagerSprites@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManagerSprites::CreateInternalPrimitive(long type) -- only for type 7: allocate and construct a sprite primitive (0x88 bytes: base type 7, flags 0x200000); null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BACF90.
// Callees: operator new @ 0x00BFEA1A (non-throwing), CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase @ 0x00B8FF00 (7, 0x200000). Vtable 0x012A5444 =
// CEngineInternalPrimitiveSprite (rtti-vtables.tsv). Shape: the type test `cmp [esp+4],7 ; je` precedes `push esi` (an early `xor eax,eax ; ret 4`); `this` is unused.
void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

class CEngineInternalPrimitiveBase { public:              // engine/CEngineInternalPrimitiveBase.h (PDB, 0x48 bytes): the base constructor takes (type, flags)
    virtual void v00();
    unsigned char _pad04[0x44];                    // +0x04 .. +0x48
    CEngineInternalPrimitiveBase(long type, unsigned long flags);   // 0x00B8FF00
};

class CEngineInternalPrimitiveSprite : public CEngineInternalPrimitiveBase { public:   // vtable 0x012A5444; 0x88 bytes
    unsigned char _rest48[0x40];           // +0x48 .. +0x88 (not initialised here)
    virtual void v00();
    CEngineInternalPrimitiveSprite() : CEngineInternalPrimitiveBase(7, 0x200000) { }
};


#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITES_CLASS
#include "engine/EEnginePrimitiveType.h"
#include "engine/CEnginePrimitiveManagerSprites.h"

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerSprites::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    if (type != 7)
        return 0;
    return new CEngineInternalPrimitiveSprite;
}