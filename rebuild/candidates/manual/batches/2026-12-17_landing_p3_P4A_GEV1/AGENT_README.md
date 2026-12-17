# PLAN5 kit P4A_GEV1: seven CTCEntityEvents::GetEvent instantiations move off the CTCEntityEventsMethods stand-in onto the class's PDB const member template; five binders bind the template (7 tracker moves)

PLAN5 agent A, round 23, work order item 2 (GetEvent, C7). Each self defined `CTCEntityEventsMethods::GetEvent<TEvent,TFilter>`, a row-local stand-in.
Its natural respell, `??$GetEvent@...@CTCEntityEvents@@QBE_N...@Z`, is in both Ego_r.pdb and FableWin.pdb. The selves now define it through the
landed opt-in FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL of engine/CTCEntityEvents.h (no header change). The Methods struct becomes a static
inline accessor `GetEventList(const CTCEntityEvents&)` (the 0x0096BAC0 agentNF5 precedent). Five landed binders that called the address under a
non-template local overload now declare the const member template, so their relocations name the PDB spelling.

## Rows (7 respelt selves + 5 binders; every function BYTES EQ to HEAD)
| self | TEvent / TFilter | binder |
|---|---|---|
| 0x006C7F30 | CEventHeroHasBeenSpottedStealing / CIsEventOfType | (0x006C6E80, already identical copy) |
| 0x005ED5A0 | const CEventHitBy / CEventFilter_None | 0x005EB510 CTCTavernGame::PlayerHasBeenHit |
| 0x007AFB90 | const CEventHitBy / CFilter_Bind2<CIsHitEventHitByMelee,CIsHitEventHitBy> | 0x007AF050 CTCBoss::FrameUpdate |
| 0x007DE2E0 | CEventHitBy / CFilter_Bind2<CIsHitEventHitBy,CIsHitEventHitByShot> | 0x007DD990 CTCCreatureFlyInCircles::CheckForHits |
| 0x007FCE10 | CEventHitBy / CIsHitEventHitBy | 0x007FB500 CTCKraken::HasTargetBeenHitByKraken |
| 0x0094E480 | CEventHitBy / CFilter_Bind2<CIsEventCreatedAfter,CIsHitEventHitAndKnockedDownBy> | 0x0094D9C0 CAIStateGroup_TrollBase::HasEnemyBeenKnockedDown |
| 0x0094E530 | CEventHitBy / CFilter_Bind2<CIsEventCreatedAfter,CIsHitEventHitByExplosion> | 0x0094D9C0 |

Each self carries a `// Name fix (P4A round 23, GetEvent unit): ...` note and its full new `// Leaf:` line. The binders' local `class CTCEntityEvents`
models swap their non-template GetEvent overload(s) for `template <class TEvent, class TFilter> bool GetEvent(TEvent**, const TFilter&) const;`.
0x005EB510 and 0x007FB500 also get full `// Leaf:` lines (`?PlayerHasBeenHit@CTCTavernGame@@QAE_NXZ`, `?HasTargetBeenHitByKraken@CTCKraken@@QAE_NXZ`,
their self_symbols spellings): the bare leaves failed strict-leaf regrade (LEAF_MISMATCH, gate run 1).

## Tables
- self_symbols: 7 respelt in place. reloc_bindings: 6 replace lines (TABLE_CHANGES.tsv, witness = binder, note `P4A_GEV1:`), 6 RESIDUAL_OK lines;
  3b residual binders 0.
- DECISIONS.tsv: 7 lines (basis empty: both PDB name sets), `decisions_check.py --pending` passes them all.

## Gates (`logs/land_check.log`, run 2, gated on 8b2929b104; last line `KIT_P4A_GEV1_GATES_PASS`)
- Run 1 stopped at 4 (regrade 10 / 12: the two bare-leaf binders, LEAF_MISMATCH); fixed with full Leaf lines.
- **1:** include_gate 12 paths, 0 includer lines. placeholder_gate 0 new. **1e:** header policy 0 gained warnings, 0 notes.
- **3d:** 13 symbols leave the tables, 0 still live. **3b:** residual binders 0.
- **4:** 12 / 12 MATCH or RELOCATION_MATCH PASS (strict headers + strict leaf). **5:** pk_all EQ 0, NOADDR 107, **NEQ 0**.
- **6:** vtgate2 0 objects with a vftable. **6b:** 0 clashes; new-self check 1 outside definer, an identical pick-any copy.
- **7b:** owner link LNK2005 / LNK1169 0 (HEAD 0). **7d:** LEAFEQ PASS 7 / 7. **8:** moves 7 == expected 7.

## Tracker moves (7)
| address | from | to |
|---|---|---|
| 0x006C7F30 | split_fixable | agree_pdb |
| 0x005ED5A0, 0x007AFB90, 0x007DE2E0, 0x007FCE10, 0x0094E480, 0x0094E530 | split_unknown | agree_pdb |

## Left out (GetEvent unit)
- Anonymous-namespace filters: 0x008D48F0, 0x008D49B0, 0x008D4A90, 0x008D4B50, 0x008D4C10, 0x008D4E30.
- Need binder ports first: 0x008D47A0 / 0x008D4840 (binders on CTCEntityEventsNative), 0x008D4CD0 / 0x008D4D90 / 0x008D4ED0 (EntityEventsMethods stand-ins).
- 0x0095C680 / 0x0095C720 (binder 0x0095A7D0 spells the Ranged filter, the self Shot); 0x00970190 (binder 0x0096F770 binds CanBeTargeted);
  0x008AF0A0 (identity conflict); 0x009F16D0 (CGameEventPackage).

## Landing block
Queue subject: `land: P4A_GEV1, seven CTCEntityEvents::GetEvent instantiations take the PDB const member-template spelling and five binders bind it, 7 tracker moves (PLAN5 kit P4A_GEV1)`

- Body: `Seven GetEvent selves move off the row-local CTCEntityEventsMethods stand-in onto CTCEntityEvents's const member template (Ego_r + FableWin spelling, landed GETEVENT_DECL opt-in): 0x006C7F30, 0x005ED5A0, 0x007AFB90, 0x007DE2E0, 0x007FCE10, 0x0094E480, 0x0094E530. Five binders (0x005EB510, 0x007AF050, 0x007DD990, 0x007FB500, 0x0094D9C0) declare the template instead of their non-template local overloads, so 6 reloc_bindings lines take the PDB spelling; two of them get full Leaf lines. Every function byte-equal to HEAD; 7 tracker moves.`
