// CPreallocTexturePool::GetTextureCount() const -- the number of textures in the pool (Count, +0x3C)
// Leaf: ?GetTextureCount@CPreallocTexturePool@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A696C0, 4 bytes: `mov eax,[ecx+3Ch] ; ret`; no reference in the image.
// Identity (PLAN3 N1_IDD): Ego_r.pdb / FableWin.pdb ?GetTextureCount@CPreallocTexturePool@@QBEKXZ, lib_texture_manager_2.obj proc 2 (Ego_r
//   0x00B7CE30, the same 4 bytes) / proc 28 (FableWin 0x03186640), right after FrameEnd (0x00A696B0); Count is the shared header's +0x3C.
// TU: Option S thin row of 0x00A698B0's unit (lib_texture_manager_2.cpp), which defines it out of line. Included below with no code of its own.
#include "../src/compiled/00/a6/CTextureManager_FrameEnd_00a698b0.cpp"
