# Plan 3 kit S1_CSM1: CCodeSectionManagerSingleton::Get becomes CTBaseSingleton<CCodeSectionManager>::Get, explicitly instantiated from the shared header

Staged and gated by N3 (S1 sweep, round 3; work item 4). Nothing is landed. This is round 1's 0x00414CE0 line, which failed in S1_01 only because LEAFEQ then took one callee pair (S1_01-5). N1_TOOLS5's two-pair LEAFEQ now proves it.

- **1 landed row changes** (0x00414CE0) and covers 3 lines: the self, its Reset call (0x00413590) and the singleton datum (0x013CAA68).
- **Shared headers:** none staged. The row only includes the existing `engine/CCodeSectionManager.h` (through it `engine/CTBaseSingleton.h` and `engine/CCountedPointer.h`), with the existing opt-in `FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL`. Step 4b has nothing to compare, and no pending kit overlaps.
- **Tables:** 2 `reloc_bindings.tsv` deletes; `self_symbols.tsv` 1 replaced.
- **1 tracker move** (`EXPECTED_MOVES.tsv` = the tracker).
- **Scope:**
  - No identity-screen, excl10, K04-K07 or two-homes entry; no pending kit names the row; no T3 line.
  - No vftable symbol is in the map, and vtgate2 reads 0 objects.
- **Includer grep:** no landed source or test includes the row's file; include_gate.py (N4_TOOLS2) reads 0 includer lines.
- Gated on origin/FullDecomp 4a2e1c5317, after N4_TOOLS2 (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_CSM1_GATES_PASS`.

## Change
0x00414CE0, 66 bytes. The local CCodeSectionManager / CCountedCodeSectionManagerPointer / CCodeSectionManagerSingleton stand-ins give way to the shared header, and the row is the explicit instantiation `template CCodeSectionManager& CTBaseSingleton<CCodeSectionManager>::Get();` of the header's inline Get (`if (PClass.IsNull()) PClass.Reset(new T); return *PClass;`).

| line | old | new | evidence |
|---|---|---|---|
| self 0x00414CE0 | `?Get@CCodeSectionManagerSingleton@@SIPAVCCodeSectionManager@@XZ` | `?Get@?$CTBaseSingleton@VCCodeSectionManager@@@@SIAAVCCodeSectionManager@@XZ` | Ego_r + FableWin |
| call 0x00413590 | `?Reset@CCountedCodeSectionManagerPointer@@QAEXPAVCCodeSectionManager@@@Z` | `?Reset@?$CCountedPointer@VCCodeSectionManager@@@@QAEXPAVCCodeSectionManager@@@Z` | Ego_r + FableWin |
| datum 0x013CAA68 | `?g_CodeSectionManagerSingleton@@3UCCountedCodeSectionManagerPointer@@A` | `?PClass@?$CTBaseSingleton@VCCodeSectionManager@@@@0V?$CCountedPointer@VCCodeSectionManager@@@@A` | **one PDB** (Ego_d, egod_carved_names.tsv), as S1_01 recorded |

**Proof:** LEAFEQ PASS (66 bytes, 9 relocations), with the self pair plus the two callee pairs (two LEAFEQ.tsv lines). OBJEQ_RENAME does not apply, because the instantiation also emits the header's unreferenced inline IsNull / operator* COMDATs (see no-home copies).

**The new self's other copies.** Six landed rows already emit the header Get as a pick-any COMDAT: 0x004B3A20, 0x004B5500, 0x009BCF70, 0x009BCFC0, 0x009BD020 and 0x00CB5B90 (found by `$S/orphan_cache` `D` lines; the cache is partial, about 62 % of rows). Before the gate I compiled each one with its catalog flags. `kit/comdat_cmp.py` finds every copy **IDENTICAL** to this row's (selection, size, bytes, relocation names). The gate's new-self check read only 1 candidate object, which is the binder-only blind spot the coordinator flagged, so this manual comparison is the evidence for those six.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings |
| include gate (step 1) | 1 changed path, 0 includer lines |
| tables | 2 delete, misses 0; multi-target 44 -> 44, none new; self_symbols 1 replaced |
| 3d orphans | 3 symbols lose their last address; 5 landed candidate objects; 0 orphans |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained; debt copies changed 0 |
| no-home copies | 0 stopping, 2 listed (unbooked, unreached): `??D?$CCountedPointer@VCCodeSectionManager@@@@QBEAAVCCodeSectionManager@@XZ` and `?IsNull@?$CCountedPointer@VCCodeSectionManager@@@@QBE_NXZ`, the header's inline members the instantiation emits; the leaf inlines both |
| vtgate2 | 0 objects |
| 6b | 0 clashes, 0 HEAD debt, selection changes 0; new-self check 1 candidate read, 0 definers (the six copies above were compared by hand) |
| 7d | LEAFEQ PASS |
| owner link 7b | 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 1 move = EXPECTED_MOVES |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 2 listed (unreached).
- Orphan census: 3 symbols, 5 candidates, 0 orphans.

**LNK2005, kept apart from LNK1169:** 0 and 0. **Multi-target before / after:** 44 / 44.

## Tracker moves (1)
- 0x00414CE0: split_fixable -> agree_pdb.

## Rate per kind (S1_01's three FAIL lines)
| kind | lines | passed | failed | LEFT | unopened |
|---|---|---|---|---|---|
| classmove (0x00414CE0, 0x00413590) | 2 | 2 | 0 | 0 | 0 |
| data_other (0x013CAA68) | 1 | 1 | 0 | 0 | 0 |

## T3
- **Added:** none.
- **Fixed:** S1_01's T3 line for 0x00414CE0 (`plan3_S1_01  0x00414CE0  header port`). Strike it at landing.

## S kit
No S kit follows. The home's selection becomes pick-any (an explicit instantiation of an inline member) while the six existing caller copies are IDENTICAL, which is what the S2_SELFIX-5 condition requires.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_CSM1 \
      "land: CCodeSectionManagerSingleton::Get becomes CTBaseSingleton<CCodeSectionManager>::Get, explicitly instantiated from the shared header (PLAN3 kit S1_CSM1)" \
      "N3 S1 work item 4: 0x00414CE0 is the explicit instantiation of engine/CTBaseSingleton.h Get for CCodeSectionManager (Ego_r + FableWin), binding the PDB CCountedPointer<CCodeSectionManager>::Reset 0x00413590 and the Ego_d PClass 0x013CAA68; LEAFEQ PASS (66 B, two callee pairs); the six landed copies of the self are comdat_cmp IDENTICAL; 2 stand-in table names deleted; 0x00414CE0 split_fixable -> agree_pdb; strikes S1_01's T3 line."
