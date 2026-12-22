// CRetailVector_DefPointer::erase(iterator) -- SGI vector erase of one 4-byte CDefPointer element: copy the tail down, pop the last element, release its def
// Leaf: ?erase@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@QAEPAV?$CDefPointer@$$CBVCThingBaseDef@@@@PAV3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720810, length 71 bytes.
// Callees: SGI `__copy(first, last, result, const random_access_iterator_tag&, long*)` @ 0x0071FA60 (/Gr `__fastcall`: first in
// ecx, last in edx, result on the stack, the empty tag temporary homed in the dead argument slot of `pos`, a null distance
// pointer); CDefPointeeBase vslot 1 Destroy through the inlined release of the popped element.
// Shape: `if (pos + 1 != finish) copy(...)`, `--finish`, then the element destructor (null test, `dec [ecx+4] ; jne`, the
// virtual destroy, the clear) on the new finish; `pos` is returned. The manifest label "CDefClassBase::UnloadResource" is
// propagated; the vector is named by its element shape (0x005E1E60 is the 8-byte-element twin).
// B_SH_TATTOO (2026-12-22): renamed to vector<CDefPointer<const CThingBaseDef> >::erase and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template CDefPointer<const CThingBaseDef>* std::vector<CDefPointer<const CThingBaseDef> >::erase(CDefPointer<const CThingBaseDef>*);
