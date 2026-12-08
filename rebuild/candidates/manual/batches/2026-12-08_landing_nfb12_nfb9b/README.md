# Landing nfb12_nfb9b (2026-12-08): the four CSymbolMap dtor binders onto the virtual ~CSymbolMap (`PRIORITY nfb9b`)

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`), coordinator account A. Agent README: AGENT_README.md, which
includes a "Re-hand" section.

## Run
- Rows: 0x006F9BE0, 0x006FD330, 0x006FD400 and 0x00AF2160 now call `??1CSymbolMap@@UAE@XZ` (Ego_r + FableWin) in place of the stand-in
  QAE spelling.
- reloc_bindings: 1 delete, `??1CSymbolMap@@QAE@XZ 006fd040`. The UAE pair was already bound.
- Tracker: exactly one move, 0x006FD040 split_fixable -> agree_pdb. Multi-target lines: 21 -> 21.
- Strict: HEADER_POLICY on all 4 rows, exactly as at HEAD. This is a binder-only port, so it lands non-strict under R-NFB11-3.
  - CSymbolMap stays a row-local model (`virtual ~CSymbolMap(); _body[0x20]`, as in 0x006F9BE0).
  - The move onto engine/CSymbolMap.h is the separate header-reconciliation unit.

## First hand-back reverted (2026-12-08)
- Post pk found a reach-only `??_GCManager` copy in 0x006FD400 that was NEQ against the owner 0x006FD330: 67 bytes v 65, with an extra
  `push ecx`.
- That copy is also in HEAD's object. The new `??1CSymbolMap` relocation gave it a new hash, which is why pk reported it now.
- Fix: 0x006FD400's STLport model follows the owner row. `__destroy_aux` is defined noinline, `~vector` is one level, and pair /
  CSmallVector / CEvent are complete. The copy is now byte-equal to the owner's.

## Pick-any (post)
- 0x006FD400: the gained `std::__destroy_aux` is EQ at 0x006FB8A0.
- The gained pair / CSmallVector copies are NOADDR, not leaf-referenced and not reachable (R524-1).
- The gained `??_G` pair copy is byte- and relocation-equal to HEAD's 0x006FD330 copy (evidence/SYMEQ.txt).
- One NEQ debt line is also NEQ in HEAD's object (logs/UNEXPECTED.txt).

## Derived slot add: skipped
`??_ECDiskFileWin32@@UAEPAXI@Z -> 004016b0` (witness 0x006F9BE0) is a `??_E` line, and the target's self is a different, made-up spelling.
Per the derived-add rule it is not applied (DERIVED_skipped.tsv).
