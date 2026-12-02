# UNITS/STAM: 0x00652FA4 NPlayerGui::CDrawQuickAccessIcons::Draw, ported (F-WM4STAM-3), Option S owner (WM4STAM round 2, 2026-12-02)

This unit applies the COORDINATOR_RULING R-WM4STAM-1 route. Land it with land_all together with UNITS/STAM_HEROSTATS (the two are
independent). Then land NEW 0x0064CCB3 with verify_and_land.

**Before landing (coordinator):**
1. **Apply CATALOG_FIELDS.tsv.** It sets CompilerFlags `/O2 /Oy /W3 /O1 /GS` on all four rows (the nf510 / nf511 format). land_scripted
   does not apply it, and recheck.py reads the flags from build_candidates.ps1. Without /O1 the owner TU has no size mode, and all four
   rows DIFFER.
2. **Two rulings (../../RULINGS_NEEDED.tsv):**
   - RN-WM4STAM-1: land_check's pk stage will flag, on each thin row, the owner TU's 7 NEQ copies as gained at table addresses (NF532-4).
   - RN-WM4STAM-2: strict vland HEADER_POLICY -> RELOC_IDENTITY on 0x00652FA4 and 0x0064546F.

## Rows (rows.txt; UNITS.tsv: owner 0x00652FA4, three Option S thin rows, kind S)
- **0x00652FA4 Draw (owner).** Ported off the row-local CDrawQuickAccessIcons onto engine/NPlayerGui_CDrawQuickAccessIcons.h.
  - FABLE_RETAIL_NPLAYERGUI_CHARGE_GRAPHIC_PASS26 plus the new add-only opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_DRAW_DECLS
    declare the private helpers.
  - The row text no longer defines any header-class inline body:
    - the sprite position constructor 0x00493AC2 is the header's FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR, with the FableWin
      three-argument CEnginePrimitive ctor (FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR);
    - CTCLight::IsActive is FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27.
  - `// Flags: /O1 /GS` with no optimize pragma. This gives the same object as /O2 plus a row-head optimize("s"): every symbol is
    raw-equal (probe p1).
  - The six leaf-referenced pick-any copies are EQ through per-type speed-body opt-ins:
    - FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27 (existing);
    - FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER (new);
    - FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY (new);
    - FABLE_RETAIL_STLP_VECTOR_CENGINEPRIMITIVEHANDLE_SPEED_BODIES (new);
    - FABLE_RETAIL_STLP_COPY_NOINLINE (existing).
- **0x00645292 DrawIcon, 0x0064546F DrawEffectAtPos, 0x00643CDA GFAnchorToBottomLeft (thin rows).** Retail compiles these in Draw's
  translation unit. Draw's frame and x87 order need all three bodies visible: declared only, it reads DIFFER 4659v4653, 21 bytes off,
  or 317 bytes off (NOTES). So the owner source defines them in retail address order, and each thin row is `// Leaf:` plus
  `#include "../src/compiled/00/65/NPlayerGuiCDrawQuickAccessIcons_Draw_00652fa4.cpp"` (the nf251 shape).
  - 0x00645292's self moves from QAE to the PDB's private AAE (Ego_r and FableWin). This closes T3 nf370.
  - `s_unit_check.py` on a mini root with CATALOG_FIELDS applied (evidence/s_unit_check.txt): OK, DEF checked.
- **CATALOG_FIELDS.tsv:** CompilerFlags `/O2 /Oy /W3 /O1 /GS` for all four rows (one object, one flag set).
- **Test:** the 0x00643CDA test is rewritten on the engine headers with the row body pasted verbatim. Its HEAD test linked the row
  object, which is now the whole Draw TU (LINK_FAIL). Four body mutations all fail (evidence/00643cda_test_mutations.txt). The other
  three rows keep their HEAD tests.

## Gates at current HEAD (04:59-05:13Z, after the 04:58 landing; no landing marker during any grade)
- **vland** (evidence/GRADES.txt):
  - Non-strict: all four RELOCATION_MATCH PASS.
  - Strict: 0x00645292 and 0x00643CDA PASS. 0x00652FA4 and 0x0064546F go from HEAD's HEADER_POLICY to RELOC_IDENTITY. The header
    policy is now met; the stricter mode then rejects pre-existing RELOC_NAME warnings, which are catalog-label disagreements HEAD
    already shows non-strict:
    - 0x0129BA3C labelled g_NormaliseEpsilon (the source spells the Ego_d name DELTA_NOTIONAL_ZERO);
    - 0x00437820 labelled `std::_Cons_val...` (the source spells the PDB GetGuildSealAlpha);
    - 0x0072C430 labelled GetAbilityAvailability (the source spells the PDB IsAbilityAvailable).
  - The warning set is a strict subset of HEAD's: 0x00652FA4 5 -> 3 (SHARED_HEADER_AVAILABLE and the derived-destructor RELOC_NAME
    go); 0x0064546F 2 -> 1. DEBT, FOLLOWUPS F-WM4STAM-8.
