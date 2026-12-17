// CEngineMeshEffectOutlineSmooth::`scalar deleting destructor' (??_G) -- the empty inline destructor chain down to CIVCountedPointeeBase (its vftable 0x012354D0 is the
//   only store left), then operator delete 0x00BFE9BC when bit 0 is set
// Leaf: ??_GCEngineMeshEffectOutlineSmooth@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C3070, oracle length 31 bytes: test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ;
//   mov dword ptr [esi],offset CIVCountedPointeeBase::`vftable' ; je ; push esi ; call operator delete ; add esp,4 ; mov eax,esi ; pop esi ; ret 4.
// Name fix (P4A round 23, CIVCountedPointeeBase unit): was ??_GCIVCountedPointeeBase@@UAEPAXI@Z over a row-local CIVCountedPointeeBase model.
//   The body is byte-identical among all the empty-dtor classes over CIVCountedPointeeBase (VC7.1 drops the derived vftable stores, so only
//   the base one remains); the retail RTTI vftable placement tells them apart: ??_7CEngineMeshEffectOutlineSmooth 0x01239854 slot 0 = 0x004C3070
//   (rebuild/manifest/rtti-vtables.tsv, ghidra_out/labels_rtti_port_dtors.tsv: ??_GCEngineMeshEffectOutlineSmooth@@UAEPAXI@Z). Ego_r.pdb / FableWin.pdb carry both
//   ??_GCEngineMeshEffectOutlineSmooth and ??_ECEngineMeshEffectOutlineSmooth; the scalar body (no vector-delete path) is ??_G.
// Thin row of the constructor row 0x004C3000 (Option S): that TU emits ??_7CEngineMeshEffectOutlineSmooth and this ??_G through
//   engine/CEngineMeshEffect.h's INLINE_CTORS opt-in.
#include "../src/compiled/00/4c/CEngineMeshEffectOutlineSmooth_CEngineMeshEffectOutlineSmooth_004c3000.cpp"
