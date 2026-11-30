// std::_List_base<CEnginePrimitive2DText>::clear() -- STLport 4.6 _list.c: destroy and free every node after the sentinel (the element's
// implicit destructor is ~CWideString of Text), then relink the sentinel to itself
// Leaf: ?clear@?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXXZ
// Retail: Fable.exe @ 0x00440770, 56 bytes, plain `ret`; callers 0x00440EC3, 0x004422F3, 0x00443149, 0x00646573, 0x0065424C (every
//   rel32 site in .text; tools/callsites518.py). Catalog label CGuiControlTreePane::SortTreeRecursively is wrong (propagated).
// Identity (NF518, HOLDS line 89 / HP21-4): the landed ~CDraw2DText 0x00443140 and CDraw2DText::ClearPrimitivesIfNecessary 0x00646567 bind
//   this STLport spelling here (table), both through engine/NPlayerGui_CDraw2DText.h's `std::list<CEnginePrimitive2DText> TextPrimitives`
//   (Ego_r CDraw2DText::TextPrimitives is list<CEnginePrimitive2DText>). The element matches the body: Ego_r CEnginePrimitive2DText is
//   0x2C bytes with its only non-trivial member CWideString Text at +0x24 (node +0x2C, ~CWideString 0x0099B510), node 0x34, then
//   free(node) 0x00BFEA14. Compiler-derived STLport spelling (both PDBs are Dinkumware builds: done-equivalent, NF301). Was the stand-in
//   ?clear@?$_List_base@UCListRecordWithWideStringAt24@@@std@@QAEXXZ over a row-local list / record model.
// Form: the explicit instantiation of stlport/fable_containers.h's in-class _List_base::clear (the 0x0042A18F form), /O2 as retail
//   (`lea ecx,[ecx]` loop-head pad, `add esp,4` after free).
#include "engine/CEnginePrimitive2DText.h"
#include "stlport/fable_containers.h"
template void std::_List_base<CEnginePrimitive2DText, std::allocator<CEnginePrimitive2DText> >::clear();
