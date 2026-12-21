// std::_List_base<pair<CWideString, long> >::~_List_base() -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??1?$_List_base@U?$pair@VCWideString@@J@std@@V?$allocator@U?$pair@VCWideString@@J@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D864B, 43 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_LIST_1; best evidence, one source): the retail caller(s) 0x005CE0E6 (CTCInventoryStats::ConstructPersonalityList) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??1list_T_005d864b@std@@QAE@XZ.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)

template std::_List_base<std::pair<CWideString, long>, std::allocator<std::pair<CWideString, long> > >::~_List_base<std::pair<CWideString, long>, std::allocator<std::pair<CWideString, long> > >(void);
