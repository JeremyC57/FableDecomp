#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"
class CTestQuestNameCompare {
public:
    bool operator()(const CTestQuest& lhs, const CTestQuest& rhs) const;   // 0x006238A0
};
template const CTestQuest& __fastcall std::__median(const CTestQuest&, const CTestQuest&, const CTestQuest&, CTestQuestNameCompare);
