// 006393d0 std::vector<std::pair<unsigned_int,unsigned_int>>::_M_insert_overflow
// Leaf: ?_M_insert_overflow@?$vector@VCThingMapInfo@CThingMapManager@NThingMap@@V?$allocator@VCThingMapInfo@CThingMapManager@NThingMap@@@std@@@std@@IAEXPAVCThingMapInfo@CThingMapManager@NThingMap@@ABV345@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006393D0.
// Form: as row 0x008D61A0 (the same template function), the types as in row 0x006387C0, shared headers.
// Flags: /Gr
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#define FABLE_RETAIL_C2DBOXI_OVERLAPPING
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHINGMAPMANAGER
#include "rebuild_abi.h"
#include <stdlib.h>
#include "engine/CThingMapManager.h"
struct CThingMapInfoAccess : NThingMap::CThingMapManager { typedef CThingMapInfo T; };        // the nested class is protected
template void std::vector<CThingMapInfoAccess::T, std::allocator<CThingMapInfoAccess::T> >::_M_insert_overflow(CThingMapInfoAccess::T *, CThingMapInfoAccess::T const &, std::__false_type const &, unsigned int, bool);
