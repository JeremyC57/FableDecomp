// CPreallocTexturePool::FrameEnd() -- end the frame on the pool's CResourceList base (a forwarder)
// Leaf: ?FrameEnd@CPreallocTexturePool@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A696B0, 5 bytes: `jmp 0x009FC150` (CResourceList::FrameEnd), then int3 padding; no reference
//   in the image (retail keeps unreferenced bodies, /OPT:NOREF).
// Identity (PLAN3 N1_IDD): Ego_r.pdb / FableWin.pdb ?FrameEnd@CPreallocTexturePool@@QAEXXZ, lib_texture_manager_2.obj proc 1 (Ego_r 0x00B7CE20,
//   the same 5-byte `jmp`) / proc 27 (FableWin 0x03186620, 19 bytes calling CResourceList::FrameEnd), among the unit's own CPreallocTexturePool
//   members; retail's order 0x00A696B0 / 0x00A696C0 GetTextureCount / 0x00A696D0 CTextureManager::Uninitialise is Ego_r procs 1-3.
// TU: Option S thin row of 0x00A698B0 (CTextureManager::FrameEnd), whose unit defines this member out of line ahead of its only caller,
//   where /O2 inlines it (so 0x00A698B0 calls 0x009FC150 directly, as Ego_r's CTextureManager::FrameEnd 0x00B7D5B0 does). Included below
//   with no code of its own.
#include "../src/compiled/00/a6/CTextureManager_FrameEnd_00a698b0.cpp"
