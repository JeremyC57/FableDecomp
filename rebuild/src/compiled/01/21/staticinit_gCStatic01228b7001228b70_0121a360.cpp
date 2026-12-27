// `dynamic initializer for 'CPlayerGui::PGuiDef'' -- the static pointer has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121A360, 12 bytes: `push 0x01228B70 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb player_gui.obj and FableWin.pdb have `dynamic initializer for 'CPlayerGui::PGuiDef''; the exit destructor 0x01228B70 releases the pointer at 0x013B878C, which every method of CPlayerGui loads.
#include "../src/compiled/01/22/CPlayerGui_DestroyPGuiDef_01228b70.cpp"
