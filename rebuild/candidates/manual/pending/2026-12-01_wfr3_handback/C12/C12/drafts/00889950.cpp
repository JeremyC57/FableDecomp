// std::__copy<NEnvironmentInternal::CBlendedEnvironmentTheme*, NEnvironmentInternal::CBlendedEnvironmentTheme*, int>(first, last, result,
//   random_access_iterator_tag, int*) -- STLport random-access copy of 500-byte blended themes: the signed element count is computed once,
//   each element is assigned through CBlendedEnvironmentTheme::operator= and the advanced result is returned
// Leaf: ??$__copy@PAVCBlendedEnvironmentTheme@NEnvironmentInternal@@PAV12@H@std@@YIPAVCBlendedEnvironmentTheme@NEnvironmentInternal@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00889950, 73 bytes, `ret 0Ch` (/Gr: first in ecx, last in edx, result, the tag and the
//   distance pointer on the stack).
// Callee: NEnvironmentInternal::CBlendedEnvironmentTheme::operator=(const CBlendedEnvironmentTheme&) @ 0x006B5DF0
//   (Ego_r.pdb / FableWin.pdb ??4CBlendedEnvironmentTheme@NEnvironmentInternal@@QAEAAV01@ABV01@@Z; engine/CBlendedEnvironmentTheme.h
//   FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN).
// Identity: the element is the 500-byte NEnvironmentInternal::CBlendedEnvironmentTheme (the header's static assert; 0x1f4 stride) and the
//   callee its out-of-line assignment; FableWin.pdb holds the Dinkumware copy helpers for this element
//   (??$_Copy_impl@PAVCBlendedEnvironmentTheme@NEnvironmentInternal@@PAV12@@std@@...), so the STLport spelling is the landed random-access
//   __copy<T*, T*, int> explicit-instantiation form (0x0074CA20). wfr3 C12 (2026-12-02): replaces the made-up
//   Copy_CElement500_006b5df0_00889950 stand-in and its row-local 500-byte element model.
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CBlendedEnvironmentTheme.h"

namespace std {
template NEnvironmentInternal::CBlendedEnvironmentTheme* FABLE_FASTCALL
    __copy<NEnvironmentInternal::CBlendedEnvironmentTheme*, NEnvironmentInternal::CBlendedEnvironmentTheme*, int>(
        NEnvironmentInternal::CBlendedEnvironmentTheme*, NEnvironmentInternal::CBlendedEnvironmentTheme*,
        NEnvironmentInternal::CBlendedEnvironmentTheme*, const random_access_iterator_tag&, int*);
}
