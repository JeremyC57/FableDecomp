// CHeroMorphDef::operator=(const CHeroMorphDef&) -- def copy: the CDefClassBase part, then the four morph maps in declaration order; returns *this
// Leaf: ??4CHeroMorphDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E6F0B, 105 bytes; size TU
// Identity: reached through the 5-byte jump 0x004E6F06 in slot 19 (Copy) of the class table 0x01242BCC of CHeroMorphDef.
// Callees: CDefClassBase::operator= 0x00431F10 and operator= of the maps' vectors: 0x004E6F74 (TextureMorphs +0x28), 0x004E72C8
//   (SkeletalMorphs +0x38), 0x004E711E (ParticleMorphs +0x48 and IdleParticleMorphs +0x58).
// Shape: each map is copied in place: its vector's operator=, nothing for the empty comparator, then the Dirty byte at +0x0D.
// Form: engine/CTCHeroMorph.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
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
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_CHEROMORPHDEF_ASSIGN_DECL
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
#pragma optimize("s", on)

CHeroMorphDef& CHeroMorphDef::operator=(const CHeroMorphDef& other)
{
    CDefClassBase::operator=(other);
    TextureMorphs = other.TextureMorphs;
    SkeletalMorphs = other.SkeletalMorphs;
    ParticleMorphs = other.ParticleMorphs;
    IdleParticleMorphs = other.IdleParticleMorphs;
    return *this;
}
