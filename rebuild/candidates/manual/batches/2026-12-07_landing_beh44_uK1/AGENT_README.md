# runs/uK1 (agent BEH44, 2026-12-07): CCombatSequence OnCreate pass, single-action K043 rows -- READY

Scope 1 of BRIEF_BEH44 (landing beh42 ruling 7, the uBA route): five OnCreate rows with a row-local CCombatAction moved onto the shared headers.

| address | change | grade |
|---|---|---|
| 0x009068A0 | CCombatSequence_BanditIdleNear::OnCreate -> engine/CCombatSequence_BanditIdleNear.h `_VIRTUAL_MODEL`, CCombatSequenceBase.h `+ _ACCESSORS`, CCombatAction.h, CCreatureAction_LeapBack.h `_VIRTUAL_MODEL` + NEW `_INLINE_CTOR`; `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` (ruling 3: its ReleaseData copy is now EQ to 0x0085A640) | RELOCATION_MATCH PASS strict, first attempt |
| 0x009069E0 / 0x0090A0B0 | BanditBoast / WhisperBoast OnCreate, CCreatureAction_CombatBoast.h `_VIRTUAL_MODEL` + NEW `_INLINE_CTOR` | RELOCATION_MATCH PASS strict, first attempt |
| 0x00906940 / 0x0090A150 | BanditIdleMiddle / WhisperIdles OnCreate, CCreatureAction_CombatIdle.h existing `_MAZE` branch (inline ctor + its three overrides under MAZE_DEFENSIVE_MELEE_PASS27, as 0x00955620 / 0x006F8010): no header edit | RELOCATION_MATCH PASS strict, first attempt |

- Selves unchanged (already the PDB `UAEXXZ` spellings); no TABLE_CHANGES (the two lines 0x009068A0 witnesses, PushAction and Reset, are still emitted); no relabel.
- Headers (HEADERS/; neither in BRIEF_DEF36.md's set): engine/CCreatureAction_LeapBack.h and engine/CCreatureAction_CombatBoast.h, an add-only
  `_INLINE_CTOR` block (ctor with body; retail inlines it in the callers) at the end of the `_VIRTUAL_MODEL` class, the `_VIRTUAL_MODEL` sizeof assert
  after it pinned at its old line (55 / 46). Named `_INLINE_CTOR`, not `_CTOR`, because `_CTOR` is the family's declaration-only form (the COMDAT
  copies 0x00906A80 / 0x00906B00 need that one when ported). LeapBack's ctor is FableWin-only (one PDB); CombatBoast's Ego_r + FableWin.
  hdrcheck2 (logs/hdrcheck2.txt): both CHANGED, default and every macro `=same`; includer proof 10 / 10 SAME (logs/incproof_*).
- Gates: strict headers + strict leaf 5/5 (logs/vland_s1.log; WARN RELOC_NAME on 0x008B0650's catalog label `SetMemberConst_008b0650` only, the
  same callee the landed 0x00906C60 binds); pk_all NEQ=0 x5 (PK_post.tsv; EQ ReleaseData / DeleteData / Reset / ~CCountedPointer, NOADDR the
  pick-any ctor / ??_G / accessor copies); vtgate2 GATE2 OK 5/5 (each row emits the 81-slot action vtable, every slot OK; slot 0 ??_G bytes EQ);
  relocation symbols (logs/relocs.txt: operator new / delete and the action vtables only to review); wsweep nothing missing (logs/wsweep.txt,
  static check); trksim2 no move (EXPECTED_MOVES.tsv header only: the selves do not change); land_check pre (no-claim) PASS; no T3 line names a row.
- Tests: HEAD's registered standalone tests, unchanged.
- Leads (NAME_FIXES.tsv): 0x00906A80 LeapBack ctor COMDAT on the pointer-form self (the row now emits the PDB-form copy as pick-any NOADDR);
  ??_G selves 0x006F7FD0 (LeapBack) / 0x006F8030 (CombatBoast) are made-up free functions (vtgate2 compares bytes, EQ).
