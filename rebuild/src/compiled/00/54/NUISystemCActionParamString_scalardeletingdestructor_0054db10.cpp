// NUISystem::CActionParamString::`scalar deleting destructor'(unsigned int flags) -- the inline ~CActionParamString: own vftable, the
//   member's destructor, CActionParam's vftable, free when bit 0 is set
// Leaf: ??_GCActionParamString@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054DB10, 45 bytes, thiscall, `ret 4` (/O2 form: `add esp,4` after operator delete).
// Identity: Ego_d (egod_carved_names, one PDB name set) ??_GCActionParamString@NUISystem@@UAEPAXI@Z; RTTI .?AVCActionParamString@NUISystem@@
//   vftable 0x01249520 slot 0 = 0x0054DB10. It stores 0x01249520, runs ~CWideString (0x0099B510) on Value (+8), stores CActionParam's
//   vftable 0x0122F83C and frees through operator delete 0x00BFE9BC. Both PDBs: ~CActionParamString user-declared `public virtual`.
// Was: a row-local CActionParam / CActionParamString model (DEF53: moved onto engine/NUISystem_CActionParamString.h, Q50-2 binding).
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER   // 0x0041C88F: the deleting destructor of the base class is size code
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR
#define FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR
#include "engine/NUISystem_CActionParamString.h"

// VC7.1 emits a class's vftable (and the deleting destructor it references) in a translation unit that constructs the object; this
// helper is that construction, nothing more.
void* MakeOne(CWideString& value)
{
    return new NUISystem::CActionParamString(value);
}
