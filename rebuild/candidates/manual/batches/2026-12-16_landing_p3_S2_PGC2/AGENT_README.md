# Plan 3 kit S2_PGC2: the CEnginePrimitiveParticleGroup constructor 0x00AF08D0 becomes an Option S thin row of the particle_emitter unit and takes its PDB spelling, with its binder

Staged and gated; nothing landed. N2 round 13. This replaces the held S2_PGC (route (b), withdrawn) under the coordinator's corrected ruling.
The constructor is header-inline in retail, so 0x00AF08D0 becomes a thin row of the landed unit 0x00AEE560. That unit's inline definition emits
the constructor pick-any. No scaffolding helper. The kit is S2_PGC's folder with the self turned into a thin row and the copier row removed.
- 2 landed rows change, both at or above 0x00840000:
  - 0x00AF08D0 becomes the thin row, an include of 0x00AEE560's source with no code of its own (OPTION_S.tsv `00af08d0 00aee560`);
  - the binder 0x00AEE240 (CParticleEmitter::Initialise) changes `MPBV` -> `MABV`.
- The parent 0x00AEE560 does not change: at HEAD it already emits the constructor under the PDB name, pick-any.
- No test changes. No header, catalog, label or descriptive change.
- `reloc_bindings.tsv`: 1 delete (the binder spelling `MPBV...` at 0x00AF08D0, witness 0x00AEE240). `self_symbols.tsv`: 1 replaced (0x00AF08D0).
- 1 tracker move: 0x00AF08D0 split_fixable -> agree_pdb.
- T3: 1 add (0x00AF0880, the 2D constructor, the same case).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, no N1 / K02 / K02b / n13 row, and no nohome_copies line.
- Gated on origin/FullDecomp d691c145a0 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_PGC2_GATES_PASS` (`logs/land_check.log`).

## The ruling's four checks
1. **Header-inline, with a second witness** (`logs/PDB_PROCS_particle_emitter.tsv`, the exact object match):
   - **(ii) Retail order (holds).** The particle_emitter unit's own functions end at DatabaseClone 0x00AF0650 (Ego_r proc 37). The trailing block then
     runs: DeleteData 0x00AF0710, ~CCountedPointer 0x00AF0760, CRightHandedSet::SetDefault 0x00AF07A0, ShareData 0x00AF0830, the 2D constructor
     0x00AF0880, **this constructor 0x00AF08D0**, ~CCountedPointer 0x00AF09B0, then the std helpers from 0x00AF0A60. Ego_r's Release object has the
     same shape: proc 40 DeleteData, proc 41 this constructor, procs 42-49 the std::vector / allocator helpers, proc 50 the `??_G`. FableWin's Debug
     object, which emits inlines at first use, lists it as proc 47, right after Initialise (45) and the 2D constructor (46). Retail expands that 2D
     constructor inside 0x00AEE560.
   - **(i) A VC7.1 unit compile (could not be checked).** The landed parent is a one-row TU (0x00AEE560 alone), not the whole particle_emitter unit, so
     its object holds no DeleteData, no std helpers and no `??_G` to place the constructor between. In that object the constructor COMDAT is the last
     emitted helper before the two PreparePrimitives leaves. Nothing contradicts Ego_r's slot, and nothing positively shows it.
2. **LEAFEQ** for 0x00AF08D0 against its HEAD object: PASS (101 bytes, 0 relocations, map `J` -> PDB spelling; `logs/LEAFEQ_00af08d0.txt`). The self,
   the binder and the unit's own copy all spell the PDB name. The unit's HEAD copy against the HEAD standalone body
   (`logs/COMDAT_CMP_00aee560_copy_v_home.txt`): same size, bytes and relocations (0); only the selection differed (1 v 2).
3. **Parent row 0x00AEE560:** not a kit row and unchanged. 6b reads 0 clashes and 1 HEAD debt, which the parent carries already: its pick-any 2D
   constructor copy against the strong 0x00AF0880, the T3_ADD line below. No N1_TCP0 split is needed.
4. **Orphan census:** the old `J` self and `MPBV` binder spellings, 2 candidate objects, 0 definers or referrers. No-home copies: 0 stopping. Step 5
   lists 14 unreached copies, booked none: the parent unit's own inline COMDATs (C2DVector / CMatrix3x4 / CEnginePrimitive constructors, the
   vector begin/end, IsSleeping, Is2DEmitter and others; `logs/NOHOME_gained.txt`). The thin row's object now holds them because it is the unit's
   object. OPTION_S links one object per TU, and 0x00AEE560 emits the same copies at HEAD.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings |
| tables | 1 delete, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028; 1 respelt self |
| 3d (orphan census) | 2 symbols, 2 candidate objects, 0 define or reference them |
| 3b (residual binders) | 0 |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping, 14 listed (the parent unit's own inline COMDATs), 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes; 1 HEAD debt carried by the parent unit (the 2D constructor); no selection change; new-self check: none defines the self |
| rename / leaf equality | OBJEQ_RENAME PASS 0x00AEE240 (1 map line); LEAFEQ PASS 0x00AF08D0 |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 1 move = EXPECTED_MOVES (split_fixable -> agree_pdb); 0 addresses gain a spelling outside it; T3_PORT_QUEUE lines added 1 |

Multi-target before/after: 0x00AF08D0 goes from 3 spellings (self `J`, 0x00AEE240's `MPBV`, 0x00AEE560's PDB one) to 1, and its home is now the
pick-any unit copy as in retail. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 14 listed (unreached; the parent unit's own inline COMDATs), 0 booked.
- Orphan census: 2 symbols (`...@_N1J111@Z`, `...@MPBVC3DBoundingSphere@@...`), 2 candidate objects, 0 definers or referrers.

## T3
- Adds 1 (T3_ADD.tsv): 0x00AF0880, the CEnginePrimitive2DParticleGroup constructor. Same case, to follow this kit (a thin row of 0x00AEE560 after
  its own second witness and copy compare).
- plan3_S2_STX (0x00AF08D0 / 0x00AEE240) is left for the coordinator to strike after landing, as instructed.

No S kit follows: no GetDef / GetSubDef copy changes. The thin row takes the unit's existing pick-any copy, so no COMDAT selection is changed by a
landed definer.

## Landing
Independent of the other pending kits. S2_PGC stays held (superseded by this kit).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_PGC2 \
      "land: the CEnginePrimitiveParticleGroup constructor at 0x00AF08D0 becomes a thin row of the particle_emitter unit that emits it, taking its PDB spelling with its reference binder (PLAN3 kit S2_PGC2)" \
      "PLAN3 N2 S2_PGC2: LEAFEQ 0x00AF08D0 + objeq_rename 0x00AEE240, Option S thin row of 0x00AEE560, 0 LNK2005, 1 tracker move (split_fixable -> agree_pdb), 1 table delete, 1 T3 add (0x00AF0880)."
