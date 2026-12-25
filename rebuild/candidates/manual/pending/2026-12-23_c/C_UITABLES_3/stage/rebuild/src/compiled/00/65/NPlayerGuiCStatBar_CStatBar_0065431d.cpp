// NPlayerGui::CStatBar::CStatBar(const CPlayerGuiDef& def) -- stat bar constructor: the CStatBase part, zeroed frame/graphic/effect indices, the
//   stat-bar font from the def, an empty change-text list, five primitive handles and one effect slot.
// Leaf: ??0CStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065431D, 117 bytes, `ret 4`. Size-optimised NPlayerGui TU (frame pointer, `leave`). Vtable 0x0125A738 =
//   NPlayerGui::CStatBar (rtti-vtables: slot 0 0x00646762, 1 ClearPrimitiveHandles 0x00645F8D, 2 DrawStatBox 0x00645CE9).
// Identity: Ego_r.pdb `??0CStatBar@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z`. The catalog label "NPlayerGui_CStatBase_CStatBase" is wrong: 0x0064CC11 is
//   CStatBase's constructor and this body calls it, then stores CStatBar's vtable.
// Callees: NPlayerGui::CStatBase::CStatBase(const CPlayerGuiDef&) 0x0064CC11, CFontBankManager::GetFont(const CCharString&) 0x009E2C80 (manager
//   0x013B838C; CCountedPointer<CFontBank> by value, destroyed by 0x004057A0 as in the landed CDrawScriptScreenText::Draw 0x0064560D),
//   list<CChangeText>(const allocator&) 0x00655B69 (out of line; the allocator temporary in the high byte of the dead `def` slot),
//   vector<CEnginePrimitiveHandle>::resize 0x00443F90 (5), vector<CIntelligentPointer<CParticleEmitter>>::resize 0x00657037 (1).
// Layout: CPlayerGuiDef StatBarsFontName at +0x4E0 (Ego_r.pdb +0x510).
// Shape: everything in the initialiser list (the six zeros share eax; the vtable store is scheduled after them), the font is the counted-pointer
//   temporary's object pointer; the two resizes are the body, handles first.
// TU: this function stands in the file of the base constructor 0x0064CC11 ??0CStatBase@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z: the call keeps `def` in
//   edx, which VC7.1 does only when it sees the base constructor in the same file. That file is included below with no code of its own here (an Option S
//   thin row).
#include "../src/compiled/00/64/NPlayerGuiCStatBase_CStatBase_0064cc11.cpp"
