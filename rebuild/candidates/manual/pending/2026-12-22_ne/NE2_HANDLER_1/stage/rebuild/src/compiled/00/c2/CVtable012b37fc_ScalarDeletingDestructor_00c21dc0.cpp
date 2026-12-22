// PKCFailedAllocationHandler::`scalar deleting destructor'(unsigned int) -- slot 0 of vftable 0x012B37FC, the pool's default failure handler
// Leaf: ??_GPKCFailedAllocationHandler@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21DC0, length 31 bytes.
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset vftable(0x012B37FC) ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// The class's own destructor is inline and empty and is expanded in place; the derived class's deleting destructor 0x00C22E30 calls its destructor instead.
// Name: descriptive (libpk has no PDB or RTTI), as the landed 0x00C21D90, slot 1 of the same table.
// TU: VC7.1 emits it beside the base class's vftable, in the unit of the constructor 0x00C22060, included below with no code of its own (Option S).
#include "../src/compiled/00/c2/CVtable012b3850_CVtable012b3850_00c22060.cpp"
