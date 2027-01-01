// template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) -- constructor of libpk's fixed-capacity queue, T = unsigned long (vtable 0x012B8364): store the capacity, allocate the array of request ids with `new T[capacity]` (scalar operator new 0x00BFEA1A), zero the count and the head index
// Leaf: ??0?$PKCStaticQueue@K@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4BE80, 45 bytes (+ int3 padding), __thiscall `ret 4`, returns `this`.
// Identity (sweep1, 2026-10-25): the first landed text had a class that is no template. Its vtable 0x012B8364 (Pop 0x00C4BEB0,
//   Push 0x00C4BB20, GetCount 0x00C4BC00, IsFull 0x00C4BC10; destructor 0x00C4BB00) carries libpk's
//   "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h" asserts in Pop/Push ("Nothing in this queue - you should have checked
//   first!", "This queue is full!"), the same header as chunk 433's PKCStaticQueue (vtable 0x012B2FC8, ctor 0x00C1B340). Four
//   vtables (0x012B2FC8 / 0x012B8024 / 0x012B80C8 / 0x012B8364) over one header and one body shape are the instantiations of
//   one class template, PKCStaticQueue<T> (descriptive; no PDB covers libpk). T = unsigned long: Pop 0x00C4BEB0 hands the item back in eax, without a hidden pointer, so the item is no structure.
//   Owner: the constructor of PKCBufferedReader 0x00C4B300 (call at 0x00C4B36F, .\PKCBufferedReader.cpp).
//   The manifest label is propagated.
// The object also holds the constructor of the interface PKCQueue<unsigned long> as Fable.exe has it at 0x00C4BE70 (9 bytes, no caller), with the
//   interface's class table 0x012B8374. This function stores only 0x012B8364: VC7.1 drops the store of the interface's table.
// Callee: scalar operator new 0x00BFEA1A (`shl eax,2`): the template's `new T[capacity]` of plain words calls the scalar ??2
//   because this TU, like retail's PKCBufferedReader TU, declares no operator new[] (the destructor 0x00C4BB00 likewise calls scalar
//   delete). Byte twin of the SFileRequest instantiation 0x00C1B340 apart from the record size.
void* __cdecl operator new(unsigned int size);  // 0x00BFEA1A

#define FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR
#include "libpk/PKCStaticQueue.h"

template PKCStaticQueue<unsigned long>::PKCStaticQueue(long);
