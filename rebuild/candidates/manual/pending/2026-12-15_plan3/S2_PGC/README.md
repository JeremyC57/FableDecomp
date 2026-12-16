# Plan 3 kit S2_PGC: the CEnginePrimitiveParticleGroup constructor 0x00AF08D0 takes its PDB spelling with its binder, and 0x00AEE560 goes declaration-only

Staged and gated; nothing landed. N2 round 13, PLAN3 straddle line (`S_straddle.tsv` B6a_self_signature 0x00AF08D0; KIT_LINES.tsv), built under the
coordinator's ruling (b) on T3 `plan3_S2_STX 0x00AF08D0 0x00AEE240` (the home stays strong; the pick-any copier goes declaration-only).
The self and binder edits were built with `naming_batch/respell_batch.py`. The copier row was added by hand: FILES / OWNERS / LEAFEQ, since its object
loses a COMDAT and so is proven by 7d LEAFEQ, not 7c. Gated by the shared kit gate (stub `land_check.sh`).
- 3 landed rows change, all at or above 0x00840000: the self 0x00AF08D0, its binder 0x00AEE240 (CParticleEmitter::Initialise), and the copier
  0x00AEE560 (CParticleEmitter::PreparePrimitives). No test changes.
- `reloc_bindings.tsv`: 1 delete (the binder spelling `MPBV...` at 0x00AF08D0, witness 0x00AEE240). `self_symbols.tsv`: 1 replaced (0x00AF08D0).
- 1 tracker move: 0x00AF08D0 split_fixable -> agree_pdb.
- No header, catalog, label or descriptive change. No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row.
  No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 60610a7439 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_PGC_GATES_PASS` (`logs/land_check.log`).

## The change (Ego_r.pdb + FableWin.pdb `??0CEnginePrimitiveParticleGroup@@QAE@MABVC3DBoundingSphere@@_N1W4EEngineEffectWaterStage@@111@Z`)
| row | was | now |
|---|---|---|
| self 0x00AF08D0 | `...@_N1J111@Z` (water stage `long`) | the PDB spelling: the parameter is the MS forward enum EEngineEffectWaterStage (int-sized); the member keeps its long view. The row gains its full `// Leaf:` line |
| binder 0x00AEE240 | `...@MPBVC3DBoundingSphere@@...` (sphere by const pointer) | the PDB `const C3DBoundingSphere&` (passes `BSphere`, not `&BSphere`; same code). Its bare `// Leaf: Initialise` is completed |
| copier 0x00AEE560 | defined the constructor `inline __declspec(noinline)` in its own text, so it emitted a pick-any copy under the PDB name | declaration-only: engine/CEnginePrimitiveParticleGroup.h's declaration; the call relocation names the same symbol |

## The ruling's five checks
1. **PDB membership:** each PDB lists the constructor once, as an S_GPROC32 of particle_emitter.obj (Ego_r `Release\particle_emitter.obj` proc 41,
   FableWin `Debug\particle_emitter.obj` proc 47; `ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`). It is not header-inline.
2. **Census of emitters:** every landed source that names the class was compiled at HEAD (0x00AF08D0, 0x00AEE240, 0x00AEE560, 0x00AF0880,
   0x00AF0710). Only the home (`J` spelling, NODUPLICATES) and 0x00AEE560 (PDB spelling, pick-any) define the constructor. The kit's new-self check
   (6b) reads 2 candidate objects and finds none that defines the new self.
3. **comdat_cmp, 0x00AEE560's HEAD copy against the new home** (`logs/COMDAT_CMP_00aee560_copy_v_home.txt`): size 101 = 101, raw bytes the same, 0 = 0
   relocations; only the selection differs (home 1 = NODUPLICATES, copy 2 = pick-any), so the tool prints DIFFERENT. The copy was the home's body,
   and it leaves the object.
4. **One kit:** the respell, the binder and the copier together. 0x00AEE560 passes LEAFEQ (854 bytes, 3 relocations; `logs/LEAFEQ_00aee560.txt`). No
   header changes, so step 4b has no includers to compare.
5. **0x00AEE560's test** defines its own model of the group (it never used the row's body). The regrade compiles and passes it (3 / 3 with test PASS).

With the inline body gone, 0x00AEE560 also stops emitting its pick-any copies of `??0C3DBoundingSphere@@QAE@ABV0@@Z` and `??0C3DVector@@QAE@ABV0@@Z`,
which only that body used. No copy is gained.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources, 0 gained warnings |
| tables | 1 delete, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028; 1 respelt self, 0 descriptive lines left on an old spelling |
| 3d (orphan census) | 2 symbols lose their last address (the old self `J` and the old binder `MPBV` spellings); 1 candidate object outside the kit, 0 define or reference them |
| 3b (residual binders) | 0 |
| regrade | 3 / 3 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 gained: 0 stopping, 0 listed, 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes (the CLASH the T3 line recorded is gone); 1 HEAD debt, unchanged: 0x00AEE560's pick-any `??0CEnginePrimitive2DParticleGroup@@...` v the strong 0x00AF0880 (retail expands that 2D constructor inside 0x00AEE560, so the row keeps its in-class body); no selection change |
| rename equality | OBJEQ_RENAME PASS 0x00AF08D0 / 0x00AEE240 (1 map line each); LEAFEQ PASS 0x00AEE560 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 1 move = EXPECTED_MOVES (split_fixable -> agree_pdb); 0 addresses gain a spelling outside it |

Multi-target before/after: 0x00AF08D0 goes from 3 spellings (self `J`, 0x00AEE240's `MPBV`, 0x00AEE560's PDB one) to 1. LNK2005 0 -> 0, apart from
LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0. (6b's one HEAD debt is unchanged.)
- No-home pick-any copies: 0 stopping, 0 listed, 0 booked (no NOHOME_BOOK.tsv).
- Orphan census: 2 symbols, 1 candidate object, 0 definers or referrers.

## T3
Adds none. Per the coordinator, T3 `plan3_S2_STX 0x00AF08D0 0x00AEE240` is not edited here. Its "home in pick-any form" wording is superseded by
ruling (b), and the coordinator rewords or strikes it after landing.

No S kit follows: the home keeps its NODUPLICATES selection, and no GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_PGC \
      "land: the CEnginePrimitiveParticleGroup constructor at 0x00AF08D0 takes its PDB enum spelling with its reference binder, and PreparePrimitives stops emitting its own copy of it (PLAN3 kit S2_PGC)" \
      "PLAN3 N2 S2_PGC: objeq_rename 2 / 2 + LEAFEQ 0x00AEE560, 0 LNK2005, 1 tracker move (split_fixable -> agree_pdb), 1 table delete; copy census: 0x00AEE560's copy removed (bytes = home, selection differed)."
