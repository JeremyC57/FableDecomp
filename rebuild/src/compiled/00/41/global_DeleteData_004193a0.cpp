// boost::scoped_ptr<CPlayerManager>::reset
// Leaf: ?reset@?$scoped_ptr@VCPlayerManager@@@boost@@QAEXPAVCPlayerManager@@@Z
// Name (LF20_SCOPEDPTR_1, one PDB): FableWin.pdb ?reset@?$scoped_ptr@VCPlayerManager@@@boost@@QAEXPAVCPlayerManager@@@Z (0x018AA0A1).
// Placement: the body is byte-identical to the other scoped_ptr resets 0x004193C4 / 0x004193E8 / 0x0041940C, so the instance comes
// from its one caller, 0x0041732A CMainGameComponent::InitPlayerManager, resetting PPlayerManager (+0x1C, Ego_r.pdb
// boost::scoped_ptr<CPlayerManager>), and from FableWin's proc order PlayerManager / GamePlayerInterface / World / DisplayEngine =
// retail 0x004193A0 / 0x004193C4 / 0x004193E8 / 0x0041940C (the middle two landed with these names).
// Was the made-up ?SetData@T@@QAEXPAUObj@@@Z (shared with 0x0041940C). Boost 1.30 reset: `this_type(p).swap(*this)`, the old
// pointer deleted through checked_delete (virtual ~CPlayerManager from CBaseClassNonCopyable: vtable slot 0, flag 1).
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#include "engine/CPlayerManager.h"
#include "boost/scoped_ptr.h"
#pragma optimize("s", on)   // size TU, as HEAD (unaligned entry)

template void boost::scoped_ptr<CPlayerManager>::reset(CPlayerManager*);
