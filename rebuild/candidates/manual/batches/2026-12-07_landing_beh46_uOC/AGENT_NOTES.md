# Agent BEH46 (2026-12-07): behaviour lane after BEH45 (worktree wt_BEH46)

Tools: BEH45's tools/ copied and repointed (agentBEH46 / wt_BEH46 / claim tag BEH46); new: addoptin.py (insert an opt-in block, pin later plain asserts at their old
line), gen_oc46.py (the BEH44 gen_oc route, BEH46 form), cpc.sh (clang pre-check with a run overlay), ocsurvey.py (per OnCreate row: retail callees and vtable stores);
newpay.py accepts the `printf("<a>_TEST %s")` pass-pattern form. git: none run (naming_status under the nogit shim; lcnc.sh drops it for land_check). Every grade,
compile and land_check waited on $S/LANDING_IN_PROGRESS (DEF37 landed mid-session: the waits held). No background job left; no lvw* dir left.
Headers (each run's HEADERS/ is authoritative; none is in BRIEF_DEF37.md's set (stlport/fable_containers.h, fable_map.h); fable_containers.h NOT edited):
uOC CCreatureAction_GenericLeaderCommand.h / _UnblockableMidAttack.h / _VillagerBackOff.h (new declaration-only `_CTOR`); uOC2 _VillagerBackOff.h (= uOC's) and the
NEW hand-written CCreatureAction_InterruptableNearAttack.h; uVK _VillagerAttackKnockdown.h (`_NATURAL_TAIL`); uDG CCombatSequence_WillPhysicalShield.h /
CCombatSequence2StrikeCombo.h (`_INLINE_CTOR`). All add-only; every later plain FABLE_STATIC_ASSERT pinned at its old line; hdrcheck2 default + every macro `=same`.

## Landing order (each run grades on HEAD alone unless noted)
1. **runs/uOC** (6 rows, ACCEPT 6/6, land_check pre PASS) -- 0x00906150 / 0x00906380 / 0x009092C0 / 0x009093F0 AddAction -> PushAction callers ported, the ctor rows
   0x008BFB80 / 0x008BFBE0 respelt to the PDB reference form. TABLE_CHANGES 2 replace + 7 delete; HAND_TABLE_CHANGES 4 rewitness. 4 moves.
2. **runs/uOC2** (2 rows, ACCEPT 2/2, PASS) -- 0x00908C80 (the fifth caller) + the InterruptableNearAttack ??_G 0x006F7F90. 1 delete, 1 rewitness (HAND), T3_PULL nf287
   (0x0097d050 entry 31). Its VillagerBackOff.h is byte-identical to uOC's (after uOC or alone). 2 moves.
3. **runs/uVK** (3 rows, ACCEPT 3/3, PASS with T3PORT) -- landing beh45 ruling 2: 0x0097CF90 ctor, Clone 0x0097D1C0, IsBlockable 0x0097D0E0 on the `_NATURAL_TAIL`
   opt-in. T3_PULL nf319 / nf322 / nF325 (0x0097D0E0). 3 moves. Independent.
4. **runs/uDG** (3 rows, ACCEPT 3/3, PASS) -- the two ?Dtor@ binder rows 0x008B5480 / 0x008B4F50 as ??_G members + 0x008B4F10 GetName. **After uOC** (its
   WillPhysicalShield ??_7 binds 0x009092C0's respelt self; vtgate2 19/19 with uOC + uDG SELF_SYMBOLS as VTG_EXTRA). 2 delete. 4 moves (with 0x008B0A60).
5. **runs/uLC2** (2 rows, ACCEPT 2/2 on this HEAD; HELD by T3 nf293 / nf303, PASS with both skipped) -- RULINGS_NEEDED 1.
HAND_TABLE_CHANGES.tsv (top level) = uOC's 4 + uOC2's 1 rewitness lines (new witnesses 009062a0 / 009061e0 / 00909070, landed sources unchanged).
No DESCRIPTIVE_NAMES (every name is PDB or the compiler ??_G spelling; the unnamed-namespace emit helpers have no address, BEH45 uCT precedent), no R522-7 (all ports),
no derived `??_E` slot line proposed, no pool batch.

## Gates (16 rows graded, 16 ACCEPT first attempt except 0x008B4F10: HEAD's test linked the old free function, new test with the registered pattern)
Strict headers + strict leaf 16/16; pk_all NEQ=0 on all; vtgate2 OK on every run against HEAD except the same-run respells (uVK slots 11 / 29, uDG slots 1 / 2), OK
with VTG_EXTRA (logs/vtgate2_extra.txt); hdrcheck2 `=same` (+ NEW InterruptableNearAttack.h), includer proofs 12/12, 2/2, 5/5, 12/12 SAME; wsweep: only the HAND
rewitness lines MISS; relocation symbols per run in logs/relocs.txt; land_check pre (no-claim) PASS x4, uVK PASS with T3PORT (hold log kept), uLC2 PASS with T3PORT.
Evidence: runs/*/evidence/retail_<addr>.dis (address + mnemonic).

## Scope 1 findings: nf303 does not close with the five callers (RULINGS_NEEDED 1)
reloc_bindings keeps one witness per symbol, so the five witnesses under-count the emitters. A source survey of every retail caller of 0x008B0B10 / 0x008B0650 /
0x00905FD0: `?AddAction@CCombatSequenceBase_008b0650@@QAEXABUCCountedPointer@@@Z` + `?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ` + `?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z`
are emitted by 25 rows (0x00906150 + 24: 009062a0 00906630 00906d20 00906db0 009070e0 00907170 00907200 00907290 009076c0 00907930 00907ae0 00907b60 00907be0 00907c70 00907ec0 00908780 009088d0 00908e00 00908e90 00908fe0 00909140 00909da0 0090a4c0 0090a550 ), and `?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z` by 0x00908C80 +
00909070 / 009091d0 / 00909520. The five ports delete the lines only those rows emitted and rewitness the shared ones. Of the five stand-in AddAction lines bound to 0x008B0B10 three are
deleted (NativeView, WillPhysicalShield, WillPhysicalShieldNonMelee); the two left need the 27 rows. ocsurvey.py: 20 of the 24 call one out-of-line action ctor (StrafeBackward / StrafeForward / Fodder* /
Troll* / Villager* / LeapLong / MidAttack360 / MidAttackFacing / CastWillLightningSpell, ...); 0x0090A550 inlines a CCombatActionBase ctor; 00909070 / 009091d0 /
00909520 are the WillPhysicalShield shape (PlayCombatAnimation + a Cast*Spell ctor). Check each ctor row's self form first (pointer-form selves need the uOC respell).

## nf293 (0x008B0AB0, CCombatSequenceBase family ~60 rows): what stays open after these runs
- uLC2 itself (the ctor 0x008B0AB0 / PushAction 0x008B0B10), held.
- The 27 OnCreate rows above (their CCombatSequenceBase_008b0650 / CCombatSequenceBase@@ AddAction + OnCreate stand-ins).
- 60 CCombatSequence ??_G rows with made-up `?ScalarDeletingDestructor@<C>@@QAEPAXI@Z` selves calling `?Dtor@T@@QAEXXZ` (no table line; list in HELD.tsv). uDG
  shows the form (an `_INLINE_CTOR` per sequence header + a helper); each needs its derived vtable's slot selves PDB-spelled (2StrikeCombo needed GetName).
- 0x008B3350 `_M_insert_overflow` (def-lane header request).
Closed by these runs: the two `?Dtor@<Class>` lines (uDG), the WillPhysicalShield / NonMelee / NativeView / QAE OnCreate binders (uOC).

## Recipe notes
- An action ctor called out of line by a ported OnCreate row: if its landed self is the pointer form, respell the ctor row in the same run (declaration-only `_CTOR`
  in the action header + the uCT definition) and `replace` the caller's made-up binder line by the PDB spelling: one spelling per address, no `add`.
- A ??_G whose class has no out-of-line ctor in the TU: an `_INLINE_CTOR` in the class header (retail's allocator inlines it, a COMDAT copy exists) and an
  unnamed-namespace helper `return new C(creature, target);` emits ??_7 + ??_G; the implicit derived dtor expands to the bare base-dtor call (no vptr store), as retail.
- A hand-written action header with only the RTTI-port slot overrides reproduced the 81-slot InterruptableNearAttack vtable exactly (vtgate2).
- A test that linked a made-up free function must be rewritten when the self respells (the row object no longer defines it); keep the registered PassPattern.
- uDG ??_G names: Ego_d carved only (one PDB, used as proven). The ??_G owners of the vtables uOC / uVK now emit (0x008C0020 / 0x008C0040 / 0x0097D130)
  are made-up free stand-ins (NAME_FIXES leads; vtgate2 compares slot 0 by bytes, EQ). Next cheapest row: 0x00908E00 (WhisperLunge, one UnblockableMidAttack
  action on uOC's `_CTOR`), which also ends 0x008BFBE0's split.
- Brief note: GetName 0x008B4F10 is 22 bytes; 0x0097CF90 is 96 (BEH45 said 94).
