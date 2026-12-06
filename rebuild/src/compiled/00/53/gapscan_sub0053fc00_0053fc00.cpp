// NUISystem::CScrollingViewport::GetScrollingSpeed() -- the viewport's scrolling speed
// Leaf: ?GetScrollingSpeed@CScrollingViewport@NUISystem@@UAEMXZ
// Retail 0x0053FC00: `fld dword ptr [ecx+174h] ; ret`. CScrollingViewport vftable slot 144 (Ego_r + FableWin); ScrollingSpeed +0x174
// (engine/NUISystem_CScrollingViewport.h). PRIORITY def20 (DEF19): was the row-local stand-in `T::Get()` (?Get@T@@QAEMXZ) over a
// padded struct; the catalog name was the stand-in `vfunc_144`.
#include "engine/NUISystem_CScrollingViewport.h"
float NUISystem::CScrollingViewport::GetScrollingSpeed() { return ScrollingSpeed; }
