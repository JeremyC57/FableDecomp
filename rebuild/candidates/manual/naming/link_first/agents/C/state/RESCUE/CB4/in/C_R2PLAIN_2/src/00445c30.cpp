// CGamePlayerInterface::GetControlMovementFromGameActionEvent(EGameAction action, const CInputEvent& event, C2DVector& movement) -- walk the input types bound to the game action (the Controls map's equal range) and, for the first one that recognises the event, store its movement vector and return true; false when none does
// Leaf: ?GetControlMovementFromGameActionEvent@CGamePlayerInterface@@QBE_NW4EGameAction@@ABVCInputEvent@@AAVC2DVector@@@Z
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?GetControlMovementFromGameActionEvent@CGamePlayerInterface@@QAE_NJABVCInputEvent@@AAVC2DVector@@@Z respelled to the Ego_r.pdb /
//   FableWin.pdb spelling ?GetControlMovementFromGameActionEvent@CGamePlayerInterface@@QBE_NW4EGameAction@@ABVCInputEvent@@AAVC2DVector@@@Z (const; the global EGameAction from engine/EGameAction.h: R489-3);
//   engine/CGamePlayerInterface.h declares it so. Old spelling bound by this row only (tracker rec). The map lookups keep their table-bound callee spellings (key cast, const_cast of the row-local map: no symbol change).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00445C30, length 122 bytes (+ int3 padding). `ret 0Ch`.
// Callees: CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase> >::UpperBound @ 0x00447CE0 and ::LowerBound @ 0x00447C80 (key by the
// address of the action argument; the LowerBound label names another instantiation of the identical body), the input type's virtual
// slots 3 (+0xc, recognises the event) and 4 (+0x10, the movement, a C2DVector returned through a hidden pointer).
// Layout: engine/CGamePlayerInterface.h (Ego_r.pdb): Controls at +0x7a8 (the retail offset agrees); a map entry is
// {EGameAction, CCountedPointer<const CInputTypeBase>} = 12 bytes, the input type object at +4.
// Shape: the upper bound is taken first (kept in ebx), then the lower bound walks to it; the input type object is a named local per entry (esi, used by
// both virtual calls; going through the entry twice re-reads it); the movement is the implicit two-dword copy of the returned vector.
#define FABLE_RETAIL_ATMOS_MAP_CONST_FIND
#include "engine/CVectorMap.h"
#include "engine/EGameAction.h"
#include "engine/CCountedPointer.h"
#include "engine/CInputTypeBase.h"
#include "engine/EGameAction.h"
#include "engine/CCountedPointer.h"
#include "engine/CInputTypeBase.h"
#include "engine/EGameAction.h"
enum EGameAction;
class CInputTypeBase;
template <> std::pair<EGameAction, CCountedPointer<CInputTypeBase const> > const * CVectorMap<EGameAction, CCountedPointer<CInputTypeBase const>, CKeyPairCompareLess<EGameAction, CCountedPointer<CInputTypeBase const> > >::LowerBound(EGameAction const &) const;   // 0x00447C80
class C2DVector { public:
    float X;
    float Y;
};

class CInputEvent;

class CInputTypeBase { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual bool RecognisesEvent(const CInputEvent& event);         // slot 3 (+0x0c)
    virtual C2DVector GetMovement(const CInputEvent& event);        // slot 4 (+0x10)
};

struct SCountBlock;
struct CCountedPointer_InputType {
    CInputTypeBase* m_pObject;              // +0
    SCountBlock*    m_pCount;               // +4
    CInputTypeBase* operator->() const { return m_pObject; }
};

struct SControlEntry {                      // pair<EGameAction, CCountedPointer<const CInputTypeBase> >
    long                      first;        // +0x00
    CCountedPointer_InputType second;       // +0x04
};

struct CControlsMap {                       // CVectorMap<EGameAction, CCountedPointer<const CInputTypeBase>, ...>
    unsigned char _body[0x14];
    SControlEntry* UpperBound(const long* key);   // 0x00447CE0
};

class CGamePlayerInterface { public:
    unsigned char _pad[0x7a8];
    CControlsMap  Controls;                 // +0x7a8
    bool GetControlMovementFromGameActionEvent(EGameAction action, const CInputEvent& event, C2DVector& movement) const;
};

bool CGamePlayerInterface::GetControlMovementFromGameActionEvent(EGameAction action, const CInputEvent& event, C2DVector& movement) const
{
    CControlsMap& controls = const_cast<CControlsMap&>(Controls);
    SControlEntry* end = controls.UpperBound((const long*)&action);
    for (SControlEntry* it = (SControlEntry*)reinterpret_cast<const CVectorMap<EGameAction, CCountedPointer<CInputTypeBase const>, CKeyPairCompareLess<EGameAction, CCountedPointer<CInputTypeBase const> > >&>(controls).LowerBound(*(EGameAction const*)((const long*)&action)); it != end; ++it) {
        CInputTypeBase* inputType = it->second.m_pObject;
        if (inputType->RecognisesEvent(event)) {
            movement = inputType->GetMovement(event);
            return true;
        }
    }
    return false;
}
