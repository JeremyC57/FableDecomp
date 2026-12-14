// Leaf: ??$_Construct@VCMarkerInfo@CMiniMapDisplay@@V12@@std@@YIXPAVCMarkerInfo@CMiniMapDisplay@@ABV12@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CMINIMAPDISPLAY
#include "engine/CMiniMapDisplay.h"
typedef CMiniMapDisplay::CMarkerInfo Entry;
template void FABLE_FASTCALL std::_Construct(Entry*,const Entry&);
