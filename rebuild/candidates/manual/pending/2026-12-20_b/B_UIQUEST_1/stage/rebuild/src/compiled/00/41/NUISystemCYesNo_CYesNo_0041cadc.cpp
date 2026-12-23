// NUISystem::CYesNo::CYesNo(long) -- a changing-state UI component with its callback members cleared
// Leaf: ??0CYesNo@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041CADC, 52 bytes, `ret 4`; vftables 0x0122F884 / 0x0122F85C / 0x0122F854 (rtti-vtables.tsv).
// Names: Ego_r.pdb / FableWin.pdb ??0CYesNo@NUISystem@@QAE@J@Z. Callee: CChangingStateComponent(long) 0x0052CC50.
// Unit: the constructor stores the vftables, so this object also emits ??_GCYesNo@NUISystem@@UAEPAXI@Z (0x004298F3) and the
//   adjustor thunks 0x0042983F (+4) and 0x00429847 (+0x18), as the landed NUISystem::CList constructor 0x0053B63E does. The implicit
//   destructor is ~CChangingStateComponent 0x0052CCF0. Was a row-local class with v00 slots.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CYESNO
#define FABLE_RETAIL_CYESNO_CALLBACKS
#define FABLE_RETAIL_CYESNO_CTOR
#define FABLE_RETAIL_CYESNO_OVERRIDES
#pragma optimize("s", on)
#include "engine/NUISystem_CYesNo.h"
namespace NUISystem {
CYesNo::CYesNo(long definition)
    : CChangingStateComponent(definition), YesCallback(0), NoCallback(0)
{
}
}
