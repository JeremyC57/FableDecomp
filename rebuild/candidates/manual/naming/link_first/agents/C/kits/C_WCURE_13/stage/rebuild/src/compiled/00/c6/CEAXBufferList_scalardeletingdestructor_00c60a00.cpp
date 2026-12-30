// CEAXBufferList::`scalar deleting destructor'(unsigned int flags) -- run ~CEAXBufferList (0x00C60A20, out of line) and, when bit 0 of the flags is set, return the block to the library allocator (CCodaObjectBase::operator delete 0x00C3C370); returns this
// Leaf: ??_GCEAXBufferList@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C60A00, 28 bytes, thiscall `ret 4`: `push esi ; mov esi,ecx ; call ~CEAXBufferList ; test byte ptr
//   [esp+8],1 ; je ; push esi ; call operator delete ; add esp,4 ; mov eax,esi ; pop esi ; ret 4`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 442): slot 0 of the CEAXBufferList vtable 0x012B9338; the destructor it calls is 0x00C60A20.
//   The landed row was a `__fastcall` free-function stand-in named CLandscapeBackgroundPatch_vector_deleting_destructor.
//   agent442 (FINDINGS chunk 442) names the software EAX 4.0 layer: CEAXListener (vtable 0x012B9340, destructor 0x00C60930),
//   its source records CEAXBuffer (vtable 0x012B9344: context +0x14, dirty mask +0x368; CEAXBuffer::Set 0x00C61B40) and the
//   context's source-list nodes CEAXBufferList (vtable 0x012B9338, ctor 0x00C5FF50, 0xc bytes), all on the library root
//   CCodaObjectBase (vtable 0x012B5868, operator new 0x00C3C360 / delete 0x00C3C370). Descriptive names (libpk: no PDB/RTTI).
// Shape: the compiler-generated `??_G` beside the vtable. The constructor 0x00C5FF50 stores the vtable, so its file produces this function and
//   is included below with no code of its own (thin row); the destructor is only declared there (retail calls it).
#include "../src/compiled/00/c5/CEAXBufferList_CEAXBufferList_00c5ff50.cpp"
