// NUISystem::CActionParamString::CActionParamString(CWideString&) -- constructor: type tag 4 (UI_ACTION_PARAM_TYPE_STRING) at +4, own
//   vtable, the CWideString value copy-constructed at +8
// Leaf: ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054DAE0, length 35 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z (non-const reference); retail 0x00582ACE
//   calls it (reloc_bindings). It stores vtable 0x01249520 (RTTI .?AVCActionParamString@NUISystem@@) and calls
//   CWideString::CWideString(const CWideString&) @ 0x0099B720 on Value (+8). The vtable store sinks to just before the member constructor call.
// Shape: the in-class constructor (FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR, the body engine/NUISystem_CClickable.h's copy has); VC7.1
//   does not inline it at /O2 and emits it as a pick-any COMDAT, as the landed 0x0054DB10 / 0x0055FEC0 / 0x0055B040 objects do (EQ here).
//   An out-of-line (strong) definition would collide with those copies at link (LNK2005, R52-1).
// Was: a row-local unscoped CActionParam / CActionParamString model, self ??0CActionParamString@@QAE@ABVCWideString@@@Z (DEF54: moved onto
//   engine/NUISystem_CActionParamString.h).
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER   // 0x0041C88F: the deleting destructor of the base class is size code
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR   // both PDBs: ~CActionParamString user-declared public virtual; this TU's
                                                   //   ??_GCActionParamString copy is then retail 0x0054DB10's /O2 body
#include "engine/NUISystem_CActionParamString.h"

// The construction that makes VC7.1 emit the constructor (and the class's vftable); not part of the retail body. Its own name keeps it
// apart from the other rows' MakeOne helpers at link.
void* NewActionParamString(CWideString& value)
{
    return new NUISystem::CActionParamString(value);
}
