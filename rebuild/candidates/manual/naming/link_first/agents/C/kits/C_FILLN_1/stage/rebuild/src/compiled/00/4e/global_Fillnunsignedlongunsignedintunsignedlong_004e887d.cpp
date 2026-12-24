// std::uninitialized_fill_n<EVillageTaskType*, unsigned int, EVillageTaskType >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAW4EVillageTaskType@@IW41@@std@@YIPAW4EVillageTaskType@@PAW41@IABW41@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E887D, 27 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<EVillageTaskType>::_M_fill_insert 0x004E8772, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#include "stlport/fable_containers.h"
enum EVillageTaskType { };                               // enumerators not needed
template EVillageTaskType* std::uninitialized_fill_n<EVillageTaskType*,unsigned int,EVillageTaskType >(EVillageTaskType*, unsigned int, const EVillageTaskType&);
