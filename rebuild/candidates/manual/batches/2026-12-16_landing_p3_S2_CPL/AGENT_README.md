# Plan 3 kit S2_CPL: ClearPrimitiveList at 0x00B8FEE0 takes its PDB static __fastcall member spelling, together with its two wrong binders

Staged and gated; nothing landed. N2 round 13, PLAN3 straddle line (`S_straddle.tsv` B6d_self_other 0x00B8FEE0; KIT_LINES.tsv), S2_STX / S2_STY's shape.
Built with `naming_batch/respell_batch.py --headers` (prep on a clean tree, scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 3 landed rows change, all at or above 0x00840000: the self 0x00B8FEE0 and its binders 0x00B4AAA0 (~CEnginePrimitiveRenderer2D) and 0x00B93660
  (~CEngineSceneGridCell). No test changes.
- 1 shared header changes: `engine/CEngineInternalPrimitiveBase.h` gets an add-only opt-in `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST`
  in its flat (default) branch. It declares the static member and changes no layout. No other pending kit's FILES.tsv names this header.
- `reloc_bindings.tsv`: 1 delete (the free-function stand-in spelling at 0x00B8FEE0, witness 0x00B4AAA0). `self_symbols.tsv`: 1 line (0x00B8FEE0).
- 1 tracker move: 0x00B8FEE0 split_fixable -> agree_pdb.
- No catalog, label or descriptive change. No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, no N1 / K02 / K02b / n13 row, and no T3 line
  names these rows.
- Gated on origin/FullDecomp a70c00ae94 (`logs/GATED_AT.txt`; origin has moved since only by an EXTRA_RULES docs commit). The run ends with
  `KIT_S2_CPL_GATES_PASS` (`logs/land_check.log`).

## The change (Ego_r.pdb + FableWin.pdb `?ClearPrimitiveList@CEngineInternalPrimitiveBase@@SIXPAV1@@Z`; 0x00B94B50 ~CEngineScene already binds it)
| row | was | now |
|---|---|---|
| self 0x00B8FEE0 | the free function `?CEngineInternalPrimitiveBase_ClearPrimitiveList@@YIXPAVCEngineInternalPrimitiveBase@@@Z` | the static __fastcall member, declared in the row's own local model |
| binder 0x00B4AAA0 | an `extern` free-function stand-in | `CEngineInternalPrimitiveBase::ClearPrimitiveList`, declared by the header opt-in (the row already includes the header) |
| binder 0x00B93660 | a forward declaration plus a free-function stand-in | the same, via the header with the opt-in (in place of the forward declaration) |

A static __fastcall member and a free __fastcall function have the same calling convention (`ecx` = the first primitive), so the code does not change.
OBJEQ_RENAME passes with 1 map line per row. Each row carries a `Name fix (PLAN3 S2_CPL ...)` note. The touched bare `// Leaf:` lines of 0x00B4AAA0 /
0x00B93660 are completed to their full selves (`??1CEnginePrimitiveRenderer2D@@UAE@XZ`, `??1CEngineSceneGridCell@@QAE@XZ`), and the self's leaf is
its PDB spelling.

Header note: the gate's step 1 bans `__asm` text in every staged file, headers included. This header carried the word only in a comment (line 123,
on GetAlphaIncludingDistanceFade's forceinline). The kit rewords that comment to "inline assembly", so the preprocessed text is unchanged. The
coordinator has booked the gate defect for N1: a header holding real ASM_RULES macro asm could never be staged.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources, 0 gained warnings |
| tables | 1 delete, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028; 1 respelt self, 0 descriptive lines left on an old spelling |
| 3d (orphan census) | 1 symbol (the free-function spelling) loses its last address; 0 landed candidate objects outside the kit, 0 define or reference it |
| 3b (residual binders) | 0 |
| regrade | 3 / 3 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| 4b (header equivalence) | 176 includers via 34 headers; 2 differ, kit rows only |
| pk_all | 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0; 1 owner NEQ copy unchanged from HEAD |
| no-home copies | 0 gained: 0 stopping, 0 listed, 0 booked |
| vtgate2 | 2 objects with a vftable (0x00B4AAA0, 0x00B93660), both owner verdicts unchanged from HEAD |
| 6b | 0 clashes; 1 HEAD debt (0x00B93660's pick-any `??1CEnginePrimitiveHandle@@UAE@XZ` v the strong 0x0041C4A0, present at HEAD and unchanged); no selection change; new-self check: 3 candidate objects, none defines the self |
| rename equality | OBJEQ_RENAME PASS 3 / 3 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 1 move = EXPECTED_MOVES (split_fixable -> agree_pdb); 0 addresses gain a spelling outside it |

Multi-target before/after: 0x00B8FEE0 goes from 2 spellings (the free function for self, 0x00B4AAA0 and 0x00B93660; the PDB member from 0x00B94B50) to 1.
0x00B93660's own split (a `?Dtor@CEngineSceneGridCell` stand-in bound elsewhere) is untouched. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0. (6b's one HEAD debt is unchanged.)
- No-home pick-any copies: 0 stopping, 0 listed, 0 booked (no NOHOME_BOOK.tsv).
- Orphan census: 1 symbol (`?CEngineInternalPrimitiveBase_ClearPrimitiveList@@YIXPAVCEngineInternalPrimitiveBase@@@Z`), 0 candidate objects outside the
  kit, 0 definers or referrers.

## T3
Fixes no T3 line and adds none.

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CPL \
      "land: ClearPrimitiveList at 0x00B8FEE0 takes its PDB static __fastcall member spelling with its two wrong binders, via an add-only header opt-in (PLAN3 kit S2_CPL)" \
      "PLAN3 N2 S2_CPL: objeq_rename 3 / 3, header opt-in (176 includers, kit rows only differ), 0 LNK2005, 1 tracker move (split_fixable -> agree_pdb), 1 table delete."
