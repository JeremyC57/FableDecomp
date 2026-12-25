// NUISystem::CEditBox::SetForbiddenCharacters(const CWideString& characters) -- replace the set of characters the edit box rejects (+0x188)
// Leaf: ?SetForbiddenCharacters@CEditBox@NUISystem@@UAEXABVCWideString@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00540D40, 11 bytes: `add ecx,188h ; jmp CWideString::operator= (0x0099B7D0)`.
// Identity: CEditBox vtable 0x01246B8C slot 155 (catalog "vfunc_155"), the last slot; Ego_r.pdb / FableWin.pdb
//   ?SetForbiddenCharacters@CEditBox@NUISystem@@UAEXABVCWideString@@@Z (FableWin emits it right after SetAllowedCharacters).
//   See 0x00540D30 for the slot proof.
// Callee: ??4CWideString@@QAEABV0@ABV0@@Z 0x0099B7D0.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x005408F0 ??1CEditBox@NUISystem@@UAE@XZ, which stores them; it is included below with no code of
//   its own here (an Option S thin row).
#include "../src/compiled/00/54/NUISystemCEditBox_CEditBox_005408f0.cpp"
