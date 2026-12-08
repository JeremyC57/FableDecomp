# vlong (NFB12) -- account B's acctB_b12b13 line 4: the vector<long>::operator= (0x00454886) binders 0x00517200 / 0x004EC174

Serves B's request `acctB_b12b13` line 4 (queue lines 14436 / 14437; B's record `batches/2026-12-08_landing_acctB_b12b13`,
NAME_FIXES_00828710.tsv: 0x00454886 is vector<long>::operator=; it replaces the stand-ins SArray0C_00454886 (binder 0x00517200) and
CLongVector (binder 0x004EC174)). Rows (A rows; neither in UNMATCHED_ROWS.tsv; no T3 line, lock or claim names either): 0x00517200, 0x004EC174.
orig/ equals HEAD and the main checkout. Tests unchanged (standalone HEAD tests, registered PassPattern). No header changed (existing macros).

## 0x00517200: identity first (the brief's "identify the element and the function")
- Body: STLport 4.6 random-access `__copy(first, last, result, const random_access_iterator_tag&, int*)`, 16-byte stride, each element assigned
  memberwise through CCharString::operator= 0x0099EFB0 (+0) and vector<long>::operator= 0x00454886 (+4); __fastcall, `ret 0Ch`.
- Element: **CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc** (Ego_r.pdb struct {CCharString Identifier; CArray<long> Maps}; 20 bytes
  there, 16 in retail's STLport). Callers (rel32 scan): 0x00507095 in CWorldMap::BuildStaticMapGenerationVisibilityInfo(CStaticMapGenerationVisibiilityInfo&)
  0x00507070 (Ego_r 0x004DAF10 + FableWin 0x01C91A40): an erase of the vector at the argument's +0x0C/+0x10 followed by the landed
  `??$__destroy_aux@PAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@...` 0x00519EB0 on the same range; the same erase / __destroy_aux pair
  at 0x0051B7F8 / 0x0051B809 (unlanded 0x0051B7E0) and 0x0051BF54. So the function is `std::__copy<CSeaBodyDesc*, CSeaBodyDesc*, int>`.
- New self `??$__copy@PAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@H@std@@YIPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z`
  (repo STLport spelling, as the landed `??$__copy@PAVCMapInfo@@PAV1@H@std@@...` / C3DVector 0x0074CA20 family; in neither PDB, which hold the
  Dinkumware `_Copy_backward` of this element). Source: the stlport/fable_containers.h __copy explicit instantiation (0x0074CA20 recipe),
  engine/CArray.h, fable_string.h; the class has no engine header, so it is declared in the row from Ego_r (as landed 0x0051C800).
- Note for B: 0x00507070 (B's reserved row) calls 0x00517200; when it lands it binds this STLport spelling (no B row edited here).

## 0x004EC174 CObjectAugmentationsDef::operator= (self unchanged)
Ported onto engine/CObjectAugmentationsDef.h's full Ego_r / FableWin model (FABLE_RETAIL_AUGMENTATION_PARTICLES, which declares operator=; used by
ten landed rows) with FABLE_RETAIL_STLP_VECTOR_ASSIGN (vector::operator= declared out of line), FABLE_RETAIL_CCHARSTRING / CDEFSTRINGTABLE.
The local CObjectAugmentationsDef / CLongVector / CCharString models are gone. Statement body unchanged, `optimize("s", on)` kept.
Leaf line widened to the full `??4CObjectAugmentationsDef@@QAEAAV0@ABV0@@Z` (SELF_SYMBOLS leaf_given). HEAD strict: LEAF_MISMATCH +
SHARED_HEADER_AVAILABLE; now strict RELOCATION_MATCH PASS.

## Table (TABLE_CHANGES.tsv): two deletes
- `??4SArray0C_00454886@@QAEAAU0@ABU0@@Z 00454886` (witness 00517200)
- `??4CLongVector@@QAEAAU0@ABU0@@Z 00454886` (witness 004ec174)
After the run 0x00454886 has one spelling (its self, also bound at 0x00AFE660). No add (the self resolves; witness stage: 0 missing pairs).
T3_PULL.tsv: `nf303 0x00454886` (its two STANDIN lines are the two deleted here). The `acctB_b12b13 0x00454886` pick-any line is not
resolved (it needs the owner 0x00454886 itself ported; not in this run).
relabel.tsv: 0x00517200 `_global::Copy_SNamedArray10_00517200` -> `std::__copy<CSeaBodyDesc *, CSeaBodyDesc *, int>` (full class path).

## Gates (evidence/)
- vland --recheck-landed ($W tables), new: RELOCATION_MATCH PASS x2 strict + non-strict (HEAD strict: LEAF_MISMATCH x1, HEADER warn x1).
- After sandbox: RELOCATION_MATCH PASS x2, strict and non-strict, 0 WARN.
- relsym 0 problems. pk_all: no NEQ; gained NOADDR COMDATs in 0x00517200 only (`??4?$CArray@J@@QAEAAV0@ABV0@@Z`,
  `??4CSeaBodyDesc@..@@QAEAAU01@ABU01@@Z`: implicit, expanded in the body; no retail address). No ??_G / ??_E gained (no symeq needed).
- ppcheck 2 same; vtgate2 / vtmi OK; purity genuine x2. Tracker: 0x00454886 split_fixable -> agree_pdb, 0x00517200 standin -> agree_std.
- land_check pre stops only at the claim line; lcrest PASS.
