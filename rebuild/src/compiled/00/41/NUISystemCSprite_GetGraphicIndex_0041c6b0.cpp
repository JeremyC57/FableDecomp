// NUISystem::CSprite::GetGraphicIndex() -- the sprite graphic index (GraphicIndex +0x178)
// Leaf: ?GetGraphicIndex@CSprite@NUISystem@@UAEKXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C6B0, 7 bytes: `mov eax,[ecx+178h] ; ret`.
// Identity (an inline virtual of engine/NUISystem_CSprite.h, slot 146): CSprite vtable 0x0122F5D4 slot 146 (slot order 142..148 = SetAngle, SetWidth, SetHeight,
//   SetGraphicIndex, GetGraphicIndex, GetWidth, GetHeight; the header's offset note); name Ego_r.pdb 0x0042D3B0 + FableWin.pdb 0x01D2CD30 ?GetGraphicIndex@CSprite@NUISystem@@UAEKXZ.
// TU: VC7.1 writes the class's tables, the deleting destructor, its thunks and the inline virtual functions into the file whose code stores the tables.
//   This function comes from the file of the destructor 0x0041AB40 ??1CSprite@NUISystem@@UAE@XZ, which stores them; it is included below with no code of
//   its own here (an Option S thin row).
#include "../src/compiled/00/41/NUISystemCSprite_CSprite_0041ab40.cpp"
