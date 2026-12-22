// std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::~vector() -- frees the pool's handle table and zeroes the three pointers
// Leaf: ??1?$vector@VCHandleInfo@PKCHandleBasedMemoryPool@@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29CA0, oracle length 42 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+0x4] ; test eax,eax ; je K ; push eax ; call operator delete ; add esp,4 ; K: mov dword ptr [esi+0x4],0 ; mov dword ptr [esi+0x8],0 ; mov dword ptr [esi+0xc],0 ; pop esi ; ret
// Name: descriptive (libpk has no PDB or RTTI): the type of the pool's member at +0x43C. The only reference is the unwind funclet 0x012134AB of the pool's destructor 0x00C287E0.
// TU: VC7.1 emits it in the unit of that destructor, included below with no code of its own (Option S).
#include "../src/compiled/00/c2/unattributed_CStackOwner00c287e0dtor_00c287e0.cpp"
