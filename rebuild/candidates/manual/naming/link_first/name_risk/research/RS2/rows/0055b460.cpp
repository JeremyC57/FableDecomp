// NUISystem::CClickable::CClickable(long) -- base CHoverable(owner), the three vtables, the click state/flags/action lists zeroed, then GetDataFromDef()
// Leaf: ??0CClickable@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055B460, length 93 bytes.
// Callees: CHoverable::CHoverable(long) @ 0x0055BA20, CClickable::GetDataFromDef @ 0x0055B040 (reads
// the owner's input delay into +0x18c). Vtables 0x0124BD2C / 0x0124BD08 / 0x0124BD00 = NUISystem::CClickable
// (rtti-vtables.tsv). The argument is a pass-through push; all eight members are zeroed from one
// register, the byte members through `al`.
// Retail NUISystem component model (Ego_r.pdb minus 0x30: the retail CHoverable is 0x16c bytes, the
// PDB's 0x19c; engine/CHoverable.h and engine/CObserver.h therefore disagree with the bytes, hence the
// local models (retail names in NUISystem, the bytes' sizes). Three vtables are stored by every constructor in the chain: the primary
// component interface at +0 (135 slots), the CObserver base at +4 (6 slots, then its 12-byte event
// set and the PreventObservation flag -> 0x14 bytes) and a third 4-byte interface base at +0x18.
#define FABLE_RETAIL_CHOVERABLE
#include "engine/NUISystem_CClickable.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
namespace NUISystem {




struct CActionList;                                          // std::list<CCountedPointer<NUISystem::CAction>>



}

NUISystem::CClickable::CClickable(long owner)
    : CHoverable(owner)
    , StateBeforeLeftClicked(0)
    , WasLeftClicked(false)
    , PActionsOnLeftClicked(0)
    , PActionsOnLeftHeld(0)
    , PActionsOnLeftUnclicked(0)
    , StateBeforeRightClicked(0)
    , WasRightClicked(false)
    , PActionsOnRightClicked(0)
{
    GetDataFromDef();
}