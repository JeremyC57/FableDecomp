// std::vector::erase(iterator first, iterator last) -- (vector<CSubtitleRenderer::CEmbeddedHighlight >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy the vacated tail through the out-of-line __destroy_aux, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCEmbeddedHighlight@CSubtitleRenderer@@V?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@@std@@QAEPAVCEmbeddedHighlight@CSubtitleRenderer@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004940AC, 55 bytes (size-optimised TU, frame pointer, odd entry), thiscall, `ret 8`, returns first.
// Identity: std::vector<CSubtitleRenderer::CEmbeddedHighlight >::erase(iterator, iterator) -- proven; evidence: its callers are CSubtitleRenderer::ProcessEmbeddedHighlightTags 0x00491AD2, which erases [begin, end) of the vector at +0xC4 = Ego_r.pdb CSubtitleRenderer::EmbeddedHighlights (vector<CSubtitleRenderer::CEmbeddedHighlight>; the larger STLport deque and the smaller vectors cancel at that offset), and the clear() 0x004941B5; the 0x14-byte element is the PDB CEmbeddedHighlight {CWideString Text; long CharIndex; C2DVector Offset; bool Split} (operator= 0x004936EC: CWideString::operator= 0x0099B7D0, three dwords, one byte; the destroy loop runs ~CWideString at +0); the PDB name sets hold vector<CSubtitleRenderer::CEmbeddedHighlight>::erase
//   Family G072 (seven byte-identical bodies, one COMDAT per T: retail has no ICF). Catalogue label "Std_Vector_Insert_CopyHighlights" is propagated/behavioural.
// Callees: std::__copy<T*, T*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x00493A5A (`__fastcall`: first in
//   ecx, last in edx, result / tag reference / null distance pointer on the stack, `ret 0Ch`; 0x14-byte elements, the element's
//   operator= 0x004936EC); std::__destroy_aux<T*>(first, last, const __false_type&) 0x00440BA0 (`__fastcall`, `ret 4`; the implicit destructor's ~CWideString 0x0099B510 on each element).
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` -- the family G067 body with __copy left out of line: both callees are same-TU noinline
//   `__fastcall` bodies that never touch their tag, so VC7.1 homes both tags in the live `first` slot ([ebp+0Bh]) as retail does.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/C2DVector.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSubtitleRenderer.h"
#pragma optimize("", on)
namespace std {
template <> inline void __fastcall __destroy_aux<CSubtitleRenderer::CEmbeddedHighlight*>(CSubtitleRenderer::CEmbeddedHighlight* first, CSubtitleRenderer::CEmbeddedHighlight* last, const __false_type&)
{
    for(;first!=last;++first) _Destroy(&*first);
}
}
#pragma optimize("s", on)
template std::vector<CSubtitleRenderer::CEmbeddedHighlight>::iterator std::vector<CSubtitleRenderer::CEmbeddedHighlight>::erase(iterator, iterator);
