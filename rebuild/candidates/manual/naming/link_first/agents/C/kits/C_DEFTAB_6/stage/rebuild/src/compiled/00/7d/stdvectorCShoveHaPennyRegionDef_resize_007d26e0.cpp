// std::vector<CShoveHaPennyRegionDef>::resize(unsigned int newSize) -- STLport one-argument resize: resize(newSize, value_type()) with a default shove-ha'penny region def built and destroyed in the frame
// Leaf: ?resize@?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D26E0, length 83 bytes (+ int3 padding), `ret 4`. Caller: 0x007D2801 in
// the persist helper 0x007D2740 (manifest "CPersistContext::TransferVectorOfSubComponents<CEngineLocalDetailObjectDef>"). The
// frame element's vtable 0x0124383C is CShoveHaPennyRegionDef (rtti-vtables.tsv) and Ego_r.pdb CShoveHaPennyRegionDef is
// 0x30 bytes (Start +0x28, Score +0x2c) -- the 0x30-byte frame slot. The manifest label
// (_Dest_val<allocator<pair<CCharString,CScriptInfo>>>) is propagated and wrong.
// Callees: CResource::CResource @ 0x009FBEC0, resize(unsigned int, const CShoveHaPennyRegionDef&) @ 0x007D2670 (manifest
// "vector<CVectorMap<...>>::resize", propagated), CResource::~CResource @ 0x009FC550.
// Layout: the landed CDefClassBase ctor 0x0042D9E0's chain -- CResource (0x1c, out-of-line ctor/dtor) <- CDefPointeeBase
// (vtable 0x01230BA0) <- CDefClassBase (vtable 0x01230BCC: PDefManager +0x1c, GlobalIndex +0x20, three status bits +0x24)
// <- CShoveHaPennyRegionDef.
// Shape: the landed resize(n) form; the def's inline constructors fold to CResource(), PDefManager = 0, the three bits
// cleared through dl and the final vtable store (scheduled among the argument pushes); its generated destructors keep only
// CDefPointeeBase's inline user destructor's vtable store before the out-of-line ~CResource.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#include "fable_compiler.h"
#include "engine/CShoveHaPennyRegionDef.h"

#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail. Never called. VC7.1 writes the deleting destructor with the setting of the first function that uses the class table;
// the one of Fable.exe is written for size.
CShoveHaPennyRegionDef* FirstUse(const CShoveHaPennyRegionDef& other) { return new CShoveHaPennyRegionDef(other); }
}
#pragma optimize("", on)

namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:                            // STLport vector: start/finish/end
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    void resize(unsigned int newSize, const T& value);       // 0x007D2670 for T = CShoveHaPennyRegionDef
    void resize(unsigned int newSize) { resize(newSize, T()); }
};
}

template class std::vector<CShoveHaPennyRegionDef>;
