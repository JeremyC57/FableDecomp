// template<class T> PKCStaticQueue<T>::~PKCStaticQueue() -- non-virtual destructor of libpk's fixed-capacity queue, T = unsigned long: re-store the queue's vtable 0x012B8364 and free the array of request ids at +0x08 (scalar operator delete 0x00BFE9BC)
// Leaf: ??1?$PKCStaticQueue@K@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4BB00, thiscall.
// Retail bytes:  mov eax,[ecx+8] ; push eax ; mov dword ptr [ecx],offset vftable ; call operator delete ; pop ecx ; ret
// Identity (sweep1, 2026-10-25; FINDINGS chunk 439): vtable 0x012B8364 is the one
//   the landed constructor 0x00C4BE80 installs; its Pop 0x00C4BEB0 and Push 0x00C4BB20 carry libpk's
//   "d:\dev\audio\ver_fable_1.5_b\libpk\PKCStaticQueue.h" asserts ("Nothing in this queue - you should have checked first!",
//   "This queue is full!"), the same file as chunk 433's PKCStaticQueue (vtable 0x012B2FC8, ctor 0x00C1B340, dtor 0x00C1AEA0).
//   Four distinct vtables (0x012B2FC8 / 0x012B8024 / 0x012B80C8 / 0x012B8364) over one header file and one body shape are the
//   instantiations of one class template, so this is PKCStaticQueue<T> (descriptive; no PDB covers libpk).
//   T = unsigned long: Pop 0x00C4BEB0 hands the item back in eax, without a hidden pointer, so the item is no structure.
//   Owner: the PKCBufferedReader (its destructor 0x00C4B270 and the unwind funclets 0x01215DB0 and 0x01215DD8 call this one).
// Callee: scalar operator delete 0x00BFE9BC: the template's `delete[]` of plain words calls the scalar ??3 because this TU, like
//   retail's PKCBufferedReader TU, declares no operator delete[] (its constructor 0x00C4BE80 likewise calls scalar new 0x00BFEA1A).
// Label correction: the landed row was CVtable_012b8364::CVtable_012b8364 (source class CLODMapOwner_012B8364; its `// Leaf: ??1CEngineLandscapeLODMap@` named no symbol).
void __cdecl operator delete(void* block);    // 0x00BFE9BC

#define FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR
#include "libpk/PKCStaticQueue.h"

template PKCStaticQueue<unsigned long>::~PKCStaticQueue();
