// std::vector::erase(iterator first, iterator last) -- (vector<CTCInventoryExperience::ExperienceSpendInfo>) STLport range erase: assign the tail [last, finish) down onto first with the out-of-line __copy, destroy the vacated (trivially destructible) tail, finish = the new end; returns first
// Leaf: ?erase@?$vector@UExperienceSpendInfo@CTCInventoryExperience@@V?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@@std@@QAEPAUExperienceSpendInfo@CTCInventoryExperience@@PAU34@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005798A3, 37 bytes, thiscall `ret 8`; frame-pointer size-optimised TU (`push ebp ; mov ebp,esp`, the empty random_access_iterator_tag homed in the dead argument slot `[ebp+0Bh]`).
// Identity (proven): vector<CTCInventoryExperience::ExperienceSpendInfo>::erase; evidence: its only caller is the resize 0x00579EF5 (12-byte stride, `lea eax,[esi+esi*2] ; lea eax,[edi+eax*4]`), reached through 0x00579F8A three times from CTCInventoryExperience::OnCreate (slot 4 of its RTTI vtable) -- Ego_r.pdb's three vector<CTCInventoryExperience::ExperienceSpendInfo> members ExperienceSpendValuesPool / Stats / Ability (12-byte {currentSpend, initialSpend, levelUpSpend}). The catalog's CMusicSetEntry (also 12 bytes) is a propagated label.
// Label: the manifest's "CMusicSetEntry_MoveConstruct" is descriptive / propagated (family H062: six range erases whose element assignment is not trivial to STLport, one per element).
// Callee: std::__copy<CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, int>(first, last, result, const random_access_iterator_tag&, int*) 0x00578C50 (__fastcall, the counted assignment loop).
// Shape: STLport 4.6 `erase(first, last) { pointer i = __copy_ptrs(last, _M_finish, first, _TrivialAss()); _Destroy(i, _M_finish); _M_finish = i;
//   return first; }` -- `__copy_ptrs(..., __false_type)` inline forwarding to the out-of-line `__copy`, the trivial destructor loop empty.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CTCInventoryExperience.h"
template CTCInventoryExperience::ExperienceSpendInfo* std::vector<CTCInventoryExperience::ExperienceSpendInfo>::erase(CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*);
