# Unit hp38_u1 = F569-1 / F569-2 / F569-3 (HP38; HEAD be45d099a0, tracker base l568/post_trk/trk/after.json)

Three independent rows, one run dir, three unit values (UNITS.tsv). Each swaps a stand-in model for its engine header plus one new
add-only opt-in (declarations only). NF569's overlays / drafts were re-applied onto the be45d099a0 headers and regraded here.

## Rows
- **0x006D8770 -> `?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ`** (Ego_r 0x0058A460 / FableWin, already 0x007EC710's binding).
  - Was the free `?CTCElectrocutedEffect_OnInitialActivate@@YIXPAVCTCElectrocutedEffect@@@Z` on a row-local CTCElectrocutedEffect
    (strict flagged it: engine/CTCElectrocutedEffect.h exists and is the wrong class).
  - Body: `ExperienceMultiplierParam = 0.0f; UpdateComboMultiplier(false); OnComboMultiplierDecrease();` on engine/CTCHeroExperience.h.
  - Callees: `?UpdateComboMultiplier@CTCHeroExperience@@AAEX_N@Z` (0x006D7F20 self), `?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ`
    (0x006D7E70 self). The object gains an undefined `__fltused` (the float store; bytes are the same `mov [esi+30h],0`).
  - Test: the HEAD test linked the old free self (NF569: LINK_FAIL). The new `tests/006d8770_test.cpp` is a self-contained model, same PASS string.
  - Catalog: module `_global` -> CTCHeroExperience (relabel.tsv, CATALOG.tsv).
  - Still split after the unit (narrowed): 0x00899D50 keeps `@Sub_ResetExperiencePickUpMultiplier@4` (a separate follow-up).
- **0x00576C0B -> `?ProcessExperienceActionAssign@CTCInventoryExperience@@QAEXXZ`** (Ego_r + FableWin).
  - The `CTCInventoryExperience_Methods` carrier is dropped. The three callees take their Ego_r + FableWin spellings (their landed selves).
  - `#pragma optimize("s",on)` now follows the includes (F519-3). Leaf raw-equal.
  - Still split (narrowed, split_unknown -> split_fixable): 0x00576C39 keeps `@Helper_00576c0b@4`.
- **0x00736AE0 -> `?FrameUpdate@CTCCombat@@EAEXXZ`** (Ego_r + FableWin, private virtual).
  - The `CTCCombat_Methods` carrier is dropped. The callees take the PDB private AAE spellings.
  - The override is CTCBase slot 9; no new slot (probes below).

## Headers (HEADERS/, HEADERS_hp38_u1.diff; add-only, new opt-ins, started from be45d099a0)
- engine/CTCHeroExperience.h `FABLE_RETAIL_CTCHEROEXPERIENCE_COMBODECREASE`: `void OnComboMultiplierDecrease();` (private section).
- engine/CTCInventoryExperience.h `FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDACTIONS`: SpendExperienceOnStat / SpendExperienceOnAbility /
  UpdateExperienceSpendLevelUp / ProcessExperienceActionAssign (public).
- engine/CTCCombat.h `FABLE_RETAIL_CTCCOMBAT_FRAMEUPDATE`: `private: virtual void FrameUpdate(); void UpdateCombatTimers(); void UpdateFlourishParticles(); public:`.
- pin_asserts: 0 to pin (every assert in the three headers is already `FABLE_STATIC_ASSERT_AT`). No new macro name existed before (grep).
- Includers: evidence/includers/*.txt (closure of the five HP38 headers, 203 rows; CTCHeroExperience 88, CTCInventoryExperience 65, CTCCombat 80).
- equiv_check (evidence/equiv): real tree 0 / 203 differ; token tree 203 / 203 flag (every closure row reaches a tokened header).
- Includer sample (evidence/includers/sample_objeq.txt): 11 rows, sibling opt-in definers first (MULTISTRIKE 0x006D8790 / 0x006D8830,
  SPENDVALUES 0x00574576, ABILITYLIST 0x00736640 / 0x0078CD80, RTTI_DECLS 0x004E2865, PASS29 0x007808B0, plus 0x005746F7, 0x007331A0,
  0x006D6570, 0x00780D80), compiled HEAD v overlay: 11 / 11 SYMS_EQUAL SECTIONS_EQUAL.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only): non-strict RELOCATION_MATCH PASS 3 / 3 both sides.
  Strict: HEAD 0x006D8770 HEADER_POLICY (SHARED_HEADER_AVAILABLE CTCElectrocutedEffect), others RELOCATION_MATCH; new 3 / 3
  RELOCATION_MATCH, 0 warns (HEAD 1 warn in this unit). Not worse.
- **objects** (objcmp/, syms/, SUMMARY_objects.txt): leaves raw-equal 25 / 46 / 23; `.drectve` EQUAL 3 / 3; the new `// Leaf:` is a
  defined symbol of each new object (exact line match); no ??_7 / ??_G / ??_E / ??_R in any object either side. Defined / undefined
  diffs: only the self and the callee spellings (+ `__fltused` for 0x006D8770).
- **pk** (pk/; repo pk_all --leaf --tsv --merge-anon --fold-eg): no copies listed and no NEQ on either side; `# leaf` names the self.
- **callee pairs** (callee/pairs.txt; reloc_identity.check, data refs included): differential = only the respelled callees; absolute =
  every new pair's symbol is its target's self.
- **layout** (layout/spec_hp38_u1.tsv on orig/ v rows/, committed laymove.py, `complete` mode): 0x006D8770 f30 +48 = ExperienceMultiplierParam +48;
  0x00576C0B sizeof 624 = 624; 0x00736AE0 sizeof 152 = 152. All SAME_OFFSET.
- **override / ??_7** (probes/): clang `override` probe under 0x00736AE0's defines compiles; the made-up-name control fails. RHP10-7
  form (VC7.1, FableVt7Probe : CTCCombat, vt7src/): 28 slots each side = retail 0x0126724C's 28; slot 9 `?FrameUpdate@CTCBase@@UAEXXZ`
  -> `?FrameUpdate@CTCCombat@@EAEXXZ` HEAD v new; control (override line dropped) reverts slot 9 (DIFF v new). No other slot moves.
- **definer link** (link/; EXPECT stated in tools/job_u12.sh before the run): extras 0x007EC710 + 0x00899D50 (the landed rows naming
  0x006D8770) with HEAD v new unit objects (all four HP38 rows): duplicates 0 -> 0, added 0. Control (+ a second copy of the new 0x006D8770
  object): added exactly 1, `?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ`, as stated. The new set also resolves
  0x007EC710's reference to that symbol (unresolved in the HEAD set).
- **name_gate** (ng/): 0x006D8770 FAIL(6) -> PASS, 0x00576C0B FAIL(5) -> PASS, 0x00736AE0 FAIL(5) -> PASS.
- **table** (table/): witness501s control on HEAD reproduces 8 / 8 lines; derive on the new objects. TABLE_CHANGES: 5 replace (the
  `_Methods` callee lines -> PDB, same target and witness), 3 delete (`helper_6d7f20`, `base_6d7e70`, the UpdateUsableMeleeCombatAbilities
  `_Methods` line: each new pair is already tabled under another witness, NF517). apply_table --dry: misses 0, multi-target 21 = 21.
- **census** (census/old_spellings_text.txt): the dropped spellings appear only in the unit's HEAD sources and 0x006D8770's old test.
- **hash-keyed lists:** 0 lines.
- **T3:** 6 lines answered and closed (T3_CLOSED.tsv); no other line names a unit row or relocation target (grep of col 2-4 at be45d099a0).
- **tracker** (trkdiff.txt; this unit alone, relabel applied in the sandbox first (auto-re-candidates name + build_candidates Module), sandbox base =
  coordinator base l568, EXPECT.txt written first): agree_pdb 32,676 -> 32,685; the 10 moves are EXPECTED_MOVES.tsv exactly; 0x006D8770 stays
  split_fixable (n_spellings 3 -> 2, catalog -> CTCHeroExperience::ResetExperiencePickUpMultiplier); 0x00576C0B split_unknown -> split_fixable
  (n_spellings 2 = 2: stand-in self -> PDB); 0 NEW_SPLIT.

## Locks / landing
Taken at be45d099a0 with the marker absent (LOCKS.txt); released at hand-back. Before hand-back: orig/ (sources + tests) cmp-equal to the
repo and the three header bases unchanged at be45d099a0. land_check pre (evidence/land_check_pre.txt): screen OK; stops at holds only because
the HP38 claim line is still `claimed` (the coordinator sets it). Overlay note: the vland / objects / name_gate grades ran with the overlay
root at HEADERS/ while the files sat at HEADERS/engine/; they now sit at HEADERS/rebuild/include/engine/ (same bytes). **Only HEADERS_hp38_u1.diff
lands with this unit** (hp38_u2's two headers are held).
