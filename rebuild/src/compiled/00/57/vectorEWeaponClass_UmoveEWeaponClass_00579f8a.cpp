// std::vector<CTCInventoryExperience::ExperienceSpendInfo>::resize(unsigned int new_size) -- resize with a zeroed element
// Leaf: ?resize@?$vector@UExperienceSpendInfo@CTCInventoryExperience@@V?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00579F8A, 32 bytes, thiscall, `ret 4`; size-optimised TU.
// Name: Ego_r.pdb and FableWin.pdb. Callee: resize(unsigned int, const _Tp&) 0x00579EF5, out of line.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x00579EF5
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#include "engine/CTCInventoryExperience.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CTCInventoryExperience::ExperienceSpendInfo>::resize(unsigned int);
