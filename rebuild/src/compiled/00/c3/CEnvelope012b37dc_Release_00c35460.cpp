// CVirtualPlayer::Update() -- vtable slot 4 of the libpk envelope: releasing the envelope ends it at once (forwards to the virtual Stop, slot 5)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35460, 5 bytes (`mov eax,[ecx]; jmp [eax+0x14]`), thiscall; slot 4 of the vtable
//   0x012B37DC (cell 0x012B37EC).
// Identity (descriptive; libpk has no PDB or RTTI): the envelope class of the landed GetPosition 0x00C35370 (slot 2), named by
//   its vtable. Slot 5 (+0x14) is 0x00C35450 (landed as the shape row ResetPair_00c35450: m_state = 3 "done", m_loopsLeft = 0),
//   called Stop here. Both names are descriptive (NOTES).
// Extent: the catalog row ran through int3 padding into three more one-instruction slots (0x00C35470 `ret 8` slot 1,
//   0x00C35480 `ret 4` slot 6, 0x00C35490 `ret 4` slot 7); see SPLITS.tsv.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c35460 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Update@CVirtualPlayer@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: CVirtualPlayer slot in the table installed by the sound event constructor.
#include "libpk/CVirtualPlayer.h"

void CVirtualPlayer::Update() { Finish(); }
