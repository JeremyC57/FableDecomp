// CSoundPlayParameters::SetGainSendFaders(unsigned short value) -- stores the 16-bit word field at +0x6 of the packed parameter record
// Leaf: ?SetGainSendFaders@CSoundPlayParameters@@QAEXG@Z
// Vendor naming wave V1 (one address, one name): 0x00C1BBE0 ?SetGainSendFaders@CSoundPlayParameters@@QAEXG@Z (was ?SetWordC@CChickenSign@@QAEXG@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1BBE0, 12 bytes: mov ax,[esp+4] ; mov [ecx+6],ax ; ret 4
// Naming (sweep1, 2026-10-25): was landed as a fake `__fastcall` CThingImpl::SetCurrentMapNumber(void* edx_unused,
//   short) (catalog CThing::SetCurrentMapNumber, propagated); now the plain thiscall member it is (ecx = this, the
//   value on the stack, `ret 4`);
//   descriptive (no PDB covers the libpk library). The record is the packed 20-byte parameter record the landed
//   CSoundPlayParameters::Init 0x00C1BC90 resets through its setters (SetWordC 0x00C1BBE0 = +6, SetByteD 0x00C1BBF0 = +3) and
//   whose accessors the landed CMaskedChickenSign rows (GetWordC 0x00C27BC0, SetByteD 0x00C27BF0, MergeWordC 0x00C27D40,
//   MergeByteD 0x00C27D80) declare as `unsigned short GetWordC() const // 0x00C1BAA0`, `void SetWordC(unsigned short)
//   // 0x00C1BBE0` and `void SetByteD(unsigned char) // 0x00C1BBF0` (FINDINGS chunk 435, agent435 NOTES). The class
//   name CSoundPlayParameters is the landed family name (see NOTES.md: it is a propagated game name; owner item).
// Descriptive: field positions from libpk shared play parameters and 00C20580.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00C1BC90, whose file holds the body; this row adds no code. Likely one source file, not proven (libpk has no
//   PDB): one address run, and Initialise only matches when the compiler has seen this body.
#include "../src/compiled/00/c1/CChickenSign_Init_00c1bc90.cpp"
