# MC2_BKL_1: CQ_GuildTrainingScript::CBirdKiller::Main 0x00D4DEA0

Gated KIT_MC2_BKL_1_GATES_PASS on origin/FullDecomp b052c01147 (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- pk_all EQ 23, NOADDR 40, NEQ 0 (6 PK_DEBT copies object-identical to landed emitters); no-home copies: 40 listed, 0 stopping;
- vtgate2 1 object, as recorded in VT_ACCEPT.tsv; 0 LNK2005; moves 1, expected 1; header policy 0 gained warnings, 1 note.

## The row
- 0x00D4DEA0 ?Main@CBirdKiller@CQ_GuildTrainingScript@NScript@@EAEXXZ, 4404 B, RELOCATION_MATCH at the base flags (`/O2 /Oy /W3`), test PASS.
  Ego_r.pdb name; slot 1 of the entity vtable 0x012CE310 that the landed Alloc 0x00D42F40 stores. First of the 11 huge script Mains
  (MC2 large-function track). Written fresh from the retail bytes in the shape of the landed sibling CCombatApprentice::Main 0x00D4A270;
  every callee is a landed row. Second compile matched (the first had IsDistanceBetweenThingsUnder's two things swapped: retail passes the hero first).
- Inline-budget lever (line 2), landed idiom: `#pragma auto_inline(off)` on CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer,
  which retail calls (0x006E7AB0) inside the expanded movie dtors (0x00D524A0, 0x00D76030, 0x00E801A0); without it the build is 4389 B.
- PK_DEBT (EXTRA_RULES 2026-11-24): the movie dtor / deleting dtor copies are object-identical to landed 0x00D524A0's; the four
  map<CCharString,STB> copies (CCountedPointer<STB>::ReleaseData, the pair dtor, _Rb_tree::_M_erase, _Rb_tree::clear) are object-identical
  to landed 0x00D4A270's (the sibling CCombatApprentice::Main, same map). Checked with comdat_cmp before gating.
- VT_ACCEPT (logs/vt_00d4dea0.expected): slot 0 of ??_7CScriptGameResourceObjectMovieBase reads BAD only because its ??_G is the 46-byte debt
  copy above; the verdict r05 (0x00EB5D50), a11_d9c680, a11_ddd430 and MC2_FO_1 (0x00E801A0) recorded, used without asking per main's
  2026-12-19 ruling. Variants tried for the copy are the same family recorded in MC2_FO_1 (SCOPED_MOVIE_PASS33, /d2vol sweeps, inline_depth,
  /d2inlT); here the lever is required for the leaf itself (dropping it gives 4389 B), so the 46-byte copy follows.
- Header: engine/CQ_GuildTrainingScript.h gains the guarded, add-only opt-in FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_BIRDKILLER (Ego_r.pdb
  layout of CBirdKiller, 40 bytes, with the private Main / Init / OnPredicateFail declarations); no existing line changes.

## Names
- All names are PDB spellings (Ego_r CBirdKiller members, CScriptDef GUI_GoldPerBird / GUI_BirdGoldBonus); locals markers / bird / answer /
  conversation are descriptive. No NAME_FIXES. The landed sibling rows (Alloc / Init / OnPredicateFail / GetParentScript / ??_G / OnPersist)
  still use local CBirdKiller models; they can opt into the new header block later (cosmetic).

## Landing
- Queue subject: `land: MC2_BKL_1, the guild bird killer's main loop gets its body, 1 row (missing-code kit MC2_BKL_1)`
- Body: `Adds CQ_GuildTrainingScript::CBirdKiller::Main 0x00D4DEA0 (Ego_r): spawning the guild sparrows at the bird markers, the help and question lines, the gulls intro cut-scene, paying gold per bird handed in and the bonus at seven, RELOCATION_MATCH with a passing test. The header gains the CBirdKiller layout as a guarded opt-in.`
