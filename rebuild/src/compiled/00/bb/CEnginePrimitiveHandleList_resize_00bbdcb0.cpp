// CEnginePrimitiveHandleList::resize(unsigned long newSize) -- STLport list<CEnginePrimitiveHandle>::resize(n): forwards to resize(n, CEnginePrimitiveHandle()) with a default-constructed handle temporary
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBDCB0, length 134 bytes (+ int3 padding).
// Label correction: the catalog calls this CEnginePrimitiveRenderer::AddPrimitive (propagated from the
// byte-identical shape 0x00B32E90). Its only caller, CEngineInternalPrimitiveParticleGroup::ClearAllChildPrimitives
// (0x00BBD200), calls it with ecx = the group's 4-byte STLport list at +0x48 and an argument of 0, and the callee
// 0x00BBDC60 walks that list to the requested index and then either inserts copies of its second argument or
// erases the tail (0x00BBD6B0): STLport `resize(size_type, const T&)`. So this body is the one-argument
// `resize(size_type __new_size) { resize(__new_size, _Tp()); }` of a list of primitive handles.
// Callees: 0x0099A2D0 CBaseClass::CBaseClass(), 0x00BBDC60 list::resize(size_type, const CEnginePrimitiveHandle&),
// 0x0099A2E0 CBaseClass::~CBaseClass(); the primitive's virtual slots 3 and 1 in the temporary's destructor.
// Leaf: ?resize@CEnginePrimitiveHandleList@@QAEXK@Z
// Shape: identical to 0x00B32E90 -- the handle temporary is an 8-byte frame object built by the inline
// constructor (vtable and null Data stored after the argument pushes) and destroyed by the inline destructor
// (IsUnique -> slot 3, one null-tested release through the DecRef/GetRefCount accessors, one zero store,
// out-of-line base destructor).
// The shared handle in place of a local model with an extra virtual: that model left a two-slot copy of the vftable 0x0122F598 (retail has one slot) here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"
struct SHandleListNode;
struct CEnginePrimitiveHandleList {                 // STLport list<CEnginePrimitiveHandle>: the node pointer only
    SHandleListNode* m_node;
    void resize(unsigned long newSize, const CEnginePrimitiveHandle& value);   // 0x00BBDC60
    void resize(unsigned long newSize);
};

void CEnginePrimitiveHandleList::resize(unsigned long newSize)
{
    resize(newSize, CEnginePrimitiveHandle());
}