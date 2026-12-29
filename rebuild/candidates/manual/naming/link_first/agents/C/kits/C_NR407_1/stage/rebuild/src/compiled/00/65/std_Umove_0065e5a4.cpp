// EVillageTaskType const * std::find<EVillageTaskType const *, EVillageTaskType>(EVillageTaskType const *, EVillageTaskType const *, EVillageTaskType const &)
// Leaf: ??$find@PBW4EVillageTaskType@@W41@@std@@YIPBW4EVillageTaskType@@PBW41@0ABW41@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E5A4.
// Callee: std::__find 0x0065D9EE. Callers: 0x0065B9B5 and 0x0065BA82 in CTCVillage::AddThingToVillage.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_TRIGGERER_RANGE_CALLS_PASS33   // __find 0x0065D9EE is called out of line
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CVillageTaskBase.h"   // EVillageTaskType
#pragma optimize("s", on)
namespace std {
template const EVillageTaskType* __fastcall find(const EVillageTaskType*, const EVillageTaskType*, const EVillageTaskType&);
}
