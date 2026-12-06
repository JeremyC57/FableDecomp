# BEH4: ctorref run + b2, six in-class nested entity-script Allocs (2026-12-06, Account A)

**Headers.** Nine add-only overlays from agent BEH4, each unchanged at HEAD since its base 4ee81c6689: CCreatureActionBase.h (`_SOUNDCTOR`),
CCreatureAction_SpiritAttack.h / _LearnExpression.h (`_CTOR`), and `<ENTITY>_ALLOC_INCLASS` in CV_BodyGuardScript.h, CQ_OrchardFarmRaidScript.h,
CQ_TraderEscortScript.h, CQ_MinionCampScript.h (with BEH3's `_CBRIARROSE_CTOR`), CPersonalScript_GlobalThingsScript.h, CV_MurderTwistFinalScript.h
(the existing Alloc declaration is the `#else` arm). hdrcheck2 is vacuous (cpp-err) for several script headers, so the proof is the regrade:
all 1,045 landed includers PASS (MATCH 222, RELOCATION_MATCH 823). BEH4's CAIStateGroup_OpinionReactionRoot.h overlay (`_GREETEDTHING`,
for b1) is not landed.

**ctorref run** (DEF's `PRIORITY def5` lines): 0x008546C0 -> `??0CCreatureAction_SpiritAttack@@QAE@AAVCThingCreatureBase@@@Z`, 0x00843470 ->
`??0CCreatureAction_LearnExpression@@QAE@AAVCThingPlayerCreature@@AAVCThing@@@Z` (Ego_r + FableWin), ported off row-local models onto the
headers (strict HEADER_POLICY -> RELOCATION_MATCH, 0 WARN). land_check: pre OK; land 2 / 0 held, multi-target 22 -> 22; tracker exactly the
2 expected moves (agree_unverified -> agree_pdb), agree_pdb 33,372; pk R524-1 NOADDR notes only; rename OK; witness 0 of 2 missing, control
3/3 (9 derived slot adds dry-run only). Unblocks DEF2's 0x00629A50 / 0x0062A9C0.

**b2 (`../2026-12-06_landing_beh4_b2`):** six nested entity-script Allocs in the in-class form (FableWin marks all 581 inline:
`../2026-12-06_landing_beh3_b1/NESTED_ALLOC_FORM.md`): CBodyGuard 0x00E5DD60, CTeamSpawn 0x00DCD0E0, CDarkwoodTrader 0x00E015F0, CBriarRose
0x00D9E8B0, CEndGameBarrier 0x00CDFE30, CMurderTwistSheriff 0x00EAED10. RELOCATION_MATCH strict, tests passing. Every referenced ctor equals
the `// Leaf:` of the landed ctor row at its call target (CBodyGuard, CEndGameBarrier, CMurderTwistSheriff ctors: FableWin only, one PDB,
used as proven); six new bindings, no address gains a second spelling.

## Coordinator rulings on BEH4's questions (BRIEF_BEH5.md)
1. **tfw (0x0097DCB0) held:** dropping the row-local `v00()` virtual changes the vfptr, which is not a rename (R522-7). Resubmit rename-only
   with v00 kept; the one-slot vftable is debt for a port onto engine/CIntelligentPointer.h. BEH4's b1 (22 rows) waits on it.
2. ctorref accepted as a port onto the headers (above).
3. 0x013BC3AC (blocks 0x009866C0): search the name sets; else a best-guess name with a descriptive_names line (owner 2026-11-25).
4. 0x00983770 CheerLargeUpdate lands with b1: its folded-COMDAT call 0x007C2930 under FableWin's converting-ctor spelling is already bound by
   landed 0x00955C90 (pk EQ); the RELOC_NAME WARN is accepted.
