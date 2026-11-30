// NPlayerGui::CDrawBase::vcall{0}(NPlayerGui::CDrawBase* this) -- compiler-generated __fastcall vcall thunk `[thunk]: __fastcall 'vcall'{0,{flat}}' for a member pointer to a slot-0 virtual: jump through [this->vtbl+0]
// Leaf: ??_9@$BA@AE
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043E420, 4 bytes: `mov eax,[ecx] ; jmp [eax]` (then int3 padding).
// Identity (two sources): (1) CPlayerGui::ClearGui 0x00438230 (landed) pushes 0x0043E420 as the pointer-to-member of
//   `for_each(..., mem_fun(&NPlayerGui::CDrawBase::Clear))` (CDrawBase::Clear is slot 0), and CPlayerGui::DrawPreparePrimitivesForEngine
//   0x00439070 does the same (retail abs operands at 0x0043829A / 0x00439A8A); (2) the landed callers already bind `??_9@$BA@AE` ->
//   0x0043E420 (reloc_bindings.tsv: CPlayerGui::ClearGui and the libpk comparators 0x00C0A010.. / 0x00C24D10.., which call it directly).
//   VC7.1 names __fastcall vcall thunks without the class (`??_9@$B<offset>@AE`), so every TU that takes a pointer to a slot-0 virtual
//   emits this one pick-any COMDAT and the linker keeps one copy: 0x0043E420 is THE vcall{0} thunk.
// TU (Option S, NF518 / F516-2): the kept copy is player_gui.obj's, the CPlayerGui::ClearGui translation unit. The PDB name sets carry no
//   thunk records, so the evidence is (a) retail placement: 0x0043E420 sits among that object's COMDATs (0x0043E3D0
//   CSubtitleRenderer::CSetTextInfo::~CSetTextInfo, 0x0043E4D0 CFontBank::GetVStringWidth, 0x0043E520 CWStringParser's `scalar deleting
//   destructor', all in Ego_r's release\player_gui.obj), past ClearGui 0x00438230 (same object) and before the drawer DeleteData / Reset
//   COMDATs; a pick-any COMDAT lands in the slice of the object whose copy the linker keeps; (b) the owner's compiled object defines
//   ??_9@$BA@AE itself. So this function is produced by 0x00438230's TU, included below with no code of its own (the nf251 / NF424
//   Option S thin-row pattern). Was a second copy of that TU's text, which made a link with both objects define ?ClearGui twice.
#include "../src/compiled/00/43/CPlayerGui_ClearGui_00438230.cpp"
