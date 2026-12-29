// std::_List_base<CCountedPointer<CCompositeSurfaceCache>, std::allocator<CCountedPointer<CCompositeSurfaceCache> > >::clear() -- release every
//   node's counted pointer (count block decrement, DeleteFunc + delete at zero, both words cleared), free the node, re-link the sentinel to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCCompositeSurfaceCache@@@@V?$allocator@V?$CCountedPointer@VCCompositeSurfaceCache@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2EA90, 89 bytes, thiscall.
// Identity (chunk c681 queue row ?clear@?$_List_base@V?$CCountedPointer@VCCompositeSurfaceCache@@@@...): STLport 4.6 _List_base::clear of the
//   CEngineSurfaceCompositionManager cache list (~CEngineSurfaceCompositionManager 0x00B2D1B0 binds it); the element destructor is the
//   engine/CCountedPointer.h ~CCountedPointer (count block at +4, DeleteFunc slot +4 of the block, operator delete).
// Callees: CCPPointerInfo::DeleteFunc (indirect), operator delete 0x00BFE9BC, free 0x00BFEA14 (allocator<_Node>::deallocate).
// Shape: the real STLport 4.6 _list.c clear() text (the landed 0x00510D40 row), explicitly instantiated for the proven element type.
// Naming wave 18: landed as the descriptive CRetailList_CountedPointer::clear() on a local CCountedPointer / SCountBlock model; re-authored on the
//   STLport instantiation over the shared CCountedPointer header (name-only: the bytes are unchanged).
// TU: one unit with 0x00B2EBB0, 0x00B2EC50 (Option S thin rows): caller and function carry the same names, as in one retail
//   object file.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CCompositeSurfaceCache;
typedef CCountedPointer<CCompositeSurfaceCache> Element;
template void std::_List_base<Element, std::allocator<Element> >::clear();
template std::_List_base<Element, std::allocator<Element> >::~_List_base();
template std::list<Element, std::allocator<Element> >::~list();
