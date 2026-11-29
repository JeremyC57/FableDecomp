// Leaf: ?IsRedefinableKey@CKeyRedefiner@NUISystem@@ABE_NW4EInputKey@@@Z
// NUISystem::CKeyRedefiner::IsRedefinableKey(EInputKey) const -- false for the keys a player may not bind (1, 89, 90, 91, 98, 118, 119),
//   and for key 58 while the flag 0x013B864F is set; true for every other key
// Retail: Fable.exe (TLC, VC7.1) @ 0x00557960, 175 bytes with its embedded switch table, thiscall, `ret 4`.
// Option S unit (owner ruling 2026-11-24; R496-1): this function's one body lives in its retail TU-mate's row 0x00557EB0
//   (Ego_r.pdb / FableWin.pdb ui_key_redefiner.obj), included below (no code of its own), as the EH funclet rows include their parent;
//   that object's ?IsRedefinableKey copy grades against this address. Before the unit this row carried a second strong copy of the
//   body (with the flag as a baked .data address), which the namespace respell would have made a duplicate definition.
// Naming (NF497, 2026-11-29): ?CanRedefineAction@CKeyRedefiner@@QAE_NJ@Z (descriptive) -> Ego_r.pdb / FableWin.pdb
//   ?IsRedefinableKey@CKeyRedefiner@NUISystem@@ABE_NW4EInputKey@@@Z (both sets, character for character; Ego_r lists it in
//   ui_key_redefiner.obj with code size 175, between IsUndefined and UpdateKeyText).
#include "../src/compiled/00/55/NUISystemCKeyRedefiner_ProcessEvent_00557eb0.cpp"
