// CBankFileAsyncData::FreeBuffer() -- give the pool handle back and forget the buffer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5410, oracle length 47 bytes.
// Leaf: ?FreeBuffer@CBankFileAsyncData@@AAEXXZ
// Callees: CMovableResourceMemoryPool::FreeResource @ 0x00A62ED0 (Ego_r.pdb ?FreeResource@CMovableResourceMemoryPool@@QAEXJ@Z).
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+1Ch] ; test ecx,ecx ; je E ; mov eax,[esi+20h] ; cmp eax,-1 ; je E ; push eax ; call Free ;
//                mov dword ptr [esi+20h],-1 ; mov dword ptr [esi+0Ch],0 ; mov dword ptr [esi+8],0 ; E: pop esi ; ret
// No lock here: with a pool and a live handle the handle is freed (the pool pointer is the call's `this`, loaded straight into ecx), then
// the handle, the read buffer and the data pointer are reset.
// Name (NF493, PROVEN): ?FreeBuffer@CBankFileAsyncData@@AAEXXZ, private in both PDB sets (NF492 NAME_FIXES: extent / bracket IN
//   lib_bank_file_async, size 47 = 47). Was ?FreeBuffer@CBankFileAsyncData@@QAEXXZ on a local model.
// Header port (HP3, 2026-11-29; R493-1): the body is engine/CBankFileAsyncData.h's FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER_BODY
//   (MemoryPool +0x1C, MemoryHandle +0x20, Buffer +0x0C, Data +0x08), the same text 0x009D5BF0 expands. That row emits it as a
//   pick-any COMDAT, so this object emits it pick-any too instead of a strong definition (GOTCHAS nf86 / nf88).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_FREERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER
#define FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER_BODY
#include "engine/CBankFileAsyncData.h"
namespace {
// Fidelity: scaffolding, not retail: FreeBuffer is private, so its address is the template argument of an explicit instantiation
//   (names in an explicit instantiation are not access-checked); the instance's member returns it, so this object emits the header's
//   inline body as a pick-any COMDAT (the HP1 0x008D5790 form). Internal to this TU (anonymous namespace); never called.
typedef void (CBankFileAsyncData::* TFreeBuffer)();
template <TFreeBuffer P> struct TFreeBufferRef { static TFreeBuffer Get() { return P; } };
template struct TFreeBufferRef<&CBankFileAsyncData::FreeBuffer>;
}
