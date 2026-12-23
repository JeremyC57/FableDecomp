// NUISystem::COk::COk(long) -- a changing-state UI component with its callback members cleared
// Leaf: ??0COk@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041CB70, 45 bytes, `ret 4`; vftables 0x0122FAF4 / 0x0122FAD0 / 0x0122FAC8 (rtti-vtables.tsv).
// Names: Ego_r.pdb / FableWin.pdb ??0COk@NUISystem@@QAE@J@Z. Callee: CChangingStateComponent(long) 0x0052CC50.
// Unit: the constructor stores the vftables, so this object also emits ??_GCOk@NUISystem@@UAEPAXI@Z (0x0042990F) and the
//   adjustor thunks 0x0042984F (+4) and 0x00429857 (+0x18), as the landed NUISystem::CList constructor 0x0053B63E does. The implicit
//   destructor is ~CChangingStateComponent 0x0052CCF0. Was a row-local class with v00 slots.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_COK_VSLOTS
#define FABLE_RETAIL_COK_OVERRIDES
#pragma optimize("s", on)
#include "engine/NUISystem_COk.h"
namespace NUISystem {
COk::COk(long definition)
    : CChangingStateComponent(definition), OkCallback(0)
{
}
}
