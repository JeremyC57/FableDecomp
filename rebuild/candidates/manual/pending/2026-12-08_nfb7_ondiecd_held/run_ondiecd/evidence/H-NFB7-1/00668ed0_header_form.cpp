// boost::checked_delete<CThingBodyReorienter>(CThingBodyReorienter* x) -- the scoped_ptr<CThingBodyReorienter> deleter: destroy the body reorienter and free it
// Leaf: ??$checked_delete@VCThingBodyReorienter@@@boost@@YIXPAVCThingBodyReorienter@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00668ED0, 23 bytes (+ int3 padding), `__fastcall` (x in ecx), plain `ret`.
// Name (NFB7 2026-12-08, run ondie; was the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z` with a local CTCMapwho stand-in): FableWin.pdb 0x01DABC70
//   ??$checked_delete@VCThingBodyReorienter@@@boost@@YIXPAVCThingBodyReorienter@@@Z. ONE PDB name set (FableWin; Ego_r keeps no out-of-line
//   copy): used as proven per the owner's 2026-11-30 rule and noted. Support: the body null-tests, calls ~CThingBodyReorienter 0x00863790
//   (Ego_r 0x00832BB0 + FableWin 0x02834080, landed under that spelling) and frees; Ego_r.pdb holds boost::scoped_ptr<CThingBodyReorienter>
//   members (CThingCreatureBase +356, CThingDeadCreature +252) and no CCountedPointer<CThingBodyReorienter> in any PDB name set, so the
//   deleter is boost's, not a CCountedPointer DeleteData. No retail reference (the speed-optimised scoped_ptr owners expand it inline).
// Shape: Boost 1.30 boost/checked_delete.hpp `delete x` (the landed 0x004AE810 / 0x004ADD90 form, /Gr: __fastcall); the destructor is declared
//   out of line through engine/CThingBodyReorienter.h's FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL, then operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#include "engine/CThingBodyReorienter.h"

namespace boost {
template <class T> void __fastcall checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T)];
    delete x;
}
template void __fastcall checked_delete<CThingBodyReorienter>(CThingBodyReorienter* x);
}
