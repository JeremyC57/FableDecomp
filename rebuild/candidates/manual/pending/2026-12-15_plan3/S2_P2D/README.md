# Plan 3 kit S2_P2D: the CEnginePrimitive2DParticleGroup constructor 0x00AF0880 becomes an Option S thin row of the particle_emitter unit, and its binder takes its spelling

Staged and gated; nothing landed. N2 round 14. This follows the T3 line plan3_S2_PGC2 0x00AF0880 on the S2_PGC2 route, per the coordinator's order
(after the first range batch, with the 2D-before-3D emission check). Kit assembled by hand (`mkkit.py` + the S2_PGC2 file set), gated by the shared
kit gate (stub `land_check.sh`).
- 2 landed rows change, both at or above 0x00840000:
  - 0x00AF0880 becomes a thin row: an include of 0x00AEE560's source with no code of its own (OPTION_S.tsv `00af0880 00aee560`). Its spelling is
    unchanged (already the PDB one); the standalone model is gone.
  - its binder 0x00AEE240 (CParticleEmitter::Initialise): `??0CEnginePrimitiveParticleGroup2D@@QAE@JABV...@_N2@Z` -> the PDB spelling.
- The parent 0x00AEE560 does not change. No header, catalog, label or descriptive change. No test changes.
- `reloc_bindings.tsv`: 1 delete (the binder spelling at 0x00AF0880, witness 0x00AEE240). `self_symbols.tsv`: 1 added (0x00AF0880 had no line).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address. No other pending kit's FILES.tsv names these rows.
- Gated (regated after a comment fix) on origin/FullDecomp 1a2e3aa81d (`logs/GATED_AT.txt`). The run ends with `KIT_S2_P2D_GATES_PASS` (`logs/land_check.log`).

## Name
`??0CEnginePrimitive2DParticleGroup@@QAE@W4EEngine2DLayer@@ABVCMatrix3x4@@ABVC2DVector@@_N3@Z`, **one PDB**: FableWin.pdb `Debug\particle_emitter.obj`
proc 46. Ego_r.pdb lists no proc for it (`egor_obj_functions.tsv`), and `egor_pdb_names.tsv`, `egor_publics_noproc.tsv` and `egod_carved_names.tsv` have no
line for it. The landed row's old comment called it an Ego_r name; the thin row's text now says FableWin only.

## Header-inline and the 2D-before-3D order (three witnesses)
1. **FableWin object order** (`logs/FABLEWIN_PROCS_44_48.txt`, object matched exactly; `tcd_particle_emitter.obj` excluded): proc 45 Initialise, proc 46
   this constructor, proc 47 the 3D constructor (0x00AF08D0), proc 48 StartFrame. Debug emits inlines at first use, so both constructors are
   header-inline copies first used by Initialise.
2. **Retail order:** in the unit's trailing block after DatabaseClone 0x00AF0650 (DeleteData 0x00AF0710, ~CCountedPointer 0x00AF0760, SetDefault
   0x00AF07A0, ShareData 0x00AF0830), 0x00AF0880 comes directly before 0x00AF08D0.
3. **The unit object's emission order** (`logs/UNIT_SECTION_ORDER.txt`): in 0x00AEE560's VC7.1 object the 2D constructor is COMDAT section 22 and the
   3D constructor section 38. That is **2D before 3D, as retail**.

## Copies
- The unit's copy against the HEAD standalone body (`logs/COMDAT_CMP_00af0880_unit_v_head.txt`): same size (79), bytes and relocations (0); only the
  selection differs (1 v 2). LEAFEQ PASS (79 bytes, 0 relocations).
- This removes S2_PGC2's one 6b HEAD debt (0x00AEE560's pick-any 2D copy against the strong 0x00AF0880): 6b now reads 0 HEAD debt.
- No other landed source defines the 2D constructor (the census: 0x00AF0880, 0x00AEE560, 0x00AEE240 binds only, 0x00BE0DE0 names the internal class).
- No non-identical copy is gained. No GetDef / GetSubDef copy changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (0x00AEE240 in HDR_AS_HEAD; its warning set is unchanged) |
| tables | 1 delete, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028 |
| 3d (orphan census) | 1 symbol (the old binder spelling), 1 candidate object, 0 define or reference it. The self keeps its spelling, so no old self |
| 3b (residual binders) | 0 |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | EQ 3, NOADDR 19, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping, 15 listed (unreached: the parent unit's own inline COMDATs, which the thin row's object now holds as the unit's object; 0x00AEE560 emits the same at HEAD; `logs/NOHOME_gained.txt`), 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt; new-self check: none defines the self outside the unit |
| rename / leaf equality | OBJEQ_RENAME PASS 0x00AEE240 (1 map line); LEAFEQ PASS 0x00AF0880 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 1 move = EXPECTED_MOVES; 0 addresses gain a spelling outside it |

Tracker moves (1): 0x00AF0880 split_fixable -> agree_pdb (one PDB).

Multi-target before/after: 0x00AF0880 goes from 2 spellings (the self, 0x00AEE240's invented `CEnginePrimitiveParticleGroup2D(long, ...)`) to 1.
LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0. (The 6b HEAD debt S2_PGC2 carried is gone.)
- No-home pick-any copies: 0 stopping, 15 listed (unreached unit inlines), 0 booked.
- Orphan census: 1 symbol (`??0CEnginePrimitiveParticleGroup2D@@QAE@JABVCMatrix3x4@@ABVC2DVector@@_N2@Z`), 1 candidate object, 0 definers or referrers.

## T3
Fixes, to strike after landing (`grep -i` for 0x00AF0880, 0x00AEE240, 0x00AEE560):
- plan3_S2_PGC2 0x00AF0880 (this route);
- nf303 0x00AF0880 (its binder bound an invented class).
Adds none.

No S kit follows: no GetDef / GetSubDef copy changes, and the thin row takes the unit's existing pick-any copy.

## Landing
Independent of the other pending kits (S2_PGC2 is landed).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_P2D \
      "land: the CEnginePrimitive2DParticleGroup constructor at 0x00AF0880 becomes a thin row of the particle_emitter unit that emits it, and Initialise binds its PDB spelling (PLAN3 kit S2_P2D)" \
      "PLAN3 N2 S2_P2D: LEAFEQ 0x00AF0880 + objeq_rename 0x00AEE240, Option S thin row of 0x00AEE560 (2D before 3D in the unit object), 0 LNK2005, 1 tracker move (split_fixable -> agree_pdb), 1 table delete."
