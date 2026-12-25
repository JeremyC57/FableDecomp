// NUISystem::CSprite::GetHeight() -- the sprite's height in whole units: the component Size.Y (+0xD0) converted to unsigned long
// Leaf: ?GetHeight@CSprite@NUISystem@@UAEKXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C6D0, 11 bytes: `fld dword ptr [ecx+0D0h] ; jmp __ftol2` (0x00BFEA70).
// Identity: CSprite vtable 0x0122F5D4 slot 148 (catalog "vfunc_148"), the last slot; Ego_r.pdb / FableWin.pdb
//   ?GetHeight@CSprite@NUISystem@@UAEKXZ (the FableWin donor emits it right after GetWidth). See 0x0041C6C0 for the slot proof.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x0041AB40 ??1CSprite@NUISystem@@UAE@XZ, which stores them; it is included below with no code of
//   its own here (an Option S thin row).
#include "../src/compiled/00/41/NUISystemCSprite_CSprite_0041ab40.cpp"
