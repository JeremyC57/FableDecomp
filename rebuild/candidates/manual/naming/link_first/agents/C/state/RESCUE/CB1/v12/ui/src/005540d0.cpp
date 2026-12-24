// NUISystem::CTable::`scalar deleting destructor'(unsigned int flags) -- run ~CTable, free the control when bit 0 is set
// Leaf: ??_GCTable@NUISystem@@UAEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005540D0, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CTable's primary vtable 0x0124A224 (rtti-vtables.tsv, RTTI .?AVCTable@NUISystem@@); it calls
//   ~CTable 0x00550D50 (FableWin.pdb ??1CTable@NUISystem@@UAE@XZ) and operator delete 0x00BFE9BC; the adjustor thunks 0x00553FD0 (+4)
//   and 0x00553FE0 (+0x18) jump to it. VC7.1 emits the function as ??_G and the vtable / thunk entry ??_ECTable@NUISystem@@UAEPAXI@Z
//   (FableWin.pdb's slot-0 name) as a weak alias of it (objdump -t: scl 105; no array new in the TU).
// Was: the free stand-in CTable_scalar_deleting_destructor (struct CTable model, rebuild/src/compiled/00/55/
//   NUISystemCTable_scalardeletingdestructor_005540d0.cpp).
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the ??_G is this row.
// Header: engine/NUISystem_CTable.h.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTABLE_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CTable.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x005517E0) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CTable::CTable(long def)
    : CChangingStateComponent(def)
    , PHorizontalSeparations(0)
    , PVerticalSeparations(0)
{
    GetDataFromDef();
}

namespace {
CTable* MakeOne(long def)
{
    return new CTable(def);
}
}
}
