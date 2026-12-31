// std::_Deque_base<CSubtitleRenderer::CSetTextInfo>::_M_create_nodes(CSetTextInfo** first, CSetTextInfo** last) -- a new block for every entry of the node map in the range
// Leaf: ?_M_create_nodes@?$_Deque_base@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@IAEXPAPAVCSetTextInfo@CSubtitleRenderer@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049369B.
// Name: the STLport 4.6 form of this body on its real element type (no PDB name set lists the instance); the same template function as row 0x00654E46.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#include "fable_string.h"
#include "stlport/fable_deque.h"
#include "engine/CSubtitleRenderer.h"
#pragma optimize("s", on)
template void std::_Deque_base<CSubtitleRenderer::CSetTextInfo, std::allocator<CSubtitleRenderer::CSetTextInfo> >::_M_create_nodes(CSubtitleRenderer::CSetTextInfo **, CSubtitleRenderer::CSetTextInfo **);
