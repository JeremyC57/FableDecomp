// public: virtual void __thiscall CTextureReplacementDef::Copy(CDefClassBase const *) -- assigns the other definition, which is of this class too
// Leaf: ?Copy@CTextureReplacementDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456244.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTEXTUREREPLACEMENTDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CPersistContext.h"
#include "engine/CTextureReplacementDef.h"

void CTextureReplacementDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CTextureReplacementDef*>(other);
}
