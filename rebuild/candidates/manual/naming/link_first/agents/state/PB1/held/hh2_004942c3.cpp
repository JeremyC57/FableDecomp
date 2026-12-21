// Leaf: ?push_back@?$vector@VCEmbeddedHighlight@CSubtitleRenderer@@V?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@@std@@QAEXABVCEmbeddedHighlight@CSubtitleRenderer@@@Z
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from
//   ?PushBack_CElement20_00493617_004942c3@CRetailVector_CElement20_00493617@@QAEXABUCElement20_00493617@@@Z to the Ego_r.pdb + FableWin.pdb
//   spelling ?push_back@?$vector@VCEmbeddedHighlight@CSubtitleRenderer@@V?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@@std@@QAEX
//   ABVCEmbeddedHighlight@CSubtitleRenderer@@@Z that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy).
//   The row emits the body from the copy owner 0x00491AD2's own declarations as the explicit instantiation of the member template;
//   comdat_cmp IDENTICAL to 0x00491AD2's copy, grade RELOCATION_MATCH.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CSUBTITLERENDERER_WIDESTRING_EQ_DECL_PASS28
#ifdef _MSC_VER
#endif
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CWIDESTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_STRING_HELPERS
#define FABLE_RETAIL_CFONTBANK_STRINGWIDTH_TEXT
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_GRAPHICTAG
#define FABLE_RETAIL_CWSTRINGPARSER_READUNTIL
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_string.h"
#ifdef _MSC_VER
#endif
namespace std {
#ifdef _MSC_VER
#endif
template<> int __cdecl __char_traits_base<unsigned short,unsigned short>::compare(const unsigned short* left, const unsigned short* right, size_t n)
{
    for (size_t i=0; i<n; ++i)
        if (left[i] != right[i]) return left[i] < right[i] ? -1 : 1;
    return 0;
}
#ifdef _MSC_VER
#endif
}
namespace std {
#ifdef _MSC_VER
#endif
template<> bool __cdecl operator==(const basic_string<unsigned short>& x,const basic_string<unsigned short>& y) {
    return x.size()==y.size() && char_traits<unsigned short>::compare(x.data(),y.data(),x.size())==0;
}
#ifdef _MSC_VER
#endif
}
#ifdef _MSC_VER
#endif
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/C2DExtentsF.h"
#include "engine/C2DExtentsI.h"
#include "engine/CFontBank.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CWStringParser.h"
#include "engine/CPlayerGuiDef.h"
#define FABLE_RETAIL_CSUBTITLERENDERER_PROCESSHIGHLIGHT_PASS28
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#include "engine/CSubtitleRenderer.h"
#include "engine/CPlayerGui.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#ifdef _MSC_VER
#endif
namespace std {
template<> inline vector<CSubtitleRenderer::CEmbeddedHighlight>::~vector()
{
    for (iterator current = this->_M_start, last = this->_M_finish; current != last; ++current)
        _Destroy(&*current);
}
}
#ifdef _MSC_VER
#endif
namespace std {
template<> void vector<CWideString>::push_back(const CWideString&);
}
extern CDisplayManager* GPDisplayManager;
extern double VIRTUAL_SCREEN_HEIGHT;
extern bool g_bLeftAlignText;
float __fastcall GFVXToAX(float x);
long __fastcall GetNumberOfCharactersOfTypeInString(const CWideString& text, unsigned short character);
#pragma optimize("s",on)

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x004942C3 is.
template void std::vector<CSubtitleRenderer::CEmbeddedHighlight, std::allocator<CSubtitleRenderer::CEmbeddedHighlight> >::push_back(CSubtitleRenderer::CEmbeddedHighlight const&);