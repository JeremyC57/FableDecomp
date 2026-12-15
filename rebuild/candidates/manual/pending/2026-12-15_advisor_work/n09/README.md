# Naming kit n09: eight script Mains spell vtable 0x012C2FE8's class NScript::CIsThingConscious (step 1, WITNESS_WRONG_RTTI 0x012C2FE8)

Staged and gated; nothing landed. In-place respell of eight landed rows (`OWNERS.tsv`); no new row; one table delete. Source: the t03
audit line `??_7CIsThingAlive@NScript@@6B@ -> 012c2fe8` (witness 0x00D22F30, WITNESS_WRONG_RTTI), widened to the address's whole binder
set (census, object truth: six spellings at HEAD).

## Identity (two sources)
- **Bytes.** Slot 0 of 0x012C2FE8 is 0x00CDDAB0, slot 1 0x00CDDAE0: their landed selves are `??RCIsThingConscious@NScript@@UBE_NXZ` and
  `?Clone@CIsThingConscious@NScript@@UBEPAVCPredicateBase@2@XZ` (Ego_r + FableWin); Clone stores 0x012C2FE8 (`mov [esi],0x012C2FE8`).
  0x00CDDAB0 tests IsAlive (slot 75) and not IsUnconscious (slot 61).
- **Names.** Ego_d carries `??_7CIsThingConscious@NScript@@6B@` (one PDB set; the table binds it here, 30+ binders), and
  `engine/CIsThingConscious.h` models the class on this vtable. CIsThingAlive's vtable is 0x012C32F0 (table, Ego_d). RTTI: none (NScript
  predicates have none), so the slot owners are the evidence.

## Respelt
0x00D1E3E0, 0x00D68810, 0x00DC7100, 0x00DC72A0, 0x00E0CFF0, 0x00E16A80, 0x00E16C40, 0x00E386E0 bound `??_7CIsThingConscious@@6B@` (the
class in the global namespace). Their local class moves into `namespace NScript` (`class ... { public:`). 7c objeq_rename PASS for each
(vftable, inline ctor and dtor names mapped). The table line `??_7CIsThingConscious@@6B@ -> 012c2fe8` is deleted.
The local models keep a non-virtual inline dtor (`??1CIsThingConscious@NScript@@QAE@XZ`, a COMDAT nothing binds; the PDB dtor is
virtual, `UAE`), because their local CPredicateBase models have none; a header port is a separate model port (see below for why it waits).

## Left (T3 lines, `T3_ADD.tsv`); 0x012C2FE8 stays split_fixable, four spellings (was six)
- **0x00DB80C0** (`??_7CScriptThingFunctor_00ef7ab0@@6B@`), **0x00DB7E10** (`??_7CIsThingPredicate@@6B@`), **0x00D22F30**
  (`??_7CIsThingAlive@NScript@@6B@`, via `engine/CIsThingAlive.h`). Ports onto `engine/CIsThingConscious.h` were built and proven (LEAFEQ
  PASS 232 bytes / 12 relocations and 476 / 22; 0x00D22F30 objeq PASS under the map), but the header's inline `~CIsThingConscious`
  pick-any copy (25 bytes; the copy 0x00D647F0 and nine other landed header users already emit) clashes (LNK2005) with the strong landed
  0x00EF7AB0. These wait for an owner port of 0x00EF7AB0 into the pick-any form (R-LNK2005-HEADER), as 0x00E241B0 (CIsThingAlive) is.
- **0x00EF7800** COpinionMan::Main (`??_7CIsThing@NScript@@6B@`, `??1CIsThingStored@NScript@@UAE@XZ` at 0x00EF7AB0): it models the class
  twice (inline-destroyed temporary v the CPredicate_And member destroyed out of line); needs an inline-control port.

## Gates (`land_check.sh` = r10's advisor gate + 7c + 7d; last line `ADV_N09_GATES_PASS`; results `logs/land_check.log`)
Regrade of the eight owners (strict leaf; all `HDR_AS_HEAD.txt` rows, HEADER_POLICY at HEAD with the same warnings), byte purity,
pk_all (no NEQ gained), vtgate2 (`VT_ACCEPT.tsv`: each owner reads GATE2 BAD at HEAD and after from its other local classes; the one
changed line is the renamed vftable's `retail vftable not found`, since vtgate2 finds retail tables by RTTI; the new verdicts are
`logs/vt_<addr>.expected`), 7c, owner link with 0x00EF7AB0 as definer, residual-binder census, tracker moves == `EXPECTED_MOVES.tsv`
(none), booking. Changes `reloc_bindings.tsv` (1 delete).

## Landing
Independent of the other kits (disjoint rows).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n09 \
      "land: eight script Mains spell vtable 0x012C2FE8's predicate NScript::CIsThingConscious, the class whose operator() and Clone fill its slots (naming kit n09)" \
      "Step 1 WITNESS_WRONG_RTTI: slot owners are landed PDB selves; bytes and relocations equal under the rename."
