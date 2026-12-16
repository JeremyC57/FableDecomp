// CTavernGameShoveHaPennyDef::Copy(const CDefClassBase* other) -- copy every member of another CTavernGameShoveHaPennyDef:
//   `*this = *static_cast<const CTavernGameShoveHaPennyDef*>(other)` (tail call of the operator=)
// Leaf: ?Copy@CTavernGameShoveHaPennyDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAD02, 5 bytes: a thiscall tail call, `jmp` to CTavernGameShoveHaPennyDef::operator= 0x004EAD07
//   (the next body).
// Identity (P4A_E3C): self ?Copy@CTavernGameShoveHaPennyDef@@UAEXPBVCDefClassBase@@@Z: slot 19 of vtable 0x01242524 (RTTI
//   .?AVCTavernGameShoveHaPennyDef@@) + the Ego_r.pdb / FableWin.pdb name sets; target ??4CTavernGameShoveHaPennyDef@@QAEAAV0@ABV0@@Z: the
//   owner row 0x004EAD07's leaf. Was the free stand-in _CTavernGameShoveHaPennyDef_Copy forwarding to _ForwardTarget_004ead07.
// Option S unit (the NF425 CTCNoiseDef::Copy 0x004537E4 pattern): this function's one body lives in its retail TU-mate's row 0x004EAD07
//   (??4CTavernGameShoveHaPennyDef@@QAEAAV0@ABV0@@Z), which defines it (to emit the operator= it jumps to); the row includes that source (no
//   code of its own), as the EH funclet rows include their parent; that object's Copy grades against this address.
#include "../src/compiled/00/4e/CTavernGameShoveHaPennyDef_operator_004ead07.cpp"
