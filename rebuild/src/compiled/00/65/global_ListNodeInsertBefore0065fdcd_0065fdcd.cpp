// std::list<CCountedPointer<CVillageTaskCarryCrate> >::insert(iterator, value_type const&) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ?insert@?$list@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@2@U32@ABV?$CCountedPointer@VCVillageTaskCarryCrate@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065FDCD, 37 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_LIST_1; best evidence, one source): the retail caller(s) 0x006605A1 (std::list<CCountedPointer<CVillageTaskCarryCrate> >::push_back) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?ListNode_InsertBefore_0065fdcd@@YGPAPAUInsertNode_0065fdcd@@PAPAU1@PAU1@K@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)

template std::_List_iterator<CCountedPointer<CVillageTaskCarryCrate>, std::_Nonconst_traits<CCountedPointer<CVillageTaskCarryCrate> > > std::list<CCountedPointer<CVillageTaskCarryCrate>, std::allocator<CCountedPointer<CVillageTaskCarryCrate> > >::insert(std::_List_iterator<CCountedPointer<CVillageTaskCarryCrate>, std::_Nonconst_traits<CCountedPointer<CVillageTaskCarryCrate> > >, CCountedPointer<CVillageTaskCarryCrate> const&);
