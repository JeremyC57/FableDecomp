// NPlayerGui::CDrawStatUpdates::CDrawStatUpdates(CPlayerGui& gui, std::vector<CDrawBase*>& drawers) -- register the stat-update drawer with no renown or morality change seen yet, not initialised, and six zeroed previous-stat slots
// Leaf: ??0CDrawStatUpdates@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064E0A1, 57 bytes, thiscall, `ret 8`, /O1 TU.
// Identity (proven): the vptr stored is 0x0125A5F4 (RTTI .?AVCDrawStatUpdates@NPlayerGui@@, slot 0 the landed
//   ClearPrimitivesIfNecessary 0x00644393); Ego_r.pdb ??0CDrawStatUpdates@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector...
// Callees: CDrawBase::CDrawBase(CPlayerGui&, vector<CDrawBase*>&) 0x0064CC65, vector<long>::resize(size_type) 0x004433F0 (out of line).
// Layout: engine/NPlayerGui_CDrawStatUpdates.h (HP17, RHP16-2: Ego_r.pdb order and types on the retail-sized CDrawBase): LastRenownChange
//   +0x28, LastMoralityChange +0x2c, Initialised +0x30, PreviousStats (vector<long>, STLport 0xC) +0x34. CDrawBase opt-ins: the
//   out-of-line ctor (CTOR), retail slot order (VSLOTS: slot 1 is ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ 0x00442760) and no
//   declared destructor (IMPLICIT_DTOR); resize(n) declared only (STLP_VECTOR_RESIZE_ONE_DECL, called out of line).
#pragma optimize("s", on)
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES               // HP17 (RHP16-2): the class from its shared header
#include "engine/NPlayerGui_CDrawStatUpdates.h"

namespace NPlayerGui {

CDrawStatUpdates::CDrawStatUpdates(CPlayerGui& gui, std::vector<CDrawBase*>& drawers)
    : CDrawBase(gui, drawers), LastRenownChange(0), LastMoralityChange(0), Initialised(false)
{
    PreviousStats.resize(6);
}

}