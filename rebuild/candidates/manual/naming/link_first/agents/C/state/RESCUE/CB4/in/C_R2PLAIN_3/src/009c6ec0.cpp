// std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo> >::~_List_base() -- STLport 4.6 _list.h: clear the nodes (out-of-line _List_base::clear @ 0x009C6CC0) then free the sentinel node
// Leaf: ??1?$_List_base@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@std@@@std@@QAE@XZ
// Identity: it calls 0x009C6CC0, the clear() of this list. The twin 0x009C7020 has the same body: the lower one is ~_List_base, the higher one ~list, as in 0x00442330 / 0x00443290.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C6EC0, 25 bytes.

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CFileInstaller.h"
#include "stlport/fable_containers.h"
template std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo>, std::allocator<CCountedPointer<const CFileInstaller::CFileInfo> > >::~_List_base();
