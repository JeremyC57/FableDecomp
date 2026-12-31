// std::_List_base<CCountedPointer<CTCWillLightning::CLightningBeam> >::clear() -- STLport 4.6: destroy and free every node, then link the head to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@V?$allocator@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A3910, 313 bytes.
// Callees: the deleter in the count block, operator delete 0x00BFE9BC, free 0x00BFEA14.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL
#define FABLE_RETAIL_STLP_LIST
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCWillLightning.h"
typedef CCountedPointer<CTCWillLightning::CLightningBeam> TBeam;
template void std::_List_base<TBeam, std::allocator<TBeam> >::clear();
