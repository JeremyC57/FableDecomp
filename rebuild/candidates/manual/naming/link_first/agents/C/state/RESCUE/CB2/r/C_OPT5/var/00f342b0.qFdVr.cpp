//@ /O2 /Oy /W3
// CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Resize(long count) -- `TransVector->resize(count)`: build a default CFireHeartPatternDef, hand it to the out-of-line vector resize(n, x), destroy it
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F342B0, 114 bytes (+ int3 padding), __fastcall `ret 4`; slot 1 of the no-RTTI
//   vtable 0x01301C40 (slots Size 0x00F33D00, Resize, AreDefaultValsApplied 0x00F33D20, SetDefaultValsApplied 0x00F33D40,
//   Transfer 0x00F33D70 -- all landed). Catalog "CRandomAppearanceMorph_TextureMorphs_Init" and the manifest's
//   vector<CVectorMap<..CTextureMorph..>>::resize label on 0x00F33DE0 are propagated: the 0x34 stride and the
//   vector<CFireHeartPatternDef>::erase 0x00F33E50 it calls make 0x00F33DE0 vector<CFireHeartPatternDef>::resize(n, x).
// Callees: CDefClassBase::CDefClassBase @ 0x0042D9E0 (landed), _STLP_alloc_proxy<bool*, bool, allocator<bool> >(const
//   allocator<bool>&, bool*) @ 0x0045036F (out of line, `mov [this],p ; ret 8`), vector<CFireHeartPatternDef>::resize(n,
//   const T&) @ 0x00F33DE0, free @ 0x00BFEA14 (the temporary's PadActive storage), CResource::~CResource @ 0x009FC550.
// Layout: the temporary is the 0x34-byte CFireHeartPatternDef (vtable 0x012CCC50): CDefClassBase 0x25 bytes byte-packed
//   (landed 0x0042D9E0 model: CResource <- CDefPointeeBase <- CDefClassBase) and PadActive, the retail 12-byte
//   vector<bool> (byte storage, landed CPlayerInventoryDef::operator= 0x00462E2D), at +0x28; the allocator temporary is
//   the byte at the top of the frame's first word (`lea eax,[esp+0Bh]`).
// Shape: STLport 4.6 `resize(n) { resize(n, _Tp()); }`, `__forceinline` (plain inline, VC7.1 keeps it out of line and
//   Resize becomes a `jmp`); the temporary's implicit default constructor calls the
//   out-of-line CDefClassBase(), stores its vtable and zeroes _M_start/_M_finish around the proxy call; its implicit
//   destructor frees the vector storage and runs the inline user ~CDefPointeeBase() { } (vtable 0x01230BA0 store, then
//   ~CResource) -- the implicit destructors of CDefClassBase/CFireHeartPatternDef store no vtable.
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CFireHeartPatternDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
template <> _STLP_alloc_proxy<bool*, bool, allocator<bool> >::_STLP_alloc_proxy(const allocator<bool>&, bool*);   // 0x0045036F
// Inline-budget, FITTED: the body of ~_Vector_base with allocator::deallocate written in place (same test, same call, same bytes). With the
// two-step body of stlport/fable_containers.h VC7.1 calls ~CFireHeartPatternDef here; Fable.exe expands it.
template <> inline _Vector_base<bool, allocator<bool> >::~_Vector_base() { if (_M_start != 0) free(_M_start); }
}

// Inline-budget: the constructor of the class record (both PDBs), forced; Fable.exe expands it down to the constructor of the allocator proxy.
FABLE_FORCEINLINE CFireHeartPatternDef::CFireHeartPatternDef() { }

namespace std { template<> FABLE_FORCEINLINE void vector<CFireHeartPatternDef>::resize(size_t n) { resize(n, CFireHeartPatternDef()); } }
template <> inline void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Resize(long size)
{
    std::vector<CFireHeartPatternDef>* vector = TransVector;
    vector->resize(size);
}

namespace {
// Fidelity: scaffolding, not retail. Never called: makes this object write the wrapper's class table and with it the function above as the pick-any copy.
void* ReferenceConstructor(std::vector<CFireHeartPatternDef>& value) { return new CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>(value); }
}
