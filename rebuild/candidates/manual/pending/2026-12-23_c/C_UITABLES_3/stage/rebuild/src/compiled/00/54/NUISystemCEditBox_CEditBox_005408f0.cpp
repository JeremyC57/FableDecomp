// NUISystem::CEditBox::~CEditBox() -- edit box dtor: stop observing the UI manager, then the member dtors (the two character-filter strings, the text,
//   the escape/enter action lists) and ~CChangingStateComponent.
// Leaf: ??1CEditBox@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005408F0, 137 bytes, tail jump to the base destructor.
// Identity: the vtable stores 0x01246B8C / 0x01246B64 / 0x01246B5C carry RTTI `.?AVCEditBox@NUISystem@@`; rtti_bases: CEditBox : CChangingStateComponent
//   : CComponent (CUIInterface @0, CObserver @4, CActionParam @0x18); Ego_r.pdb has `??1CEditBox@NUISystem@@UAE@XZ`. The catalog label is right.
// Callees: NUISystem::CManager::GetInstance 0x0041E5F2 (static __fastcall, Ego_r.pdb `?GetInstance@CManager@NUISystem@@SIPAV12@XZ`, landed),
//   CObservable::RemoveObserver (virtual slot 5, +0x14: the CObservable virtuals in Ego_r declaration order SetEvent, SetOwnedEvent, AddObserver,
//   AddExclusiveObserver, RemoveExclusiveObserver, RemoveObserver, ... as the landed CObservable rows), ~CWideString 0x0099B510 (x3),
//   std::_List_base<CCountedPointer<NUISystem::CAction> >::clear 0x005356A0 (x2), free 0x00BFEA14 (the lists' header nodes),
//   NUISystem::CChangingStateComponent::~CChangingStateComponent 0x0052CCF0 (tail jump).
// Layout: Retail: the base is 0x30 shorter and each STLport list is 4 bytes: ActionsOnEnter +0x15C, ActionsOnEscape +0x160, Text +0x164 ...
//   ForbiddenCharacters +0x188 (the dtor's offsets).
// Shape: user body `CManager::GetInstance()->RemoveObserver(this);` (the CObserver subobject, this+4, computed before the vtable stores); the members
//   are destroyed in reverse order: the strings out of line, each list through the inline STLport ~_List_base (out-of-line clear, then free the header
//   node under its null test).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NUISystem_CEditBox.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CEditBox::~CEditBox()
{
    CManager::GetInstance()->RemoveObserver(this);
}
}
