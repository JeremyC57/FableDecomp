// std::uninitialized_fill_n(ExperienceSpendInfo*, unsigned int, const ExperienceSpendInfo&) -- STLport 4.6 _uninitialized.h: forward to __uninitialized_fill_n
// Leaf: ??$uninitialized_fill_n@PAUExperienceSpendInfo@CTCInventoryExperience@@IU12@@std@@YIPAUExperienceSpendInfo@CTCInventoryExperience@@PAU12@IABU12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005790FC, __fastcall, `ret 4`; size-optimised unit; nothing in Fable.exe refers to it.
// Identity: its one callee is __uninitialized_fill_n 0x00578C8D, landed for this element.
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCBASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CTCInventoryExperience.h"
#pragma optimize("s", on)
typedef CTCInventoryExperience::ExperienceSpendInfo Value;
template Value* __fastcall std::uninitialized_fill_n(Value*, unsigned int, const Value&);
