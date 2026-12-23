// CSoundPlayParameters::SetPitchSendFaders(unsigned char value) -- stores the byte field at +0x3 of the packed parameter record
// Leaf: ?SetPitchSendFaders@CSoundPlayParameters@@QAEXG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1BBF0, 10 bytes: mov al,[esp+4] ; mov [ecx+3],al ; ret 4
// Naming (sweep1, 2026-10-25): was landed as the global module "EnableNavigator" over a C00c1bbf0::M stand-in (catalog
//   _global::SetMember_byte0x3_00c1bbf0, manifest CTCPhysicsNavigator::EnableNavigator, propagated; its "// Leaf:
//   EnableNavigator" named no symbol of its object);
//   descriptive (no PDB covers the libpk library). The record is the packed 20-byte parameter record the landed
//   CSoundPlayParameters::Init 0x00C1BC90 resets through its setters (SetWordC 0x00C1BBE0 = +6, SetPitchSendFaders 0x00C1BBF0 = +3) and
//   whose accessors the landed CMaskedChickenSign rows (GetWordC 0x00C27BC0, SetPitchSendFaders 0x00C27BF0, MergeWordC 0x00C27D40,
//   MergeByteD 0x00C27D80) declare as `unsigned short GetWordC() const // 0x00C1BAA0`, `void SetWordC(unsigned short)
//   // 0x00C1BBE0` and `void SetPitchSendFaders(unsigned char) // 0x00C1BBF0` (FINDINGS chunk 435, agent435 NOTES). The class
//   name CSoundPlayParameters is the landed family name (see NOTES.md: it is a propagated game name; owner item).
// Descriptive: field positions from libpk shared play parameters and 00C20580.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00C1BC90, whose file holds the body; this row adds no code. Likely one source file, not proven (libpk has no
//   PDB): one address run, and Initialise only matches when the compiler has seen this body.
#include "../src/compiled/00/c1/CChickenSign_Init_00c1bc90.cpp"
