// CCountedPointer<CHeroLogBook>::Reset(CHeroLogBook* data) -- drop the current share (destroying the log book on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCHeroLogBook@@@@QAEXPAVCHeroLogBook@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048D8B0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x0048D890.
// Name (NFB9 2026-12-08, run dd2_hlb; was the stand-in CCountedPointer_0048d890::Reset with a local count-block model): Ego_r.pdb 0x00496AA0 and FableWin.pdb
//   0x01AD35D0 ?Reset@?$CCountedPointer@VCHeroLogBook@@@@QAEXPAVCHeroLogBook@@@Z. Retail callers: CPlayer::InitPlayerHeroLogBook 0x0048A1A0 (0x0048A1F0 /
//   0x0048A202, both arms of the new-null test) and the `jmp` 0x0048D920 (FableWin ?reset@ lower-case forwarder shape); the body stores
//   CCountedPointer<CHeroLogBook>::DeleteData 0x0048D890 (Ego_r 0x00496A80 + FableWin 0x01AD5380) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 / 0x00AECCC0 recipe). The DeleteData COMDAT this TU instantiates is 0x0048D890's body
//   (FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL: the destructor 0x0048D7C0 called out of line).
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (Data zeroed before Info, the landed 0x0044AB10 ReleaseData<CHeroLogBook> form): the Reset bytes are the same
//   either way, but the ReleaseData COMDAT this TU also emits is then EQ at 0x0044AB10 (Info-first gives a new NEQ).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CHEROLOGBOOK_DTOR_DECL
#include "engine/CHeroLogBook.h"
#include "engine/CCountedPointer.h"

template void CCountedPointer<CHeroLogBook>::Reset(CHeroLogBook*);
