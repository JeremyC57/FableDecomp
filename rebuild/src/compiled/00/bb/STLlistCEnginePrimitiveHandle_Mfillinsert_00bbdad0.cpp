// std::list<CEnginePrimitiveHandle>::_M_fill_insert(iterator pos, size_type n, const CEnginePrimitiveHandle& x) -- insert n copies of the handle before pos (each copy adds a reference to the primitive)
// Leaf: ?_M_fill_insert@?$list@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXU?$_List_iterator@VCEnginePrimitiveHandle@@U?$_Nonconst_traits@VCEnginePrimitiveHandle@@@std@@@2@IABVCEnginePrimitiveHandle@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BBDAD0, 79 bytes, thiscall (`this` unused), `ret 0Ch`.
// Identity: called by list<CEnginePrimitiveHandle>::resize 0x00BBDC60 and 0x00BBDC03 (a one-element insert). The node is
//   {next, prev, CEnginePrimitiveHandle {vtable 0x0122F598, counted Data}} = 0x10 bytes. Catalog
//   "AllocateLinkedListNodesWithRefcount" is descriptive.
// Callees: malloc @ 0x00BFEA0E (one node per copy).
// Shape: STLport 4.x `for (; n > 0; --n) insert(pos, x);` with insert(pos, x) and _M_create_node inline: malloc, the
//   null-tested placement copy (only the derived vtable store survives; the counted pointer copy adds a reference), then
//   the four link stores.
#define FABLE_RETAIL_STLP_LIST_FILL_INSERT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"      // the deleting destructor 0x0041C500 with the destructor expanded, as in Fable.exe
namespace {
// Fidelity: scaffolding, not retail (never called). As in the unit of 0x0041BE50: a handle that is built and destroyed makes this object's copies of the handle's inline functions
//   (Clear 0x0041BE70, the deleting destructor 0x0041C500) the ones of Fable.exe.
template <class T> void UseObject() { T object; }
template void UseObject<CEnginePrimitiveHandle>();
}

namespace std {
template void list<CEnginePrimitiveHandle>::_M_fill_insert(iterator, size_t, const CEnginePrimitiveHandle&);

} // namespace std