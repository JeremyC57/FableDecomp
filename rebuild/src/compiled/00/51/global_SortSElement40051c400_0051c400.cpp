// std::sort<CThingBuilding**, CIsHouseLargerThan>(first, last, comp) -- sorts pointers to buildings, the larger house first
// Leaf: ??$sort@PAPAVCThingBuilding@@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@0VCIsHouseLargerThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051C400, 112 bytes, `ret 4`.
// Callees: __introsort_loop 0x0051BAF0, __insertion_sort 0x00517500, __unguarded_insertion_sort_aux 0x005154C0. The caller 0x00502E90 binds the name here.
// Shape: STLport 4.6: __introsort_loop to depth 2 * __lg(n), then __final_insertion_sort in line (threshold 16).
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "engine/CIsHouseLargerThan.h"
template void __fastcall std::sort(CThingBuilding**, CThingBuilding**, CIsHouseLargerThan);
