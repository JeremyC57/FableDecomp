// CTCQuickAccessMenu::~CTCQuickAccessMenu() -- quick access menu TC dtor: leave the global TC list, delete the menu's UI components and empty the vector, reset the UI manager (observers, action params, previous-selection list, bastard child); then the vector dtor and ~CTCBase
// Leaf: ??1CTCQuickAccessMenu@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00625A20, 203 bytes, tail jump to the base destructor.
// Identity: the vtable store 0x01258B74 carries RTTI `.?AVCTCQuickAccessMenu@@` (CTCQuickAccessMenu : CTCBase); FableWin.pdb
//   names CTCQuickAccessMenu as a V-keyed class and Ego_r.pdb lays it out (Active, Components, Quitting, LastRenderTime,
//   FirstRenderFrame). The catalog label is right.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0, memmove 0x00BFEAE6 (STLport vector::clear through __copy_trivial),
//   NUISystem::CManager::GetInstance 0x0041E5F2 and its virtuals ClearObservers (CObservable slot 6, +0x18),
//   ClearActionParams (slot 29, +0x74, body 0x0041D207) and ClearBastardChild (slot 37, +0x94, body 0x0041DED2), the inlined
//   STLport list clear of NUISystem::CList::GPreviousSelected 0x013B8A98 (nodes freed with free 0x00BFEA14), the vector free
//   (free 0x00BFEA14) and CTCBase::~CTCBase 0x00686830 (tail jump). Each component's virtual scalar deleting destructor
//   (slot 0, flag 1). All of these as in the landed CTCQuestCompletionUI::~CTCQuestCompletionUI 0x005E41E0, whose model this is.
// Layout: engine/CTCQuickAccessMenu.h (Ego_r.pdb, with the retail STLport vector of 0xC bytes): Active +0x0C, Components +0x10,
//   Quitting +0x1C, LastRenderTime +0x20, FirstRenderFrame +0x28.
// Shape: user body `RemoveFromGlobalTCs(); for (i < Components.size()) delete Components[i]; Components.clear();
//   ClearObservers(); ClearActionParams(); CList::GPreviousSelected.clear(); ClearBastardChild();`, then the implicit vector
//   dtor (free of the block) and the base dtor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT                // CList::GetPreviousSelected
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW                 // __copy_trivial 0x00405BA0 is __fastcall and inline
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"

CTCQuickAccessMenu::~CTCQuickAccessMenu()
{
    RemoveFromGlobalTCs();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    NUISystem::CManager::GetInstance()->ClearObservers();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
    NUISystem::CManager::GetInstance()->ClearBastardChild();
}

#ifdef _MSC_VER
#pragma optimize("s", on)                              // the template members that nothing calls here are size-optimised in Fable.exe
#endif
