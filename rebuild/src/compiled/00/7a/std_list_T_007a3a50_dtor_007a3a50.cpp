// std::_List_base<CCountedPointer<CTCWillLightning::CLightningBeam> >::~_List_base() -- STLport 4.6: clear the nodes, then free the head node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@V?$allocator@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007A3A50, 271 bytes.
// Name: FableWin.pdb has the destructor of this list; of the two equal bodies 0x007A3A50 and 0x007A3C80 the one of _List_base stands first, as in
//   all 44 landed pairs of the two destructors.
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
extern template void std::_List_base<TBeam, std::allocator<TBeam> >::clear();   // 0x007A3910, called
template std::_List_base<TBeam, std::allocator<TBeam> >::~_List_base();
