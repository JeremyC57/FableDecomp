// template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) -- constructor of libpk's fixed-capacity queue, T = SDecoderMessage (vtable 0x012B8024): store the capacity, build the 0x40-byte message records with `new T[capacity]` (count-prefixed block, each record default-constructed through the `eh vector constructor iterator`), zero the count and the head index
// Leaf: ??0?$PKCStaticQueue@USDecoderMessage@@@@QAE@J@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C48F80, 139 bytes (+ int3 padding), __thiscall `ret 4`, returns `this`, EH-framed.
// Identity (sweep1, 2026-10-25): agent439 landed this as the non-template PKCMessageQueue::PKCMessageQueue. Its vtable 0x012B8024 (Pop 0x00C48E00,
//   Push 0x00C49010, GetCount 0x00C48DE0, IsFull 0x00C48DF0; destructor 0x00C48DB0) carries libpk's
//   "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h" asserts in Pop/Push ("Nothing in this queue - you should have checked
//   first!", "This queue is full!"), the same header as chunk 433's PKCStaticQueue (vtable 0x012B2FC8, ctor 0x00C1B340). Four
//   vtables (0x012B2FC8 / 0x012B8024 / 0x012B80C8 / 0x012B8364) over one header and one body shape are the instantiations of
//   one class template: PKCStaticQueue<SDecoderMessage> (descriptive; no PDB covers libpk). Owner: the decoder worker, constructor 0x00C485E0 (capacity 8; its PKCMailbox member at +0x18 is bound to this queue).
//   The manifest label is propagated.
// Callees: operator new[] 0x00BFEB22 (`capacity * 0x40 + 4`), `eh vector constructor iterator` 0x00F3FB96 (element
//   constructor 0x00C48F30, destructor 0x00C48740 = `add ecx,0x14; jmp 0x00C167C0`). Shape (agent439): the new[] result is homed in
//   the dead `capacity` slot for the EH state-0 cleanup; a null block yields a null array (`xor ebx,ebx`); `/EHsc` for the frame.
void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22
void __cdecl operator delete[](void* block);       // 0x00BFEB1C (the unwind funclet 0x01215A30 frees the array with it)

#define FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#include "libpk/CASyncDecoder.h"

template PKCStaticQueue<SDecoderMessage>::PKCStaticQueue(long);
