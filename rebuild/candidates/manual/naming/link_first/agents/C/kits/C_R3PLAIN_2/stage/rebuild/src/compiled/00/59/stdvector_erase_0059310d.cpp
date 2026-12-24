// std::vector::erase(iterator position) -- (vector<CTCInventory::CContextSensitiveItem >) STLport single-element erase: when position is not the last element, assign the tail [position + 1, finish) down onto it through the out-of-line __copy; drop finish by one element (trivial destructor); return position
// Leaf: ?erase@?$vector@VCContextSensitiveItem@CTCInventory@@V?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@@std@@QAEPAVCContextSensitiveItem@CTCInventory@@PAV34@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059310D, 42 bytes (+ int3 padding to 44), thiscall, `ret 4`, returns position.
// Identity (proven): vector<CTCInventory::CContextSensitiveItem >::erase(iterator); evidence: its callers are CTCInventory::RemoveContextSensitivePreferredItem 0x005829CD (landed: the static list 0x013B8B40) and CTCInventory::UpdateContextSensitiveItems 0x00591B7F; 12-byte stride; its __copy 0x0059266B is the landed __copy<CContextSensitiveItem*> over the PDB record CTCInventory::CContextSensitiveItem (class, V in the PDB vector<..> names).
// Label: the manifest's "GetNewTreeNode" is propagated across byte-identical bodies (family H014: seven rows that differ only in
//   the element stride (here 12 bytes: `lea ecx,[edi+Ch]`, `add [esi+4],-Ch`) and the __copy call; retail has
//   no identical-code folding, so each address is one instantiation); this is STLport 4.6 `vector::erase(iterator)`.
// Callees: std::__copy<CTCInventory::CContextSensitiveItem*, CTCInventory::CContextSensitiveItem*, int> @ 0x0059266B (`__fastcall`: position + 1 in ecx, finish in edx; position, the
//   `random_access_iterator_tag` reference -- homed in the dead high byte of the position argument slot -- and
//   `(int*)0` on the stack).
// Body: STLport 4.6 `if (__position + 1 != end()) __copy_ptrs(__position + 1, _M_finish, __position, _TrivialAss());
//   --_M_finish; _Destroy(_M_finish); return __position;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)`; __copy is a same-TU noinline body (retail's sits a few hundred bytes
//   earlier in the same TU).
// Pragma: optimize("s", on) + optimize("y", off) -- a frame-pointer size TU (`push ebp ; mov ebp,esp`).
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <new>
#include "stlport/fable_containers.h"
class CTCInventory {
public:
    class CContextSensitiveItem {                       // 12 bytes (PDB: ThingDefIndex, ButtonIndex, Priority)
    public:
        long ThingDefIndex, ButtonIndex, Priority;
    };
};
typedef CTCInventory::CContextSensitiveItem TElem;
template CTCInventory::CContextSensitiveItem* std::vector<CTCInventory::CContextSensitiveItem>::erase(CTCInventory::CContextSensitiveItem*);
