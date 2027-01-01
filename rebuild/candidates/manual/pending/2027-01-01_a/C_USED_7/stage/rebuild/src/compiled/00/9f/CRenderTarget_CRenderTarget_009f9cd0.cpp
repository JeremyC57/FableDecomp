// CRenderTarget::CRenderTarget() -- default constructor.
// Leaf: ??0CRenderTarget@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9CD0, length 43 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated; the vtable stored at +0, 0x0129C800, is
// CRenderTarget and the one stored at +4 and +0x14, 0x0122F84C, is CSurface (rtti-vtables.tsv): the
// render target embeds two surfaces (colour and depth). Callee: CBaseClass::CBaseClass @ 0x0099A2D0.
//
// Shape: base ctor, own vtable, then the two embedded CSurface members at +4 and +0x14 constructed
// inline (vtable, PD3DSurface and AllocationSource zero; PAllocatedMemory is not initialised). The
// scheduler shares one zero register and one vtable register across both.
// Option S thin row (owner ruling 2026-11-24): the constructor is defined in the class (lib_render_target.hpp 20 in FableWin.pdb). The landed unit 0x009FAF70
//   near it in retail (CTexture::GenerateMipmapsWithGPU, with a render target on its stack) emits it and the destructors 0x004979A0 and 0x009FBD00 as pick-any
//   COMDATs whose bytes and relocations equal retail's (the place by address order, no PDB names the file); it is included below with no code of its own, and
//   compiled with that unit's catalog flags. The row's own class model, which left the destructor out, is gone with it.
#include "../src/compiled/00/9f/CTexture_GenerateMipmapsWithGPU_009faf70.cpp"
