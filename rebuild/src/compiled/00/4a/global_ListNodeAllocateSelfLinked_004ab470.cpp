// std::_List_base<CThing*, std::allocator<CThing*> >::_List_base(const allocator<CThing*>&) -- makes the header node of an empty list and links it to itself
// Leaf: ??0?$_List_base@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@ABV?$allocator@PAVCThing@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AB470, 32 bytes, `ret 4`; its one call is at 0x004DE6D1 in CTCCreatureItemLevitationBase's constructor 0x004DE6B6. The list's
// destructor stands next to it at 0x004AB490. list(alloc) 0x004AC030 is a second function with the same bytes.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 _list.h.
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CThing;

template std::_List_base<CThing*, std::allocator<CThing*> >::_List_base(const std::allocator<CThing*>&);
