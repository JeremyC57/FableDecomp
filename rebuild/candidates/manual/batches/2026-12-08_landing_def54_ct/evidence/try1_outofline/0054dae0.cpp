// NUISystem::CActionParamString::CActionParamString(CWideString&) -- constructor: type tag 4 (UI_ACTION_PARAM_TYPE_STRING) at +4, own
//   vtable, the CWideString value copy-constructed at +8
// Leaf: ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054DAE0, length 35 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z (non-const reference); retail 0x00582ACE
//   calls it (reloc_bindings). It stores vtable 0x01249520 (RTTI .?AVCActionParamString@NUISystem@@) and calls
//   CWideString::CWideString(const CWideString&) @ 0x0099B720 on Value (+8). The vtable store sinks to just before the member constructor call.
// Was: a row-local unscoped CActionParam / CActionParamString model, self ??0CActionParamString@@QAE@ABVCWideString@@@Z (DEF54: moved onto
//   engine/NUISystem_CActionParamString.h, whose default form declares this constructor out of line).
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR   // the inline dtor (both PDBs: ~CActionParamString user-declared public virtual): this TU's
                                                   //   ??_GCActionParamString copy is then retail 0x0054DB10's /O2 body
#include "engine/NUISystem_CActionParamString.h"

NUISystem::CActionParamString::CActionParamString(CWideString& value)
    : CActionParam(UI_ACTION_PARAM_TYPE_STRING)
    , Value(value)
{
}
