# runs/uWC (agent BEH37, 2026-12-07): 0x008C5E90 CCreatureAction_WaspQueenDie::Clone port + respell -- READY PENDING RULING (vtgate2 slot 43 = uOB ruling 1 debt)

| address | change | grade |
|---|---|---|
| 0x008C5E90 | port + respell `?Clone@CCreatureAction_WaspQueenDie@@QAEPAUCBase_0062f3b0@@XZ` (generated stand-in on a padded base) -> `?Clone@CCreatureAction_WaspQueenDie@@UBEPAVCCreatureActionBase@@XZ` (Ego_r + FableWin; vftable slot 11) on the landed 0x008C52C0 preamble; WaspQueenDie row-declared verbatim as 0x008C52C0 declares it (no shared header); the implicit copy ctor inlines ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 (bound, witness 008f57f0), the vftable, LoopNum | RELOCATION_MATCH PASS strict headers + strict leaf (new test) |

TABLE_CHANGES: none (the stand-in self has no binding line; ??0CBase_0062f3b0@@QAE@ABU0@@Z stays: witness 0x006F8560, 44 rows use the stand-in base).
EXPECTED_MOVES: 0x008C5E90 rtti_identified -> agree_pdb. pk EQ=0 NEQ=0 NOADDR=2. Relocation symbols: operator new and the WaspQueenDie vftable data line (existing).
vtgate2 (logs/vtgate2.txt): 82 slots, ??_G bytes EQ; slot 11 BAD only against HEAD's stand-in self (this run respells it: OK after landing); **slot 43 BAD**: we emit the
PDB ?GetWeaponTrailUsedInStrikeAction@CCombatActionBase@@MBEPAVCTCWeaponTrail@@AAJ@Z, 0x00857D10's landed self is the stand-in QAE..PAJ (the same debt uOB ruling 1 accepted;
0x00857D10 itself is HELD: see $A/HELD.tsv). Slot 81 HasFrameUpdate is OK now (derived line of landing beh36). land_check pre (no-claim) PASS.
