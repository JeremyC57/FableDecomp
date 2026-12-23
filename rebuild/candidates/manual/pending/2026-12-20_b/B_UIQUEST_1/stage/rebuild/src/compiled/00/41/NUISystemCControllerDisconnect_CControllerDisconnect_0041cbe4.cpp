// NUISystem::CControllerDisconnect::CControllerDisconnect(long) -- a changing-state UI component with its callback members cleared
// Leaf: ??0CControllerDisconnect@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041CBE4, 45 bytes, `ret 4`; vftables 0x0122FD64 / 0x0122FD3C / 0x0122FD34 (rtti-vtables.tsv).
// Names: Ego_r.pdb / FableWin.pdb ??0CControllerDisconnect@NUISystem@@QAE@J@Z. Callee: CChangingStateComponent(long) 0x0052CC50.
// Unit: the constructor stores the vftables, so this object also emits ??_GCControllerDisconnect@NUISystem@@UAEPAXI@Z (0x0042992B) and the
//   adjustor thunks 0x0042982F (+4) and 0x00429837 (+0x18), as the landed NUISystem::CList constructor 0x0053B63E does. The implicit
//   destructor is ~CChangingStateComponent 0x0052CCF0. Was a row-local class with v00 slots.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCONTROLLERDISCONNECT_OVERRIDES
#pragma optimize("s", on)
#include "engine/NUISystem_CControllerDisconnect.h"
namespace NUISystem {
CControllerDisconnect::CControllerDisconnect(long definition)
    : CChangingStateComponent(definition), m_pPrevExclusiveObserver(0)
{
}
}
