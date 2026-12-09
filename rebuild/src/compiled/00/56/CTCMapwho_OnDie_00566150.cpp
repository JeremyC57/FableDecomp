// boost::checked_delete<LHNetworkLib::LHHttp2>(LHNetworkLib::LHHttp2* x) -- `delete x`, null-guarded: the out-of-line __fastcall copy of boost::scoped_ptr<LHNetworkLib::LHHttp2>'s deleter
// Leaf: ??$checked_delete@VLHHttp2@LHNetworkLib@@@boost@@YIXPAVLHHttp2@LHNetworkLib@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566150, 23 bytes: `push esi; mov esi,ecx; test esi,esi; je; call 0x008410D0; push esi; call operator delete; add esp,4; pop esi; ret`
//   -- __fastcall (x in ecx). Nothing in retail references it (raw scan: no rel32 call / jmp / jcc and no absolute reference): every
//   scoped_ptr<LHNetworkLib::LHHttp2> destructor / reset expands the delete in place; the COMDAT is a kept, unreferenced copy.
// Names (agent DEF72, 2026-12-09, run chkdel; F-DEF71-1): the self was the generated extern "C" @OnDie@4 over a row-local stand-in (catalog label
//   CTCMapwho::OnDie, propagated). FableWin.pdb ??$checked_delete@VLHHttp2@LHNetworkLib@@@boost@@YIXPAVLHHttp2@LHNetworkLib@@@Z (ONE PDB: Ego_r and Ego_d do not keep it).
//   T from the callee, the landed ~LHHttp2 0x008410D0, and the place: the body sits among the CTCHeroOnlineScoreboard COMDATs (0x00566110 .. 0x00566170),
//   whose PHttp member is boost::scoped_ptr<LHNetworkLib::LHHttp2> in both PDBs. No CCountedPointer<LHHttp2> exists in any PDB.
// Shape: Boost 1.30 checked_delete (`typedef char type_must_be_complete[sizeof(T)]; delete x;`) as a __fastcall template, explicitly instantiated
//   (the form of the landed 0x00668ED0 / 0x004AE810). Bytes unchanged.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_DTOR
#include "rebuild_abi.h"
#include "engine/LHHttp2.h"

namespace boost {
template <class T> void __fastcall checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T)];
    delete x;
}
template void __fastcall checked_delete<LHNetworkLib::LHHttp2>(LHNetworkLib::LHHttp2* x);
}
