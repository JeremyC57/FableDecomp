// Leaf: ??_GCAsyncLoadingMemoryPool@@UAEPAXI@Z
// CAsyncLoadingMemoryPool::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over CHandleBasedMemoryPool::~CHandleBasedMemoryPool, this copy from one translation unit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A14B40, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CAsyncLoadingMemoryPool::`vftable' ; call CHandleBasedMemoryPool::~CHandleBasedMemoryPool ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CAsyncLoadingMemoryPool() {}`: installs this
// class's vtable (0x0129CA6C, rtti-vtables.tsv), runs the base destructor @ 0x00A02DB0 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 9 bodies of this shape.
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CASYNCLOADINGMEMORYPOOL_CTOR
#include "engine/CAsyncLoadingMemoryPool.h"

inline CAsyncLoadingMemoryPool::~CAsyncLoadingMemoryPool()
{
}
namespace {
// The compiler writes the class table and the deleting destructor in it where the destructor is used.
void KillOne(CAsyncLoadingMemoryPool* pool)   // Fidelity: scaffolding, not retail; a use of the destructor, so that the compiler writes it
{
    pool->CAsyncLoadingMemoryPool::~CAsyncLoadingMemoryPool();
}
}
