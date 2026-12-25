// NUISystem::CSprite::SetWidth(unsigned long width) -- store the sprite width (Width +0x168)
// Leaf: ?SetWidth@CSprite@NUISystem@@UAEXK@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C690, 13 bytes: `mov eax,[esp+4] ; mov [ecx+168h],eax ; ret 4`.
// Identity (an inline virtual of engine/NUISystem_CSprite.h, slot 143): CSprite vtable 0x0122F5D4 slot 143 (slot order 142..148 = SetAngle, SetWidth, SetHeight,
//   SetGraphicIndex, GetGraphicIndex, GetWidth, GetHeight; the header's offset note); name Ego_r.pdb 0x0042D3A0 (FableWin.pdb emits the neighbours SetAngle 0x01D2CCD0 / SetHeight 0x01D2CD10) ?SetWidth@CSprite@NUISystem@@UAEXK@Z.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x0041AB40 ??1CSprite@NUISystem@@UAE@XZ, which stores them; it is included below with no code of
//   its own here (an Option S thin row).
#include "../src/compiled/00/41/NUISystemCSprite_CSprite_0041ab40.cpp"
