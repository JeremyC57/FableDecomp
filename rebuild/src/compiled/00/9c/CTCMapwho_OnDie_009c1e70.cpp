// boost::checked_delete<CVsyncCallbackTimer>(CVsyncCallbackTimer* x) -- `delete x`, null-guarded: the out-of-line __fastcall copy of boost::scoped_ptr<CVsyncCallbackTimer>'s deleter
// Leaf: ??$checked_delete@VCVsyncCallbackTimer@@@boost@@YIXPAVCVsyncCallbackTimer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C1E70, 23 bytes: `push esi; mov esi,ecx; test esi,esi; je; call 0x009F7330; push esi; call operator delete; add esp,4; pop esi; ret`
//   -- __fastcall (x in ecx). Nothing in retail references it (raw scan: no rel32 call / jmp / jcc and no absolute reference): every
//   scoped_ptr<CVsyncCallbackTimer> destructor / reset expands the delete in place; the COMDAT is a kept, unreferenced copy.
// Names (agent DEF72, 2026-12-09, run chkdel; F-DEF71-1): the self was the generated extern "C" @OnDie@4 over a row-local stand-in (catalog label
//   CTCMapwho::OnDie, propagated). FableWin.pdb ??$checked_delete@VCVsyncCallbackTimer@@@boost@@YIXPAVCVsyncCallbackTimer@@@Z (ONE PDB: Ego_r and Ego_d do not keep it).
//   T from the callee 0x009F7330, bound ??1CVsyncCallbackTimer@@QAE@XZ by CDisplayManager::~CDisplayManager 0x009C01C0, and the place: the body sits
//   among the CDisplayManager COMDATs, whose VsyncCallbackTimer member is boost::scoped_ptr<CVsyncCallbackTimer>. 0x009F7330 is also bound as
//   ??1CDynamicTextureList@@QAE@XZ (identical bodies folded); FableWin has no checked_delete<CDynamicTextureList> and no counted-pointer deleter for either.
// Shape: Boost 1.30 checked_delete (`typedef char type_must_be_complete[sizeof(T)]; delete x;`) as a __fastcall template, explicitly instantiated
//   (the form of the landed 0x00668ED0 / 0x004AE810). Bytes unchanged.
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_DTOR
#include "engine/CVsyncCallbackTimer.h"

namespace boost {
template <class T> void __fastcall checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T)];
    delete x;
}
template void __fastcall checked_delete<CVsyncCallbackTimer>(CVsyncCallbackTimer* x);
}
