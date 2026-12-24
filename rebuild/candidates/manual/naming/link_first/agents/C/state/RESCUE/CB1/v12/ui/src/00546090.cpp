// NUISystem::CSpellContainer::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x005460A0
// Leaf: ??_ECSpellContainer@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00546090, 8 bytes: `sub ecx,18h ; jmp 0x005460A0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CSpellContainer's CActionParam vtable 0x01247840 at +0x18 (rtti-vtables.tsv, RTTI .?AVCSpellContainer@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x005460A0 is slot 0 of the primary vtable 0x0124786C, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the thunk is this row.
// Callees: ??_GCSpellContainer@NUISystem@@UAEPAXI@Z 0x005460A0 (bound as its ??_E alias).
// Header: engine/NUISystem_CSpellContainer.h.
// Twin: 0x00546080 is the other adjustor thunk of the same vtable set (same TU).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPELLCONTAINER_MEMBERS
#define FABLE_RETAIL_CSPELLCONTAINER_OVERRIDES
#include "fable_compiler.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CSpellContainer.h"
namespace NUISystem {
inline void CSpellContainer::GetDataFromDef()
{
    CDefPointer<const CUIDef> def = LoadAndReturnDef();
    PositionOffset = def->PositionOffset;
}

// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x00545720) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CSpellContainer::CSpellContainer(long def)
    : CChangingStateComponent(def)
{
    GetDataFromDef();
}

namespace {
CSpellContainer* MakeOne(long def)
{
    return new CSpellContainer(def);
}
}
}
