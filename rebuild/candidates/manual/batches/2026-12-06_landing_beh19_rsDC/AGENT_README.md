# runs/rsDC (agent BEH19): 0x00835AA0 CThingDeadCreature::CreateFromDef, self QAE -> MAE (PRIORITY beh19, BEH18 NAME_FIXES line 3)
**Status: READY.** One row, self-only (no reloc_bindings line binds the old self: callers reach it through vftable slot 15). Closes no T3 line.

- Self: `?CreateFromDef@CThingDeadCreature@@QAEXABVCThingBaseDef@@@Z` -> `?CreateFromDef@CThingDeadCreature@@MAEXABVCThingBaseDef@@@Z`
  (Ego_r.pdb 0x008299B0 + FableWin.pdb 0x027F4190; protected virtual). Second source from Fable.exe: the vftable whose COL names
  `.?AVCThingDeadCreature@@` (0x01272B04) has 0x00835AA0 at slot 15 (CThing's CreateFromDef slot, 0x004CA930 in 0x01239ABC).
- Row: the local CThingBaseDef / CThingDeadCreature model (descriptive bit names m_inheritedFlag / m_91_0 ...) is gone. engine/CThingDeadCreature.h
  (CThingGameObject -> CThingPhysical -> CThing chain, CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE for the slot-15 base declaration) with a
  **new add-only FABLE_RETAIL_CTHINGDEADCREATURE_CREATEFROMDEF** (the protected virtual override declaration), and engine/CThingBaseDef.h:
  `KillLocked = def.StartKillLocked;` (CThing +0x91 bit 6 <- CThingBaseDef +0x41 bit 2; the same statement CThing::CreateFromDef 0x004CA930 makes).
  EQ 32; strict headers + strict leaf MATCH PASS, 0 WARN (logs/vland_new.log). The object defines only the leaf (no `??_7`: vtgate2 n/a).
- pk_all: EQ 0 / NEQ 0 / NOADDR 0. Tracker (trksim): 0x00835AA0 agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv).
- Header: logs/hdrcheck2.txt default=same, every pre-existing macro =same, the new macro alone DIFF; the diff (logs/CThingDeadCreature.h.diff) is a
  pure addition inside the new `#ifdef`, which nothing in rebuild/ or tools/ defines; the only static assert is pinned (FABLE_STATIC_ASSERT_AT(54)).
  CThingDeadCreature.h is in BEH19's set (brief); not in BRIEF_DEF15's set.
- Test rewritten on the PDB member names (KillLocked / StartKillLocked); PASS.
- land_check pre: claim-only FAIL; the no-claim copy PASSes (logs/).
