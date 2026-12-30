// CParticleMorphs::TransferBinaryIn(CMemoryDataInputStream&) -- read the entry count, resize the expression vector-map with default entries, read the entries as one raw block, re-sort the map if it was marked dirty, then skip the trailing dword
// Leaf: ?TransferBinaryIn@CParticleMorphs@@QAEXAAVCMemoryDataInputStream@@@Z
// Name fix (NF382): was CExpressionSet::TransferBinaryIn (its own body is 0x0086F680). The only retail caller is the landed
//   CPersistContext::Transfer<CParticleMorphs> 0x004E78F2; Ego_r Transfer<CParticleMorphs> calls CParticleMorphs::TransferBinaryIn and
//   FableWin CPersistTraits<CParticleMorphs>::TransferBinaryIn (inline in retail) does too (tc_register.obj in both donors).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081B510, length 406 bytes, `ret 4`.
// Callees: vector<pair<EHeroMorphType, CEntry> >::resize(unsigned int, const pair&) @ 0x0081D980, std::sort @ 0x0081E090
//   (__fastcall: first, last, comparator by value), CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Classes: engine/CTCHeroMorph.h (CParticleMorphs, CEntry with its own constructor) and engine/CMemoryDataInputStream.h; both were local views.
// Shape: the data pointer (begin, or the map itself when it is empty) is taken before the byte count; the trailing dword is read
//   back into the count local (one shared argument slot).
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
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CPARTICLEMORPHS_TRANSFERBINARYIN
#define FABLE_RETAIL_CPARTICLEMORPHS_CENTRY_CTOR_ONE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x0081D980
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CMemoryDataInputStream.h"

void CParticleMorphs::TransferBinaryIn(CMemoryDataInputStream& in)
{
    long count;
    in.Read(&count, 4);
    Morphs.resize(count);
    void* data = Morphs.size() > 0 ? (void*)Morphs.begin() : (void*)&Morphs;
    long bytes = Morphs.size() * sizeof(std::pair<EHeroMorphType, CEntry>);
    if (bytes > 0)
        in.Read(data, bytes);
    Morphs.Update();
    in.Read(&count, 4);
}
