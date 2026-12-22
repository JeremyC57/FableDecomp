// CParticleMorphs::~CParticleMorphs() -- the compiler-generated destructor: the storage of the Morphs vector map is freed when there is some
// Leaf: ??1CParticleMorphs@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E794C, 14 bytes, thiscall; size TU
// Identity: the type records of FableWin.pdb and Ego_r.pdb list ~CParticleMorphs as compiler-generated; its only caller is CPersistContext::Transfer<CParticleMorphs> 0x004E78F2
//   (the traits object's DefaultVal), which binds this spelling. No vftable store (the class has none).
// Callees: free 0x00BFEA14.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00458C66.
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
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT.
void EmitCParticleMorphsDestructor(CParticleMorphs* p)
{
    p->CParticleMorphs::~CParticleMorphs();
}
}
