// std::__uninitialized_copy(const CGameMapCell* first, const CGameMapCell* last, CGameMapCell* result, const __false_type&) -- CGameMapCell elements (7-byte POD): block-copy dword + word + byte per element, return the end
// Leaf: ??$__uninitialized_copy@PAVCGameMapCell@@PAV1@@std@@YIPAVCGameMapCell@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B7BB0, length 58 bytes, `ret 8`.
// Callers: 0x006B7CC0 / 0x006B7E20 (this vector's fill-insert and assignment) and 0x006B7F70 / 0x006B8050.
// Form: as row 0x006E1D80 (the same template function), the types as in row 0x006B7AF0, shared headers.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
class CGameMapCell { public: unsigned char AtmosThemes[3],AtmosBlends[2]; signed char SoundTheme; unsigned char Music; void Clear(); };
template CGameMapCell * __fastcall std::__uninitialized_copy<CGameMapCell *, CGameMapCell *>(CGameMapCell *, CGameMapCell *, CGameMapCell *, std::__false_type const &);
