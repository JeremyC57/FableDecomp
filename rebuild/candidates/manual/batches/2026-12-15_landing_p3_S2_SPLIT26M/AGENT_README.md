# Plan 3 kit S2_SPLIT26M: CTCSkeletalMorph::OnCreate and CTCCarrying::OnCreate take their PDB virtual selves, and the first calls GetSubDef<CSkeletalMorphDef> by PDB name

Staged and gated; nothing landed. N2 round 10, work items 1 and 2: the binder selves 0x006A2540 and 0x007868A0, and the split26 home 0x00787060. The coordinator assigned both addresses to N2 as an extension of the split26 family, although they sit below 0x00840000.
- 2 landed rows change (sources and tests): 0x006A2540 and 0x007868A0. No file renames and no catalog edits; the file names already say OnCreate.
- No shared header changes.
- Tables:
  - self_symbols: 2 replaced (SELF_SYMBOLS / RENAMED).
  - reloc_bindings: 1 `replace`. The stand-in `?GetSubDef@CDefClassBase@@QAE_NPAV?$CDefPointer@VCSkeletalMorphDef@@@@@Z` becomes the PDB spelling, at the same target 0x00787060 with witness 0x007868A0. The PDB spelling had no table line before.
  - No descriptive_names line for any of the three addresses before or after.
- 3 tracker moves (EXPECTED_MOVES):
  - the selves 0x006A2540 and 0x007868A0, agree_unverified -> agree_pdb;
  - the home 0x00787060, split_fixable -> agree_pdb.
