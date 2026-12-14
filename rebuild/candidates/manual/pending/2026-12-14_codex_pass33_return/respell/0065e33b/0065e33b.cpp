// Leaf: ??0?$CCountedPointer@VCVillageTaskCarryCrate@@@@QAE@PAVCVillageTaskCarryCrate@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

template CCountedPointer<CVillageTaskCarryCrate>::CCountedPointer(CVillageTaskCarryCrate*);
