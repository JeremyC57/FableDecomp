// CRenderManagerCore::`scalar deleting destructor'(unsigned int flags) -- store the core's vtable, shut the system font down if it was initialised, destroy the font and the render-state-manager base, free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0B590, length 71 bytes.
// Leaf: ??_GCRenderManagerCore@@UAEPAXI@Z
// Retail bytes:  push esi ; mov esi,ecx ; push edi ; lea edi,[esi+3A4Ch] ; mov ecx,edi ; mov dword ptr [esi],offset CRenderManagerCore::`vftable' ;
//                call IsValid ; test al,al ; je K ; mov ecx,edi ; call Uninitialise ; K: mov ecx,edi ; call ~CInitBaseClass ;
//                mov ecx,esi ; call ~CRenderStateManager ; test byte ptr [esp+0Ch],1 ; je D ; push esi ; call operator delete ;
//                add esp,4 ; D: pop edi ; mov eax,esi ; pop esi ; ret 4
// Vtable 0x0129C9A4 is CRenderManagerCore (rtti-vtables.tsv, slot 0 = this function). Callees: CInitBaseClass::IsValid
// @ 0x0099A330 / CSystemFont::Uninitialise @ 0x00A6C120 (the landed CRenderManagerCore::Uninit 0x00A0A9D0 is exactly
// this test, inlined here as the destructor body), ~CInitBaseClass @ 0x0099A410 on SystemFont (+0x3A4C),
// CRenderStateManager::~CRenderStateManager @ 0x00A044B0 (out of line in this TU), operator delete @ 0x00BFE9BC.
// Unit: one retail compiland with the constructor 0x00A0AFE0 and the destructor 0x00A0B060, whose sources are included below (no code of its own): the
//   constructor emits the class table, and the compiler expands the destructor, whose body it has seen, into the deleting destructor.
#include "../src/compiled/00/a0/CRenderManagerCore_CRenderManagerCore_00a0afe0.cpp"
#include "../src/compiled/00/a0/CRenderManagerCore_CRenderManagerCore_00a0b060.cpp"
