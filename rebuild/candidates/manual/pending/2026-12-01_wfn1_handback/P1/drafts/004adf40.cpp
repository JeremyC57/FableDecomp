// std::vector<CTestQuest>::push_back(const CTestQuest&) -- placement-copy at the finish pointer when there is room (28-byte elements, copy
//   ctor @ 0x004A89D0), else _M_insert_overflow @ 0x004ADB50 for one element at the end
// Leaf: ?push_back@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@QAEXABVCTestQuest@@@Z
// probe (wfn1 WN1A): STLport vector<CTestQuest>::push_back over engine/CTestQuest.h (header-lane opt-in FABLE_RETAIL_CTESTQUEST_COPYCTOR)
#include "fable_string.h"
#define FABLE_RETAIL_CTESTQUEST_COPYCTOR
#include "engine/CTestQuest.h"
#include "stlport/fable_containers.h"
template<> void std::vector<CTestQuest>::_M_insert_overflow(CTestQuest* pos, const CTestQuest& x, const std::__false_type&, size_type n, bool atend);
template void std::vector<CTestQuest>::push_back(const CTestQuest& x);