- **Leaf HEAD v new** (symcmp):
  - 0x0064546F and 0x00643CDA are RAW_EQUAL.
  - 0x00645292: bytes and 12 relocations equal; the self name moves QAE -> AAE.
  - 0x00652FA4: bytes equal; 2 relocations move from ??1?$CIntelligentPointer<CParticleEmitter> to ??1CBaseIntelligentPointer@@UAE@XZ.
    The other 3 of round 1's five sites are in DrawEffectAtPos, which HEAD's own 0x0064546F row already spells that way.
  - `.drectve` is equal for all four.
  - The three thin-row objects are symbol-for-symbol equal to the owner's.
- **pk_all --leaf for each leaf** (evidence/pk_new_*):
  - With the unit's table: 16 EQ, 3 EQ_AMBIG, 7 NEQ, 107 NOADDR. This was rerun at 05:2xZ on the 05:06 repo table minus the delete
    line, with FABLE_ROOT pointing at the table copy: the same output.
  - 0 leaf-referenced NEQ for every leaf.
  - The 7 NEQ are pre-existing for the owner: HEAD's 0x00652FA4 object has all 7.
  - The thin rows are a different case (evidence/pk_thin_gained.txt). Each thin row's own HEAD object held 1 to 15 copies
    (0x0064546F: 1 NEQ, the derived destructor). Its new object is the whole TU, so against its own HEAD object it gains the same 7 NEQ.
    - All 7 are at table addresses, leafref n and reach n under the thin leaves.
    - All 7 are already NEQ in HEAD's landed 0x00652FA4 object, and the definer link adds 0 pairs.
    - land_check's NF532-4 test (gained, not EQ, at a table address) will list them: RN-WM4STAM-1.
  - The only reach-y NEQ is `std::__copy<CEnginePrimitiveHandle*,...>` 0x00440260 (41 v 129, n,y under the Draw leaf; HEAD: n,y). DEBT.
  - HEAD's object had 14 NEQ. The six leaf-referenced ones are EQ, and the derived destructor is gone with the table delete.
- **Purity:** genuine for all four rows and the test (evidence/purity.txt).
- **name_gate** (evidence/name_gate_*):
  - 0x00652FA4: FAIL 8 -> 6, all remaining pre-existing: the two old LowerBound splits 0x004365B0 / 0x0040F020 (R-WFM4-4), the three
    catalog RELOC_NAMEs above, and SHARED_HEADER_AVAILABLE in the HEAD test.
  - 0x00645292: HEAD FAIL (leaf not mangled) -> PASS.
  - 0x0064546F: FAIL 11 -> 10 (the HEAD test's stand-in classes, the RELOC_NAME).
  - 0x00643CDA: FAIL 3 -> PASS.
- **Definer link** (evidence/link_expect_and_results.txt, expectations written first):
  - Run U added 0 and removes HEAD's two strong pairs (DrawEffectAtPos and GFAnchorToBottomLeft defined by 0x00652FA4 and by their own
    rows).
  - Planted control UC added exactly the expected 2.
- **Table:**
  - Of the 18 lines witnessed by the unit rows, only `??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ 00a01c10
    00652fa4` no longer reproduces. TABLE_CHANGES deletes it.
  - `apply_table --dry`: delete 1, misses 0, multi-target 21 -> 21.
  - Old-spelling census: no landed object references the derived spelling (evidence/census_derived_dtor.tsv: 285 includers, round 1 at 03:43Z; no row including the particle headers landed since).
  - The QAE DrawIcon spelling appears only in 0x00645292's own self_symbols line.
- **Header closure** (evidence/header/):
  - The diff is add-only, 110 lines, every line inside an #if of a new macro; the census of the four new macros is 0.
  - Preprocess equivalence of the 21,797-row closure: see EXPECT.txt and equiv results.
  - objeq sample: 8 rows across the four headers, all symbols RAW_EQUAL.
- **Tracker** (evidence/tracker_*):
  - Stage A was run with STAM_HEROSTATS and STAM together; UNITS/STAM alone was not run. Stage A moves 0x0057A939 standin -> agree_pdb and 0x00645292 split_fixable -> agree_pdb. Both are
    narrowings; EXPECTED_MOVES.
  - Stage B (+ NEW) moves 0x0064CCB3 landed n -> y.
  - 0 new splits.
- **T3** (T3_PULL.tsv; line numbers checked against the 05:07 queue): nf370 closes; the other lines are pull_and_restore.
- **Freshness (05:21-05:26Z):**
  - No landing marker.
  - The header diff against the repo is still add-only (+20 / +31 / +45 / +10, 0 removed).
  - Since the pk table copy, the repo changed two unrelated rows (0x0054E640, 0x005546F0) and their two table lines.
    - Preprocess equivalence of those two rows, repo headers v unit headers: 0 DIFF.
    - pk rerun on the refreshed table: unchanged.
  - The owner row's line 3 comment was corrected (the sprite ctor body is now the header's). Regraded: non-strict RELOCATION_MATCH PASS,
    strict RELOC_IDENTITY as before, every symbol RAW_EQUAL to the graded object (evidence/GRADES.txt).
- **NEW 0x0064CCB3 on top of these headers:**
  - vland non-strict and strict RELOCATION_MATCH PASS.
  - pk with the unit's table: 0 NEQ.
  - name_gate FAIL (1), the old 0x004365B0 split (R-WFM4-4 DEBT).
