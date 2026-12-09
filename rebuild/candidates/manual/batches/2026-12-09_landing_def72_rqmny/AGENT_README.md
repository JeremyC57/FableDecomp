# run rqmny (agent DEF72, 2026-12-09): header port of 0x0093D580 CAIStateGroup_MeleeCombatNearbyBase::RequestMoney (brief scope 3)

One row. No header, table, self, test, catalog or descriptive change, no tracker move, no T3 pull, relabel.tsv empty. Base wt_T1B2 at 0f5fed3ff6.
Independent of every other DEF72 run. Row (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 0093d580.

## What changed
- The nine row-local models (CAIBrain, CAIStateGroupBase, CAIStateGroup_MeleeCombatNearbyBase, CPlayer, CThingPlayerCreature, CTCVillage, CTCVillageMember,
  CTCTargetingAI, CTCHeroInterface4) are gone. The row includes the shared headers: engine/CAIStateGroup_MeleeCombatNearbyBase.h (`_MOVE` branch, which
  already declares the protected RequestMoney, the PDB class with PEnemy typed CIntelligentPointer<CThingCreatureBase>), CAIStateGroupBase.h, CAIBrain.h
  (SUSPENDABLE_BASE: slot 2 SuspendSuspendableProcess from CSuspendableProcessMicrothread), CPlayer.h, CPlayerManager.h, CTCVillage.h (FINEAMOUNT),
  CTCVillageMember.h, CTCHeroStats.h (BRIBE: Money +0x3C), CTargetingDef.h + CTCTargetingAI.h.
- Body text: `PBrain->PCreature` -> `GetCreature()` (the retail inline), the villager casts go to CTCVillageMember directly, the made-up
  `CTCHeroInterface4::m_amount` -> `CTCHeroStats::Money`. Self `?RequestMoney@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ` unchanged (Ego_r + FableWin).
- CTCFineDialogue has no shared header (11 landed rows model it locally): its two declarations (IsAllowed 0x007E2790, Show 0x007E27F0) stay row-local,
  same spellings as the table binds. DEBT: a shared engine/CTCFineDialogue.h.

## Evidence / inference
- The hero's interface 4 as CTCHeroStats and +0x3C as Money: Ego_r.pdb layout (engine/CTCHeroStats.h, the landed 0x0092FAB0 reads it the same way). Not new.
- Pre-existing, not changed here: the callee 0x008FCF90 is bound as `?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ` while its own row's
  self is the stand-in `?M@C008fcf90@@QAEKXZ` (witness: other-spelling pair, target split_fixable). See NAME_FIXES.tsv.
- Test unchanged (not shipped in the run).

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS at head, new and after. Strict: head fails (8 x SHARED_HEADER_AVAILABLE); new and after RELOCATION_MATCH PASS.
- relsym 0 problems head / new / after. pk: new 3 EQ 17 NOADDR (head 3 EQ 15 NOADDR; gained NOADDR are header inlines: GetTC<CTCHeroStats>,
  CIntelligentPointer<CThingCreatureBase>::Get, CAIBrain::GetCreature, CAIStateGroupBase::GetCreature), 0 NEQ, same against main.
- postsim 0 holds; purity genuine; passchk 0 bad; ppcheck same; vtgate2 / vtmi OK; witness: 3 table lines + 3 leaves reproduced, 0 missing pairs.
- land_check pre PASS, rest PASS (after the claim check). Tracker: no move.
