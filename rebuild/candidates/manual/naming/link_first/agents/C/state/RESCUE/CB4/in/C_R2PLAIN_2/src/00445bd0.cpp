// CGamePlayerInterface::IsEventGameAction(EGameAction action, const CInputEvent& event) const -- does any input bound to the action recognise the event
// Leaf: ?IsEventGameAction@CGamePlayerInterface@@QBE_NW4EGameAction@@ABVCInputEvent@@@Z
// (Ego_r.pdb / FableWin.pdb: the engine/CGamePlayerInterface.h FABLE_RETAIL_CGAMEPLAYERINTERFACE_GAMEACTIONQUERIES declaration, as the
// landed forwarder 0x00687CF0 binds it; EGameAction from engine/EGameAction.h (R489-3). NF551 moved the body off the
// CGamePlayerInterface_Methods carrier onto the header class; the carrier's Controls view is a file-local static helper.)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00445BD0, 84 bytes, `ret 8`; reached by a tail jmp from 0x00687CF3; Ego_r.pdb
// ?IsEventGameAction@CGamePlayerInterface@@QBE_NW4EGameAction@@ABVCInputEvent@@@Z.
// Body: over the Controls multimap range for the action -- end = Controls.UpperBound(action) (0x00447CE0), then from
// Controls.LowerBound(action) (0x00447C80): if entry.second->IsEventOfThisType(event) (virtual slot 3, +0xc) return true;
// return false.
// Layout: engine/CGamePlayerInterface.h Controls +0x7a8 (CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> >,
// opaque there); entries are 12 bytes {key, Data, Info}.
// Shape: /O2 (16-aligned entry); the upper bound fetched first as a named end, then the loop from the lower bound.
#define FABLE_RETAIL_ATMOS_MAP_CONST_FIND
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_GAMEACTIONQUERIES
#include "engine/EGameAction.h"
#include "engine/CGamePlayerInterface.h"
class CInputEvent;
class CInputTypeBase {
public:
    virtual ~CInputTypeBase();
    virtual void _slot01() const;
    virtual void _slot02() const;
    virtual bool IsEventOfThisType(const CInputEvent& event) const;   // slot 3 (+0xc)
};
#include "engine/CCountedPointer.h"
enum EGameAction;
class CInputTypeBase;
template <> std::pair<EGameAction, CCountedPointer<CInputTypeBase const> > const * CVectorMap<EGameAction, CCountedPointer<CInputTypeBase const>, CKeyPairCompareLess<EGameAction, CCountedPointer<CInputTypeBase const> > >::LowerBound(EGameAction const &) const;   // 0x00447C80
struct CControlsEntry {                                  // std::pair<EGameAction, CCountedPointer<const CInputTypeBase> >
    EGameAction                             first;
    CCountedPointer<const CInputTypeBase>   second;
};
class CControlsMap {                                     // CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase>, ...>
public:
    CControlsEntry* First;
    CControlsEntry* Last;
    CControlsEntry* EndOfStorage;
    const CControlsEntry* UpperBound(const EGameAction& key) const;   // 0x00447CE0
};
static inline const CControlsMap& GetControls(const CGamePlayerInterface* gpi) { return *reinterpret_cast<const CControlsMap*>(gpi->Controls); }
bool CGamePlayerInterface::IsEventGameAction(EGameAction action, const CInputEvent& event) const
{
    const CControlsEntry* end = GetControls(this).UpperBound(action);
    for (const CControlsEntry* it = (const CControlsEntry*)reinterpret_cast<const CVectorMap<EGameAction, CCountedPointer<CInputTypeBase const>, CKeyPairCompareLess<EGameAction, CCountedPointer<CInputTypeBase const> > >&>(GetControls(this)).LowerBound((EGameAction const &)(action)); it != end; ++it)
    {
        if (it->second->IsEventOfThisType(event))
            return true;
    }
    return false;
}
