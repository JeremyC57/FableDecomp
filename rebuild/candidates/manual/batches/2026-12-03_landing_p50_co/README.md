# park50 continuation landing (2026-12-03): unit assassins -- NEW 0x00D05A60 / 0x00D06130 CAssassin2/3::Main and four co-rows

Hand-back: `pending/2026-12-03_park50_continuation/PRED/assassins/` (porter P50PRED; account B's assassin-unit re-graded at HEAD).

- NEW (vland --land, strict RELOCATION_MATCH): 0x00D05A60 `?Main@CAssassin2@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ` and
  0x00D06130 `?Main@CAssassin3@...` (1,400 bytes each), defined in the class under the add-only opt-in
  `FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30` (engine/CQ_BanditCampBossBattleScript.h, + an inline ~CIsThingAlive in
  engine/CIsThingAlive.h). Ego_d / FableWin line records put both bodies in q_banditcampbossbattle.hpp; FableWin S_FRAMEPROC marks them inline.
- Co-rows re-sourced onto the same registration TU: Allocs 0x00D05910 / 0x00D05FE0 (this run) and GetParentScript 0x00D059B0 / 0x00D06080
  (run `co2`): at HEAD the GetParentScript objects defined a strong Alloc (LNK2005 against the Alloc rows); the unit's definer link has 0
  duplicates. Vtables 0x012C8D28 / 0x012C8D84 recorded as `??_7CAssassin2/3@CQ_BanditCampBossBattleScript@NScript@@6B@` (Ego_d one-PDB names).
- Debt (R-LINKORDER-1, coordinator ruling R-P50HELD-2, all four conditions shown in the hand-back README):
  the 30-byte `??_GCScriptGameResourceObjectScriptedThingBase` call-form copy in both Mains (identical to landed 0x00EA2720's; the 87-byte
  EQ copy is landed in 0x00E50FD0). Coordinator confirms RT-P50PRED-4.

Gates: Mains strict RELOCATION_MATCH before landing; lander run co 2 landed / 2 held, then run co2 2 landed (see co2 README); tracker exactly
00d05a60 / 00d06130 / 012c8d28 / 012c8d84 None -> agree_pdb (agree_pdb 33,066); pk 0 NEQ (NOADDR pick-any notes only, as declared);
witness 4 of 4 rows, control 2 of 2; recheck of all six from the tree: RELOCATION_MATCH x4, MATCH x2, tests PASS. Purity genuine.
