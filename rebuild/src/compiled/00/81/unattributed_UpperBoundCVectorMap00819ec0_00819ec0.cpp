// Leaf: ?UpperBound@?$CVectorMap@W4EHeroMorphType@@VCEntry@CParticleMorphs@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@@QBEPBU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@ABW4EHeroMorphType@@@Z
// CVectorMap<EHeroMorphType, CParticleMorphs::CEntry, ..>::UpperBound(const EHeroMorphType&) const -- binary search for the first 40-byte entry whose signed dword key at +0 is greater than the key
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00819EC0, oracle length 83 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,[ecx] ; mov ecx,[ecx+4] ; sub ecx,esi ; mov eax,magic ; imul ecx ; sar edx,k ; mov ecx,edx ; shr ecx,1Fh ; add ecx,edx ; test ecx,ecx ; jle R ; mov eax,[key] ; push ebx ; push edi ; mov edi,[eax] ; L: mov eax,ecx ; cdq ; sub eax,edx ; sar eax,1 ; lea edx,[eax*N] ; mov ebx,[esi+edx*4] ; cmp edi,ebx ; lea edx,[esi+edx*4] ; jl H ; lea esi,[edx+0x28] ; or edx,-1 ; sub edx,eax ; add ecx,edx ; jmp T ; H: mov ecx,eax ; T: test ecx,ecx ; jg L ; pop edi ; pop ebx ; R: mov eax,esi ; pop esi ; ret 4
// Dinkumware `upper_bound` over the map's contiguous 40-byte entries (count = byte span divided
// by 40 through the multiply-by-reciprocal idiom): halve the count, and unless the key is less
// than the middle entry's key step past the middle (`count -= half + 1`), else keep the lower
// half; the key reference is read once. The negated comparison puts the advance in the
// fall-through block. The manifest label is propagated; the entry's payload is opaque. One of
// 8 bodies of this shape.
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
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND_BODY
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHeroMorph.h"
template std::pair<EHeroMorphType, CParticleMorphs::CEntry > const* CVectorMap<EHeroMorphType, CParticleMorphs::CEntry, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry> >::UpperBound(EHeroMorphType const&) const;
