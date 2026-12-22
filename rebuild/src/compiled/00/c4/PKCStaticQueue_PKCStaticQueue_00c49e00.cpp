// template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) -- constructor of libpk's fixed-capacity queue, T = CCodaFrame* (vtable 0x012B80C8): store the capacity, allocate the frame-pointer slots with `new T[capacity]` (operator new[] 0x00BFEB22), zero the count and the head index
// Leaf: ??0?$PKCStaticQueue@PAVCCodaFrame@@@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C49E00, 45 bytes (+ int3 padding), __thiscall `ret 4`, returns `this`.
// Identity (sweep1, 2026-10-25): agent439 landed this as the non-template PKCFrameQueue::PKCFrameQueue. Its vtable 0x012B80C8 (Pop 0x00C49F10,
//   Push 0x00C49E30, GetCount 0x00C49B10, IsFull 0x00C49B20; destructor 0x00C49AF0) carries libpk's
//   "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h" asserts in Pop/Push ("Nothing in this queue - you should have checked
//   first!", "This queue is full!"), the same header as chunk 433's PKCStaticQueue (vtable 0x012B2FC8, ctor 0x00C1B340). Four
//   vtables (0x012B2FC8 / 0x012B8024 / 0x012B80C8 / 0x012B8364) over one header and one body shape are the instantiations of
//   one class template: PKCStaticQueue<CCodaFrame*> (descriptive; no PDB covers libpk). Owner: the CCodaFrameStreamer code 0x00C49860.
//   The manifest label is propagated.
// Callee: operator new[] 0x00BFEB22 (declared below; without it VC7.1 calls scalar new 0x00BFEA1A). Shape: the vtable store is
//   scheduled after the size push; one `xor eax,eax` serves both zero stores.
void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22

#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity)
    : m_capacity(capacity),
      m_pSlots(new T[capacity]),
      m_used(0),
      m_writeIndex(0)
{
}

template PKCStaticQueue<CCodaFrame*>::PKCStaticQueue(long);
