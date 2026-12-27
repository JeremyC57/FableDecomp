// CHeroMorphDef::Alloc() -- the factory of the definition class
// Leaf: ?Alloc@CHeroMorphDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E4219, 22 bytes, compiled for size: operator new 0x00BFEA1A, then a jump to the constructor 0x004E373B.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Class table: 0x01242BCC (RTTI .?AVCHeroMorphDef@@).
// Constructor, destructor 0x004E424B and deleting destructor 0x004E422F are the compiler's own; their rows are this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CHEROMORPHDEF_ALLOC
#include "engine/CThing.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CTCHeroMorph.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CHeroMorphDef::Alloc()
{
    return new CHeroMorphDef;
}
