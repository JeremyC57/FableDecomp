// CRenderTarget::`scalar deleting destructor'(unsigned int flags) -- destroy the depth then the colour surface (each stores the CSurface vtable and uninitialises itself), run the CBase destructor, free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FBD00, length 60 bytes.
// Leaf: ??_GCRenderTarget@@UAEPAXI@Z
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+14h] ; mov dword ptr [ecx],offset CSurface::`vftable' ; call CSurface::Uninitialise ;
//                lea ecx,[esi+4] ; mov dword ptr [ecx],offset CSurface::`vftable' ; call CSurface::Uninitialise ; mov ecx,esi ;
//                call CBaseClass::~CBaseClass ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ;
//                pop esi ; ret 4
// Manifest label says `vector deleting destructor'; the body only tests flag bit 0, so it is the scalar one.
// Callees: CSurface::Uninitialise @ 0x009F2E20, CBaseClass::~CBaseClass @ 0x0099A2E0, operator delete @ 0x00BFE9BC.
// Option S thin row (owner ruling 2026-11-24): the deleting destructor comes from the class. The landed unit 0x009FAF70 near it in retail
//   (CTexture::GenerateMipmapsWithGPU, with a render target on its stack) emits it as a pick-any COMDAT whose bytes and relocations equal retail's; it is
//   included below with no code of its own, and compiled with that unit's catalog flags, as the constructor's row 0x009F9CD0 does.
#include "../src/compiled/00/9f/CTexture_GenerateMipmapsWithGPU_009faf70.cpp"
