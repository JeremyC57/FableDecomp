// std::allocator<CTCInventoryExperience::ExperienceSpendInfo>::allocate(size_t n, const void*) -- n ? malloc(n * sizeof(T)) : 0 (12-byte element)
// Leaf: ?allocate@?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@QAEPAUExperienceSpendInfo@CTCInventoryExperience@@IPBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00578BDE, 28 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: called by std::vector<CTCInventoryExperience::ExperienceSpendInfo>::_M_insert_overflow 0x00579A4B.
// Form: explicit instantiation on stlport/fable_containers.h, as the landed 0x005C0436.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#include "engine/CTCInventoryExperience.h"
template CTCInventoryExperience::ExperienceSpendInfo* std::allocator<CTCInventoryExperience::ExperienceSpendInfo>::allocate(size_t, const void*);
