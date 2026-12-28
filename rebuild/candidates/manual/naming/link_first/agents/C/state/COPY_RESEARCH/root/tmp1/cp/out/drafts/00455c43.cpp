// CEnvironmentThemeDaySetDef::CEnvironmentThemeDaySetDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CEnvironmentThemeDaySetDef vtable, then the empty TimeTheme array
// Leaf: ??0CEnvironmentThemeDaySetDef@@QAE@XZ
// Retail: Fable.exe @ 0x00455C43. Identity: the vtable it stores, 0x0123360C, is RTTI .?AVCEnvironmentThemeDaySetDef@@ :
//   CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CEnvironmentThemeDaySetDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ).
// Model: the shared engine/CEnvironmentThemeDaySetDef.h (hdr overlay opt-in FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF, the retail def
//   class) over engine/CParentDefClassBase.h.
#pragma optimize("s", on)   // retail unit: the size form, as the home rows
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#include "engine/CEnvironmentThemeDaySetDef.h"

CEnvironmentThemeDaySetDef::CEnvironmentThemeDaySetDef()
{
}
