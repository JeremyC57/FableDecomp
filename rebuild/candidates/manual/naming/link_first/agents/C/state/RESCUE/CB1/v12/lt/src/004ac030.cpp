// std::list<CThing*>::list(const allocator<CThing*>&) -- STLport 4.6 _list.h: an empty list; the base allocates the header node and links it to itself
// Leaf: ??0?$list@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@QAE@ABV?$allocator@PAVCThing@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AC030, 32 bytes, thiscall, `ret 4`; the constructor of _List_base is expanded.
// Name: best evidence, one source: the caller 0x004A3740 (CWorld::UpdateRegionLoad) binds this address under this spelling and its object holds the same
//   function; no PDB lists this instance (descriptive_names basis one-source:caller-binding).
#include "stlport/fable_containers.h"

class CThing;

template std::list<CThing*>::list(const std::allocator<CThing*>&);
