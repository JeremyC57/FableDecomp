// std::_List_base<CCountedPointer<CTCWillLightning::CLightningBeam> >::clear() -- STLport 4.6 list clear: destroy every counted pointer, free its node, then link the header node to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@V?$allocator@V?$CCountedPointer@VCLightningBeam@CTCWillLightning@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A3910, 89 bytes, thiscall, speed TU.
// Identity: the landed ~CLightningBeam 0x007A0770 binds this name here for its member m_lChildren, and ~CTCWillLightning 0x007A07F0 calls it for m_lbBeams
//   (Ego_r.pdb: both std::list<CCountedPointer<CTCWillLightning::CLightningBeam> >). Was the stand-in CRetailList_CountedPointer::clear with a local CCountedPointer.
// Form: explicit instantiation of the shared stlport/fable_containers.h template over the header class, as the landed 0x0073E6A0.
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCWillLightning.h"
template void std::_List_base<CCountedPointer<CTCWillLightning::CLightningBeam>, std::allocator<CCountedPointer<CTCWillLightning::CLightningBeam> > >::clear();
