// std::__uninitialized_fill_n(CGameMapCell* first, unsigned int n, const CGameMapCell& x, const __false_type&) -- placement-copy n game-map cells into raw storage, return first + n
// Leaf: ??$__uninitialized_fill_n@PAVCGameMapCell@@IV1@@std@@YIPAVCGameMapCell@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B7C10, 54 bytes, `ret 8`.
// Callers: one site, 0x006B8006 (vector<CGameMapCell>::_M_insert_overflow, the n > 1 branch of 0x006B7F70).
// Types (Ego_r.pdb): CGameMapCell = AtmosThemes uchar[3] +0, AtmosBlends uchar[2] +3, SoundTheme schar +5, Music uchar +6
//   (7 bytes, alignment 1, an empty user default constructor -- so STLport sees a non-POD and takes __false_type).
// Shape: STLport 4.x `__uninitialized_fill_n(first, n, x, const __false_type&)` from a /Gr TU (`__fastcall`: first in
//   ecx -> eax as `cur`, n in edx counted down, &x and the empty tag reference on the stack, `ret 8`): a placement-new
//   null test per cell and the implicit 7-byte copy (dword + word + byte) from x.
// Label correction: the catalog `_Fill_n<unsigned long*,unsigned int,unsigned long>` is propagated; `ret 8` with a tag
//   and the placement null test name the four-argument STLport helper (its `ret 4` front end is 0x006B7CC0).
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
class CGameMapCell { public:
    unsigned char AtmosThemes[3];                            // +0x0
    unsigned char AtmosBlends[2];                            // +0x3
    signed char   SoundTheme;                                // +0x5
    unsigned char Music;                                     // +0x6
};
template CGameMapCell* __fastcall std::__uninitialized_fill_n(CGameMapCell*, unsigned int, const CGameMapCell&, const std::__false_type&);
