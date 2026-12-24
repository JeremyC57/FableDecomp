// std::vector<CTCInventoryExperience::ExperienceSpendInfo>::resize(unsigned int new_size, const ExperienceSpendInfo& x) -- erase the surplus or insert copies of x
// Leaf: ?resize@?$vector@UExperienceSpendInfo@CTCInventoryExperience@@V?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@@std@@QAEXIABUExperienceSpendInfo@CTCInventoryExperience@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579EF5, 73 bytes, thiscall, `ret 8`; size-optimised TU.
// Callees: erase 0x005798A3, _M_fill_insert 0x00579B3C (both landed under this element type). Caller: the one-argument resize 0x00579F8A.
// Shape: STLport 4.6 resize; the element count is a signed division by 12 (`cdq ; idiv`).
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE    // 0x005798A3
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY    // 0x00579B3C
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#include "engine/CTCInventoryExperience.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CTCInventoryExperience::ExperienceSpendInfo>::resize(unsigned int, const CTCInventoryExperience::ExperienceSpendInfo&);
