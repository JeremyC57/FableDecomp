# NF500 landing (2026-11-29): deleting destructors in their owner TU, and the 30 alloc rows

The hand-back is in `pending/2026-11-29_nf500_handback/`: VTUNIT.md, MEASURE.md, RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, tools/, tracker/.
The rulings are R500-1..6 in BRIEF_NF_BATCH.md.

## Landed (land_scripted, 38 rows; 0 held)
| Batch | Rows | Change |
|---|---:|---|
| `2026-11-29_landing_nf500_v2` | 2 | CEngineLandscapeMeshBuilder: the owner 0x00BE32A0 gains a declaration-only `virtual ~X();`; the deleting destructor 0x00BE32D0 becomes an Option S thin row graded as `??_GCEngineLandscapeMeshBuilder@@UAEPAXI@Z` |
| `2026-11-29_landing_nf500_v1` | 6 | The R499-6 pilot, same form: CXMVPlayerBuffers 0x0042DB40 / 0x0042DB60, CPhysicsMeshObject 0x006A6B80 / 0x006A6BA0, CManagedTexture 0x00A00600 / 0x00A00620 |
| `2026-11-29_landing_nf500_a1` | 30 | NF499's held alloc rows. The row's constructor declaration is respelled to the constructor's own self (`X(CThing&)`, R500-5); the relocation symbol now equals the target's self, 30 of 30 |

## Gates
**NF500's:**
- vland HEAD = new; strict-leaf on owners and thin rows; r449d HEAD v new not worse.
- Owner objsec: only one relocation changes, inside the `??_G` COMDAT (`??1Base` -> `??1X`).
- The thin row's `??_G` relocations land on the agree_pdb `~X`.
- /FORCE link: 0 duplicates; the planted control gives 1.
- The definer census of `??_7X` / `??_GX`: unchanged, and the control flags.
- The old-spelling census: none outside the unit.
- No T3 line names any of these rows.

**The coordinator's, on the landed tree:**
- vland: all 38 MATCH / RELOCATION_MATCH. `recheck.py --with-includers` added no funclet or thin rows.
- s_unit_check `--objdir`: all 4 units OK, DEF verified. Over all 213 S units: 0 failed.
- Each owner and its thin row are one TU defining `??_7X`.
- The R499-2 callee check finds no bad spelling on the 38 rows.
- Strict HEADER_POLICY on the 4 owners and on the alloc rows predates this landing: each models a class whose header exists, and the
  owners change only by a declaration. Booked in `naming/DEBT_BY_CLASS.tsv`.
- **Tracker** against the pre-landing status (after the `??_E` commit): exactly 34 move to agree_pdb (30 split_fixable, 4
  rtti_identified). 0 new splits; rtti_conflict stays 98; SHARED_PDB unchanged. agree_pdb 31,595 -> 31,629.
- **Catalog:** 4 labels `scalar_deleting_destructor` -> `scalar deleting destructor`, in the manifest and auto-re-candidates (GOTCHAS
  nf424).

## Held / not landed
- **C3DClothPrimitive** (0x00A95FE0 / 0x00A96000): its other constructor 0x00AC3E00 emits a NEQ `??_G` copy. The model lacks the
  destructor declaration (F500-3; NF501).
- **The other ~100 constructor-adjacent classes** fail the pilot route's screen:
  - 94 have multi-slot vftables;
  - 85 have an implicit `~X`;
  - 48 hang on 0x00A01C10 `~CBaseIntelligentPointer`, which is split_pdb_multi; NF501 runs the fold pilot.
  - The 917 stays a name-level count.
- **a1's census of the old constructor stand-in spelling elsewhere** is NOT_RUN. It is a report, not a gate (R500-6).

## Measurements (MEASURE.md)
- **Stream B:** gen499 generates 0 of the 275 pre-screened RTTI renames.
- **The 225 retype holds:**
  - 14 are covered by the R499-4 cast;
  - 85 need a per-row check;
  - 126 are not casts.
