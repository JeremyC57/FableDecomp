# Plan 3 kit S2_CVR: CCountedPointer<CContainmentVolume>::Reset at 0x00A31640 takes its PDB spelling, and its one wrong binder follows

Staged and gated; nothing landed. N2 round 14, PLAN3 straddle line (`S_straddle.tsv` B6c_self_classmove 0x00A31640: the self opens S2_24's range, the
binder sits in S2_23's). Built with `naming_batch/respell_batch.py` (prep / build), gated by the shared kit gate (stub `land_check.sh`).
- 2 landed rows change, both at or above 0x00840000: the self 0x00A31640 and its binder 0x00A2E860 (C3DMeshVolume::LoadBinary). No test changes.
- `reloc_bindings.tsv`: 1 delete (the binder spelling `?Reset@CCountedPointer@@QAEXPAVCContainmentVolume@@@Z` at 0x00A31640, witness 0x00A2E860).
  `self_symbols.tsv`: 1 replaced (0x00A31640).
- Catalog: 0x00A31640 Module `CCountedPointer_00a110d0` -> `CCountedPointer<CContainmentVolume>` (CATALOG_EDITS), the manifest module follows
  (MANIFEST_RELABEL), and one label line (LABELS). The source file names are unchanged. No header change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address. No other pending kit's FILES.tsv names these rows or a header this kit stages.
- Gated on origin/FullDecomp 58d48814b6 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_CVR_GATES_PASS` (`logs/land_check.log`).

## The change
| row | was | now |
|---|---|---|
| self 0x00A31640 | stand-in `?Reset@CCountedPointer_00a110d0@@QAEXPAX@Z` (local count-block model, NODUPLICATES) | `?Reset@?$CCountedPointer@VCContainmentVolume@@@@QAEXPAVCContainmentVolume@@@Z`: engine/CCountedPointer.h's default Reset, explicitly instantiated (the 0x00AECCC0 recipe), with FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA and DELETEDATA_DECL_ONLY; a pick-any COMDAT |
| binder 0x00A2E860 | local non-template `struct CCountedPointer`, binding `?Reset@CCountedPointer@@QAEXPAVCContainmentVolume@@@Z` | engine/CCountedPointer.h with Reset and DeleteData declaration-only (RESET_CAMERA_DECL, DELETEDATA_DECL_ONLY); same code, and the object emits no COMDAT besides its own function. Its HEAD warning `SHARED_HEADER_AVAILABLE CCountedPointer` is gone (3 left, all at HEAD; HDR_AS_HEAD) |

Name evidence (two sources): FableWin.pdb `Debug\lib_3d_mesh_stats.obj` proc 73 is the decorated PDB spelling; Ego_r.pdb `Release\lib_3d_mesh_stats.obj`
proc 43 is the undecorated `CCountedPointer<CContainmentVolume>::Reset` in the same object (its decorated column names
`?Reset@?$CCountedPointer@VCEnginePrimitiveManagerWeatherMask@@@@...`, a folded body). The landed 0x00A2E9A0 already binds the PDB spelling.

## Copies (`logs/COMDAT_CMP.txt`, comdat_cmp)
- The self's HEAD COMDAT and its new one have the same bytes and relocation names (103 bytes; sha over bytes + relocations equal); only the name
  and the selection (1 -> 2) change. LEAFEQ PASS (`logs/LEAFEQ_00a31640.txt`).
- Copy census of the new self: the only other landed emitter is 0x00A2E9A0 (every landed source naming CContainmentVolume with a Reset was checked;
  no shared header calls it). Its copy is IDENTICAL to the new home. It is in OWNER_DEFINERS, and 6b's new-self check reads it: 1 identical pick-any
  copy, 0 debt.
- The self's object now also emits `?ReleaseData@?$CCountedPointer@VCContainmentVolume@@@@QAEXXZ`: IDENTICAL to its home 0x00824390 (that is why the row
  takes the RELEASEDATA opt-in; Reset's bytes are the same either way), and `??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z` (no table home, unreached, IDENTICAL
  to 0x00A2E9A0's copy).
- The binder gains no copy (it reads the member as `.Data->`, not through the inline `operator->`, which would emit a `??C` copy).
- No non-identical copy is gained. No GetDef / GetSubDef copy changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (the binder loses one) |
| tables | 1 delete, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028; 1 respelt self |
| 3d (orphan census) | 1 symbol (the old binder spelling), 22,204 candidate objects, 0 define or reference it. The old self spelling has no table line, so 3d does not list it: checked by hand, no landed source or test outside the kit names `CCountedPointer_00a110d0` |
| 3b (residual binders) | 0 |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | EQ 1, NOADDR 1, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 1 gained: 0 stopping, 1 listed (`??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z` in 0x00A31640, unreached), 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt; selection-change check 0 (the self moves NODUPLICATES -> pick-any under a new name, so the check reads it through the new-self check); new-self check: 1 identical pick-any copy (0x00A2E9A0), 0 debt |
| rename equality | OBJEQ_RENAME PASS 0x00A2E860 (1 map line); LEAFEQ PASS 0x00A31640 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 1 move = EXPECTED_MOVES (0x00A31640 split_fixable -> agree_pdb); 0 addresses gain a spelling outside it |

Multi-target before/after: 0x00A31640 goes from 3 spellings (the stand-in self, 0x00A2E860's non-template one, 0x00A2E9A0's PDB one) to 1.
LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

The respell_batch tracker check (FINDINGS.tsv) predicted `split_fixable -> catalog_standin` because it does not apply the catalog Module edit; the gate's
step 8, which does, reads the expected `agree_pdb`.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 1 listed (above), 0 booked (no NOHOME_BOOK.tsv).
- Orphan census: 1 symbol, 22,204 candidate objects, 0 definers or referrers; the old self spelling checked by hand (0).

## T3
Fixes none: `grep -i` of T3_PORT_QUEUE.tsv for 0x00A31640, 0x00A2E860 and 0x00A2E9A0 finds no line. Adds none.

No S kit follows: the home is pick-any with no NODUPLICATES selection to fix, and every copy is identical.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_CVR \
      "land: CCountedPointer<CContainmentVolume>::Reset at 0x00A31640 takes its PDB spelling on the shared header, and C3DMeshVolume::LoadBinary binds it (PLAN3 kit S2_CVR)" \
      "PLAN3 N2 S2_CVR: objeq_rename 1 + LEAFEQ 1, 0 LNK2005, 1 tracker move (split_fixable -> agree_pdb), 1 table delete, 1 catalog Module edit; copy census: 1 identical emitter (0x00A2E9A0)."
