// boost::scoped_ptr<CDisplayEngine>::reset
// Leaf: ?reset@?$scoped_ptr@VCDisplayEngine@@@boost@@QAEXPAVCDisplayEngine@@@Z
// Name (LF20_SCOPEDPTR_1, one PDB): FableWin.pdb ?reset@?$scoped_ptr@VCDisplayEngine@@@boost@@QAEXPAVCDisplayEngine@@@Z (0x018AA30C).
// Placement: the body is byte-identical to the other scoped_ptr resets 0x004193A0 / 0x004193C4 / 0x004193E8, so the instance comes
// from its one caller, 0x00417418 CMainGameComponent::InitDisplayEngine, resetting PDisplayEngine (+0x28, Ego_r.pdb
// boost::scoped_ptr<CDisplayEngine>), and from FableWin's proc order PlayerManager / GamePlayerInterface / World / DisplayEngine =
// retail 0x004193A0 / 0x004193C4 / 0x004193E8 / 0x0041940C.
// Was the made-up ?SetData@T@@QAEXPAUObj@@@Z (shared with 0x004193A0). Boost 1.30 reset: `this_type(p).swap(*this)`, the old
// pointer deleted through checked_delete (virtual ~CDisplayEngine from CBaseClass: vtable slot 0, flag 1).
#define FABLE_RETAIL_CDISPLAYENGINE_INITENGINE_PASS27
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#include "engine/CDisplayEngine.h"
#include "boost/scoped_ptr.h"
#pragma optimize("s", on)   // size TU, as HEAD (unaligned entry)

template void boost::scoped_ptr<CDisplayEngine>::reset(CDisplayEngine*);
