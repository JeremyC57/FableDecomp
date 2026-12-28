// std::_Destroy<CSubtitleRenderer::CSetTextInfo>(CSetTextInfo*) -- destroy one element of the subtitle queue
// Leaf: ??$_Destroy@VCSetTextInfo@CSubtitleRenderer@@@std@@YIXPAVCSetTextInfo@CSubtitleRenderer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004404B0, 35 bytes, __fastcall.
// Name: FableWin.pdb and Ego_d.pdb. The destructor with the same bytes is 0x0043E3D0, at the lower address, as in the other pairs of ~T and _Destroy<T>; the function
//    0x00440B40 beside this one destroys a range of the same deque.
// Callee: CWideString::~CWideString 0x0099B510 (four).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#include "fable_string.h"
#include "engine/CSubtitleRenderer.h"
#include "stlport/fable_containers.h"
inline CSubtitleRenderer::CSetTextInfo::~CSetTextInfo() { }
template void __fastcall std::_Destroy<CSubtitleRenderer::CSetTextInfo>(CSubtitleRenderer::CSetTextInfo*);
