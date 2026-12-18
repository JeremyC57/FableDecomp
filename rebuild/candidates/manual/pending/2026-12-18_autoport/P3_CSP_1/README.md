# Kit P3_CSP_1: CMouseCursor::TurnToPointer binds NUISystem::CSprite::GetDefaultGraphicIndex under its PDB name

PLAN6 producer P3 (lane B), class unit NUISystem::CSprite (queue/P3.tsv line 16). One binder row, proven and assembled by
`respell_batch.py prep / build --headers`. Kit input: `logs/P3_CSP_1.tsv`. Edits: `logs/edits.patch`. No shared header changes.
Built at fdf3aeb2f8: 1 row proven (objeq_rename), 1 rename, 1 table line, 0 left; tracker check matches (1 move).
Gated at fdf3aeb2f8 (gd_gate BASE fdf3aeb2f8): `KIT_P3_CSP_1_GATES_PASS`, 39 s (`logs/gate_P3_CSP_1.log`), step 8 `moves 1 expected 1`.

## Row
- **0x0055C5B0 NUISystem::CMouseCursor::TurnToPointer** (self unchanged, `?TurnToPointer@CMouseCursor@NUISystem@@UAEXXZ`, vtable 0x0124C22C
  slot 151). Its row-local model declared the callee on a global stand-in class, `?GetDefaultGraphicIndex@CSprite@@QAEKXZ`. The row now
  includes engine/NUISystem_CSprite.h (prelude of the landed sibling 0x0041C6B0) and calls the header member through the local model's
  `this`: `reinterpret_cast<NUISystem::CSprite*>(this)->NUISystem::CSprite::GetDefaultGraphicIndex()` (the P3_CSC_1 binder form). The
  stand-in declaration is gone; the local model keeps only the vtable slots it calls (SetGraphicIndex, slot 145) and now derives from
  `::CSprite` explicitly. Object equal under the one rename (objeq_rename PASS).

## Names and evidence
`?GetDefaultGraphicIndex@CSprite@NUISystem@@QAEKXZ` is in Ego_r.pdb and FableWin.pdb and is already the self of 0x0041AB00 (DECISIONS.tsv,
basis pdb). The tests are standalone replicas that do not include the sources; they are unchanged.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
1: 0x0041AB00 split_fixable -> agree_pdb. TABLE_CHANGES.tsv: 1 delete (the stand-in spelling, its only binder respelt).

## Not in this kit
- The CSprite vftable records 0x0122F5A4 / 0x0122F5AC / 0x0122F5D4: their wrong names come from the ctor row 0x0041B800's local model; a
  header port changes three vftable references at once, over respell_batch's two-callee-pair leafeq limit (same question as CTextSlider).
- 0x0041AB40 ~CSprite: binders 0x0055C510 (SHARED_ROWS C, CODEX) and 0x0041C760 (P2) are other producers' rows.

## Landing
- Queue subject: land: P3_CSP_1, NUISystem::CMouseCursor::TurnToPointer calls NUISystem::CSprite::GetDefaultGraphicIndex under its PDB name through engine/NUISystem_CSprite.h, 1 row, 1 tracker move (PLAN6 kit P3_CSP_1)
- Body: The binder 0x0055C5B0 declared GetDefaultGraphicIndex on a global stand-in CSprite. It now includes the shared CSprite header and calls the header member through its local model; the object is equal under the one rename. Built and gated at fdf3aeb2f8: 0x0041AB00 split_fixable -> agree_pdb.
