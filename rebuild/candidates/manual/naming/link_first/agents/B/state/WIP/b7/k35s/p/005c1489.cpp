// std::__copy_backward_ptrs(NInventory::CItem* first, NInventory::CItem* last, NInventory::CItem* result, const __false_type&) -- STLport _algobase.h: the non-trivial case, calls __copy_backward 0x005C135E
// Leaf: ??$__copy_backward_ptrs@PAVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C1489. The element type follows from the callee; the form is that of the landed 0x0048563D, 0x00470E6D and 0x00476497.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s", on)
template NInventory::CItem* __fastcall std::__copy_backward_ptrs<NInventory::CItem*, NInventory::CItem*>(NInventory::CItem*, NInventory::CItem*,
    NInventory::CItem*, const std::__false_type&);
