// std::__destroy_aux over a deque of subtitle requests -- destroys [first, last), four wide strings an element
// Leaf: ??$__destroy_aux@U?$_Deque_iterator@VCSetTextInfo@CSubtitleRenderer@@U?$_Nonconst_traits@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@@std@@YIXU?$_Deque_iterator@VCSetTextInfo@CSubtitleRenderer@@U?$_Nonconst_traits@VCSetTextInfo@CSubtitleRenderer@@@std@@@0@0ABU__false_type@0@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x00440B40, 82 bytes.
// Callee: CWideString::~CWideString 0x0099B510.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_deque.h"
#include "engine/CSubtitleRenderer.h"

typedef std::_Deque_iterator<CSubtitleRenderer::CSetTextInfo, std::_Nonconst_traits<CSubtitleRenderer::CSetTextInfo> > RequestIterator;
template void FABLE_FASTCALL std::__destroy_aux<RequestIterator>(RequestIterator, RequestIterator, const std::__false_type&);
