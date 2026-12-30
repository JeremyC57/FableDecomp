// CArray::push_back() -- append one default (null) handle slot to the CArray<CHandleBasedMemoryPool::CHandleInfo>: a placement copy at the finish when there is room, else the reallocating insert for one element
// Leaf: ?push_back@?$CArray@VCHandleInfo@CHandleBasedMemoryPool@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A03AF0, length 45 bytes (`ret`, + int3 padding).
// Identity: Ego_r.pdb name set `?push_back@?$CArray@VCHandleInfo@CHandleBasedMemoryPool@@@@QAEXXZ` -- this source emits exactly
// that symbol (the catalog's "Vector_PushBack_Lazy" is a propagated label). CHandleInfo is 4 bytes (one union: the area
// pointer, or the next unused handle index) with a default constructor (`??0CHandleInfo@CHandleBasedMemoryPool@@QAE@XZ`).
// The landed CHandleBasedMemoryPool::InternalAllocateHandle 0x00A03040 inlines the one-argument push_back of the same array.
// Callees: the retail vector's reallocating insert @ 0x00A03900 (_M_insert_overflow).
// Shape: push_back() is `push_back(T())` over the inline one-argument push_back: the default-constructed temporary is the
// zero word at [esp+4] stored before the capacity test; the room path is the null-checked placement copy (folded to the
// constant 0); the full path pushes 1, 1, the 1-byte empty tag temporary (byte 3 of the 8-byte frame) and the value's
// address, with `this` still in ecx.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#include "engine/CHandleBasedMemoryPool.h"

inline CHandleBasedMemoryPool::CHandleInfo::CHandleInfo() : Header(0) { }
template void CArray<CHandleBasedMemoryPool::CHandleInfo>::push_back();