- Neither old self is in CENSUS_LINK/TWO_HOMES_TRIAGE.tsv. No excl10 address (26 lines), and no N1 / K02 / K02b / n13 row.
- T3 line fixed: `nf306 0x00787060 port (same-TU body)`, binder 0x007868A0. `nf306 0x006A2FA0` stays open (FINDINGS -3).
- Gated on origin/FullDecomp 66db4c4969 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SPLIT26M_GATES_PASS`.

## Selves (vftable slot, PDB function sets)
| row | was | now (Ego_r + FableWin) | vftable slot (rtti-vtables-full.tsv) |
|---|---|---|---|
| 0x006A2540 | `?OnCreate@CTCCarrying@@QAEXXZ` | `?OnCreate@CTCCarrying@@UAEXXZ` (release tc_carrying.obj, 379 B in Ego_r; debug tc_carrying.obj in FableWin) | ??_7CTCCarrying@@6B@ 0x012433F4 slot 4 (CTCBase::OnCreate) |
| 0x007868A0 | `?vfunc_4@CTCSkeletalMorph@@QAEXXZ` (placeholder) | `?OnCreate@CTCSkeletalMorph@@UAEXXZ` (release tc_skeletal_morph.obj, 207 B; debug tc_skeletal_morph.obj) | ??_7CTCSkeletalMorph@@6B@ 0x0126B6F4 slot 4 |

Binders of the old selves: none. The census binders column is `self` only, no reloc_bindings line names either old self, and the vftables are not landed rows. 6b read both new selves: no candidate object defines one.

The third binder self of the brief, 0x007F8890, needs no change:
- Its self is `?AttachParticles@CTCParticleAttacher@@QAEXXZ`, which is what both PDBs give (Ego_r release tc_particle_attacher.obj, 674 B; FableWin debug tc_particle_attacher.obj). It is non-virtual.
- It is in no CTCParticleAttacher vftable slot (slot 6 is 0x007F8B50, slot 27 is 0x007F8B60).
- The census has it agree_pdb with 5 binders already, so it gets no row and no move.

## Device
**0x007868A0:**
- The landed local models are gone: CCharString, CDefStringTable, CDefPointeeBase, CDefPointer, the CArray stand-in, CSkeletalMorphDef, CDefClassBase with its same-TU stand-in GetSubDef body and its made-up FindDef callee, CThing and CTCSkeletalMorph.
- The class is the shared engine/CTCSkeletalMorph.h, with existing opt-ins only:
  - `OnCreate` is declared virtual under FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33;
  - AddSkeletalMorph is under `_RANDOM_PASS26`;
  - CalculateSkeletalMorph is under `_GETTER_PASS32`.
- The def side is engine/CSkeletalMorphDef.h (SkeletalMorphs +0x28, the inline StatGetTypeName under PASS33), engine/CThing.h (HasBaseDef / PeekBaseDef) and engine/CDefinitionManager.h. The visible noinline `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY` does the stand-in's job: the def slot does not escape.
- The name string is CDefString's inline conversion.
- The bytes are unchanged (LEAFEQ: 159 B, 6 relocations, map 2 lines). Every callee keeps its exact landed name: AddSkeletalMorph, CalculateSkeletalMorph, GetString, GDefStringTable and ~CCharString.
- Its HEAD text had header warnings. The new text is clean under strict headers, so it is not in HDR_AS_HEAD.

**0x006A2540:**
- Letters only, in place on the landed model: OnCreate is declared `virtual` after the model's slot-0 placeholder. There is no layout or byte change (the same 312 B section hash; LEAFEQ map 1 line).
- The def side stays as landed (HDR_AS_HEAD). The reason is in FINDINGS -3:
  - CDefClassBase.h forward-declares the template `CKeyPairCompareLess<K, V>`.
  - The row's bound stand-in callee `?SortCarrySlots@@YIXPAUCCarrySlot@@0UCKeyPairCompareLess@@@Z` (0x006A3F20) needs a global non-template struct of that name. cl stops with C2990.
- Its stand-in body keeps its stand-in name. Only the self changes, so no PDB-named COMDAT gets fake bytes.

**Tests:** each test's class model now declares `virtual void OnCreate()` (0x007868A0's method was `vfunc_4`). Both keep their catalog PassPattern.

**Leaf lines:** 0x006A2540 had none and now has the full line; 0x007868A0's bare `vfunc_4` is completed.

## Copies (`logs/COPIES_BEFORE_AFTER.tsv`)
| symbol | object 0x007868A0 before | after | home |
|---|---|---|---|
| GetSubDef<CSkeletalMorphDef> | no copy (strong stand-in-named body) | pick-any, 182 B, f5403e8359ef | 0x00787060: pick-any, 182 B, f5403e8359ef (IDENTICAL) |
| CDefPointer<const CSkeletalMorphDef> ?Release / ??1 | - | 27 B c648031a7315 | 0x00786CF0 / 0x00786F40: IDENTICAL |
| CDefString ?GetString / ??B | - | 25 B fbf90601c4ed | 0x00415D70 / 0x00415DD0: IDENTICAL |

The binder precedes its home in catalog order, so the link keeps the caller's copy. That copy is identical, so nothing changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings; HDR_AS_HEAD = 0x006A2540 only |
| self multi-address (3c) | 1,028 -> 1,028, 0 widened or new; 2 respelt selves, 0 descriptive lines on an old spelling |
| residual census (3b) | 0 |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers + strict leaf; 0x006A2540 plain headers) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 / 1 OK (0x006A2540's CIntelligentPointer vftable, as HEAD) |
| 6b | 0 clashes, 0 selection changes, 2 new selves defined nowhere else |
| leaf equality | LEAFEQ 2 / 2 |
| owner link (7b, with 0x00787060, 0x00786CF0, 0x00786F40, 0x00415D70, 0x00415DD0) | 2 LNK2005 lines on both sides (`?ToWideString@CDefString` between 0x00415D70 and 0x00415DD0, there before the kit), 0 gained |
| tracker | 3 moves == EXPECTED_MOVES; 0 addresses gain a spelling outside it |

## Held (`FINDINGS.tsv`)
- S2_SPLIT26M-3: the home 0x006A2FA0 waits for the CTCCarrying header port (T3 nf306 0x006A2FA0). Two things block it:
  - the shared CVectorMap lacks an Add opt-in;
  - 0x006A3F20 (std::sort) and 0x006A3A70 (_M_insert_overflow) are N1-range split_unknown callees whose stand-in spellings this row binds.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SPLIT26M \
      "land: CTCSkeletalMorph::OnCreate and CTCCarrying::OnCreate take their PDB virtual selves, the first on the shared class and def headers calling GetSubDef<CSkeletalMorphDef> by its PDB name (PLAN3 kit S2_SPLIT26M)" \
      "PLAN3 N2 S2_SPLIT26M: 2 self respells and 1 callee respell (LEAFEQ 2 / 2), an identical pick-any GetSubDef copy, 3 tracker moves to agree_pdb, 1 table replace."
