// std::list<CWideString>::insert(iterator position, const CWideString& x) -- STLport 4.6: create the node and link it in front of the position
// Leaf: ?insert@?$list@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE?AU?$_List_iterator@VCWideString@@U?$_Nonconst_traits@VCWideString@@@std@@@2@U32@ABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F891F, thiscall (this is not used), `ret 0Ch`. Callee: _M_create_node 0x005F80A1.
// Name: PDB name.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::list<CWideString>::iterator std::list<CWideString>::insert(std::list<CWideString>::iterator, const CWideString&);
