# Agent BEH5 (2026-12-06): the behaviour lane after BEH4

You replace agent BEH4 (context ran out; its ctorref run and b2 landed as `batches/2026-12-06_landing_beh4_*`, commit 6b5c032344; your worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH4.md` (this folder; `<YOU>` = `BEH5`). Workspace `$S/w23/agentBEH5` (write only there);
   worktree `$S/w23/wt_BEH5` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentBEH4/` (NOTES.md, tools/, runs/tfw, batches/b1, RULINGS_NEEDED.tsv, NAME_FIXES.tsv),
   `$S/w23/agentBEH3/NOTES.md`, and the earlier BEH agents' tools.
3. The landed records `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` (rulings; BEH4's: `2026-12-06_landing_beh4_ctorref/README.md`).

## Coordinator rulings on BEH4's questions
1. **tfw (0x0097DCB0):** dropping the row-local `v00()` virtual changes the vfptr, so it is not a rename (R522-7: "name, access, qualifiers;
   no new member, vfptr or layout change"). Resubmit tfw **rename-only, v00 kept** (BEH4 graded that form RELOCATION_MATCH PASS too): the
   stand-in renamed to the PDB class `CIntelligentPointer<const CThing>` (C03-2: name and access only). Record the one-slot vftable as debt
   for a later port onto engine/CIntelligentPointer.h (BEH4: the header template's static_cast to CBaseObject fails on the row's pad
   CThing). Then BEH4's b1 (22 rows) regraded against it, BEST AFTER tfw.
2. **ctorref** (port onto the CCreatureAction headers) landed.
3. **0x013BC3AC** (the .bss float PointUpdate 0x009866C0 reads): search the PDB name sets, Ego_r globals (S_GDATA32 / S_LDATA32), FSE,
   EgoCore. If nothing names it, give it a best-guess name in retail's style for its module (owner 2026-11-25), used consistently, with a
   `rebuild/oracles/descriptive_names.tsv` line handed back in `DESCRIPTIVE_ADD.tsv` (basis included); then author 0x009866C0.
4. **0x00983770 CheerLargeUpdate** lands with b1: its call to the folded COMDAT 0x007C2930 uses FableWin's converting-ctor spelling, which
   landed 0x00955C90 already binds (pk EQ; both PDB names at a folded address, NF520). Its RELOC_NAME WARN is accepted.

## Scope, in order (stop when your context runs low; keep tool output short)
1. tfw rename-only + b1 (22 rows), then 0x009866C0, BackAwayUpdate 0x00986830, MarriageCommentUpdate 0x00985A60.
2. 0x008545F0 `?Initialise@CCreatureAction_SpiritAttack@@...` respell (BEH4 NAME_FIXES: the landed row defines the stand-in
   `CCreatureAction_SpiritAttack_Methods`), on the ctorref opt-in.
3. The 11 remaining nested entity-script Allocs in the in-class form (CSecretPassageSkeleton first; CHTG_Audience after the 0x00D72160 ctor
   respell run, `PRIORITY beh3`; CHTG_Executioner and the 8 forward-declared classes need their Ego_r layout).
4. engine/CTCWife.h (WantsNiceGift 0x006CEEF0, GetAppearanceChangedNoticed 0x006CED50) and the Wife / HeroTitle IsRunnable rows.
5. New headers engine/CCreatureAction_Talk.h, _ThrowGameObject.h, _GiveItemToThing.h (DEF2 waits on them for CWorld rows; do not author
   those CWorld rows).
6. The 50 level-script members (WatchFor* and others) in the in-class form, smallest first.

Rules as in BRIEF_BEH4 (header sets: do not edit DEF2's headers; R1 holds; no git; write only under `$A`; land_check pre run by you; TABLE
lines witnessed outside a run go in HAND_TABLE_CHANGES.tsv). End with a short report.
