// CFrontendGameComponent::SetMode(EGameMode mode) -- changes the screen: highlight on entry 1, text input empty, and the names for the screen read again (10 worlds, 11 saves, 12 profiles)
// Leaf: ?SetMode@CFrontendGameComponent@@AAEXW4EGameMode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00495FE0, 134 bytes.
// Name: Ego_r.pdb 0x0049ED70 and FableWin.pdb 0x01A45E40, private.
// It calls GetWorldNames 0x00495890, GetSaveNames 0x00495830 and GetProfileNames 0x004959E0; the last two are public and static in both PDBs.
// Option S thin row: the function stands in the unit of Input 0x004963A0, included below; no code of its own.
#include "../src/compiled/00/49/CFrontendGameComponent_Input_004963a0.cpp"
