// std::_List_base<CEnginePrimitive2DText>::_List_base(const allocator<CEnginePrimitive2DText>&) -- STLport 4.6 _list.h: clear the
// allocator proxy's node word, allocate the 0x34-byte sentinel node and link it to itself
// Leaf: ??0?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAE@ABV?$allocator@VCEnginePrimitive2DText@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655B4E, thiscall, `ret 4`, size-optimised (`pop ecx` after malloc 0x00BFEA0E, no null test);
//   callers 0x0064DAA8 (the CDraw2DText ctor 0x0064DA8A) and 0x006561BD (an unrowed 0x006561B6 list(const allocator&) wrapper); every
//   rel32 site in .text (tools/callsites518.py).
// Identity (NF518, F517-2): the landed CDraw2DText ctor 0x0064DA8A binds this STLport spelling here (table), building
//   engine/NPlayerGui_CDraw2DText.h's `std::list<CEnginePrimitive2DText> TextPrimitives` (Ego_r CDraw2DText::TextPrimitives); its pick-any
//   copy reads EQ at this address (NF517 K1). The 0x34-byte node is _List_node<CEnginePrimitive2DText> (Ego_r element 0x2C + two links).
//   Compiler-derived STLport spelling (both PDBs are Dinkumware builds: done-equivalent, NF301). Was the stand-in
//   ?std_list_allocate_sentinel_0x34@@YIPAPAXPAPAXPAX1@Z (a made-up __fastcall over a local node model).
// Form: the explicit instantiation of stlport/fable_containers.h's _List_base constructor (default branch), with the old row's /Os pragma.
#pragma optimize("s",on)
#include "engine/CEnginePrimitive2DText.h"
#include "stlport/fable_containers.h"
template std::_List_base<CEnginePrimitive2DText, std::allocator<CEnginePrimitive2DText> >::_List_base(const std::allocator<CEnginePrimitive2DText>&);
