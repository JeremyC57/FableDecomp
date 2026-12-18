# Kit Q2_CTHING_1: CThing members and four CancelMove selves move onto engine/CThing.h, 12 rows, 11 tracker moves

Producer Q2 (PLAN7, lane C), queue item 3, unit class:CThing. Built at 52cad2a275 with `respell_batch.py prep` / `build --headers`.

**Tool first.** `hport.py plan` on the unit: it gave the 8 PDB name decisions for the binder records (004c74f0, 004c79d0, 004c7c40,
004c7e50, 004c9840, 004c9b80, 004c9c40, 004c9d60). It made no port, so the edits below are hand ports. Every binder port names its classes
through shared headers (coordinator ruling), with no row-local CThing model.

**Self ports (7), each graded MATCH / RELOCATION_MATCH by one.py:**
- 0x004C72D0 `CThing::SaveSerialiseCreatableTCs(CCharString&) const`. Access fix QAE -> IBE: both PDBs declare it protected const, as
  engine/CThing.h already does under FABLE_RETAIL_CTHING_SAVE (+ _LOADSINGLE), and the landed caller 0x004C9120 binds it that way. The
  AddingTCsPermitted stores go through `const_cast<CThing*>(this)` because the PDB member is const and retail writes the bit.
- 0x004C79A0 `CThing::PeekGlobalDefinition() const` (was `CAnimateThing_GetMeshBank`; retail reads PCurrentThingManager +0x20, then +0xD0).
- 0x004C7E10 `CThing::GetTypeName() const` (CClassFactory::GetTypeName(Type) under FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS).
- 0x0079C640 / 0x007C3E90 / 0x007CBEE0 / 0x007CC9B0 `CTCBulletTime` / `CTCHealLife` / `CTCMultiArrow` / `CTCMultiStrike::CancelMove()`.
  These were the stand-ins fn_0079c640, Dest_val (x2) and CFlashPropertySender136::NotifyOwnerProperty136. Each is
  `GetParentThing().RemoveTC(TCI_...)` (0x92 / 0x99 / 0x88 / 0x87); BulletTime first clears Pausable (+0x54).

**Binder ports (5):** 0x006A4D60 (GetWorldMap), 0x007F5070 (SetAsFrameUpdated), 0x0082FE00 (RemoveTC through a CThing view of `this`;
the row's own class is unchanged), 0x008D03A0 (SetToKillOnLevelUnload through CGameScriptThing::PThing), 0x008D79F0
(NCreatureMode::CModeSummonerLightningOrb::OnDeactivate on its shared header; HAND.tsv maps Kill / GetPItem / CModeStandBase::OnDeactivate).

**Shared header changes (opt-in or guard only; no default path changes):**
- CTCHealLife.h, CTCMultiArrow.h, CTCMultiStrike.h each get a `FABLE_RETAIL_<CLASS>_CANCELMOVE` declaration-only opt-in.
- CThing.h: the FABLE_RETAIL_CTHING_LEVELSCRIPT declaration of ConstructFromLevelScript is skipped when the LOADSINGLE vtable block
  already declares it (the same `#if` idiom as the header's LEVELPERSISTENCE block). Before this change, no row could define both
  opt-ins.
respell_batch --headers: 6031 includers of 89 headers, 4 differ, all proven. pl_regrade: 12 of 12 rows MATCH / RELOCATION_MATCH + PASS,
no failing includer.

**Moves (11), split_fixable -> agree_pdb:** 004c72d0, 004c79a0, 004c79d0, 004c7c40, 004c7e10, 004c9840, 004c9c40,
0079c640, 007c3e90, 007cbee0, 007cc9b0.

**Gate.** `KIT_Q2_CTHING_1_GATES_PASS` on the second run at base 52cad2a275 (logs/gate_Q2_CTHING_1.log).

**Gate history.** Gate run 1 stopped at S2_CST-2 (a landed object defines the new self). 0x0048BC40 IsIncludedInThingScans and
0x004C7930 IsLevelLess are out-of-line copies of inline members: 150+ landed objects emit IsIncludedInThingScans as a pick-any COMDAT, and
0x004C84B0 / 0x004C9120 / 0x004CAA00 do the same for IsLevelLess, so a strong definition clashes. Both were dropped (each graded MATCH as a
strong definition). They need the 0x0041C780 recipe: an inline definition emitted as a COMDAT through an inline_depth(0) use, with bytes
equal to every caller copy.

**Left in the unit (measured, not staged).**
- 004c74f0 SetCurrentThingManager: self and four binders port cleanly (0049e080, 00417001, 004a2e90, 0049ebf0 all RELOCATION_MATCH).
  Binder 0x00523540 (CThingManager ctor) is a whole local STL / CClassFactory model that cannot include engine/CThing.h, so it needs a
  rewrite first.
- 004c9b80 Kill: 0x008D79A0 ports (draft ready); 0x006E11F0 needs its X_006e11f0 namespace model rewritten.
- 004c7ab0 PeekWorld (held, T3_PORT_QUEUE; 5 binders); 004c7e50 GetScriptThing (binder 0x0089F910); 004c9d60 AddTC (binder 0x00715710):
  larger binder rewrites.

## Landing
- Queue subject: `land: Q2_CTHING_1, CThing members and four CancelMove selves move onto engine/CThing.h, 12 rows, 11 tracker moves (PLAN7 kit Q2_CTHING_1)`
- Body: `Seven self rows (three CThing members, four TC CancelMoves) drop free stand-ins for their Ego_r + FableWin members, and five binders call CThing through the shared headers. 0x004C72D0 becomes protected const as both PDBs declare it. Three declaration-only CancelMove opt-ins and one CThing.h guard. Tool first: hport gave names only. Built at 52cad2a275: 11 moves to agree_pdb.`
