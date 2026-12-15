# Naming kit n04: the three remaining WITNESS_WRONG_SELF callers bind their callees by the landed PDB selves (SmearedLine, ClearHighlighted, RemoveDeedStillSearchingForWitnesses)

Staged and gated; nothing landed. In-place respell of three landed rows (`OWNERS.tsv`); no new row, no table change. Audit lines:
`../t03/CALLEE_IDENTITY_AUDIT.tsv`, the WITNESS_WRONG_SELF lines. The fourth line, 0x006A0C50, is kit n03.

The audit's verdict is rule-based: the self is a PDB name, so the witness is taken to be wrong. Each line was settled again from the
callee's body before choosing a side. In all three the landed self is right and the witness is wrong.

## 0x0080E5D0 ForEachIf<..., CApplyAdditionalExplosiveImpulseIfInsideSmearedLine> (was ...IfInsideRing)
- **Callee 0x0080DA50 is SmearedLine::operator().** It calls 0x008F5B50 and tests one radius at +0x18, after two C3DVectors. The Ring
  body 0x0080DB70 tests two radii at +0xC / +0x10. The PDB constructors agree: SmearedLine `(const C3DVector&, const C3DVector&, float)`,
  Ring `(const C3DVector&, float, float)`.
- **Order.** Ego_r orders SmearedLine 0x00809720 then Ring 0x00809860, which is retail 0x0080DA50 then 0x0080DB70.
- **Landed self.** The self at 0x0080DA50 is `??RCApplyAdditionalExplosiveImpulseIfInsideSmearedLine@@QBEXPAVCThing@@@Z` (Ego_r + FableWin).
- **The functor too.** The row passes a 0x1C-byte functor by value (`ret 20h`): SmearedLine's two vectors and a radius. Its twin 0x0080E530,
  the real Ring instance, passes 0x14. So the template instance itself is the SmearedLine one: the row's self changes with its callee
  (`SELF_SYMBOLS.tsv`, `RENAMED.tsv`).
- **Change.** The local functor class is renamed (5 occurrences), with a name-fix comment.

## 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw calls ClearHighlighted (was ClearMeshEffect)
- **Bytes.** Retail 0x004BFFC0 is `jmp 0x004BFE20`: ClearHighlighted, the five-byte forwarder to ClearMeshEffect. The landed self is
  `?ClearHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z` (Ego_r + FableWin); ClearMeshEffect is 0x004BFE20.
- **Ordering.** Ego_r orders ClearMeshEffect 0x004C5200 before ClearHighlighted 0x004C57B0.
- **Other callers.** Ten other landed callers already bind ClearHighlighted at 0x004BFFC0.
- **Why the row named the wrong function.** It used `engine/NGraphicAppearance_CTCGraphicAppearance.h`'s ORIGINAL_CURSOR_HELPERS opt-in,
  whose inline ClearHighlighted body expands to a ClearMeshEffect call. The call is relocation-masked, so the row matched while naming
  0x004BFE20's function at 0x004BFFC0.
- **Change.** The row selects the header's other existing branch instead, `FABLE_RETAIL_CARD_HIGHLIGHT_UPDATE_PASS32` (ClearHighlighted
  declared out of line, as retail calls it). No header change.
- **Proof.** The object no longer emits the inline ClearHighlighted pick-any COMDAT; row 0x004BFFC0 still emits it. So step 7d
  (`LEAFEQ.tsv`) proves the graded Draw COMDAT equal under {ClearMeshEffect -> ClearHighlighted}: 2223 bytes, 98 relocations.

## 0x007846B0 CTCCreatureGroupBoastingCrowd::OnHeroLeaveBoastingArea calls RemoveDeedStillSearchingForWitnesses (was RemoveDeed)
- **Bodies.** 0x006C5920 stamps the deed's frame (+0x14), clears its +0x21 flag and unlinks the handle from the list at +0x18,
  `OpinionDeedsSearchingForWitnesses` (Ego_r layout). 0x006C59E0 deletes the deed and erases it from `OpinionDeedMap`: the full RemoveDeed.
- **Order.** Retail 0x006C5920 / 0x006C59A0 Decriminalise / 0x006C59E0 / 0x006C5A50 SetCrimeDeedReportedToVillage is exactly FableWin.pdb's
  order: RemoveDeedStillSearchingForWitnesses, Decriminalise, RemoveDeed, SetCrimeDeedReportedToVillage. Ego_r's release order differs
  (RemoveDeed, SetCrimeDeedReportedToVillage, RemoveDeedStillSearchingForWitnesses), so it was not used.
- **Landed self.** The self at 0x006C5920 is RemoveDeedStillSearchingForWitnesses (both PDBs), and the table puts RemoveDeed at 0x006C59E0
  (witness 0x0065C146).
- **Change.** The row's local declaration and call are respelt.

## Gates (`land_check.sh` = r10's advisor gate + t04's 7c + 7d; last line `ADV_N04_GATES_PASS`; results `logs/land_check.log`)
- Regrade of the three owners (strict leaf; `HDR_AS_HEAD.txt` rows read HEADER_POLICY at HEAD too, from their local models), byte purity,
  pk_all (no NEQ gained) and vtgate2.
- **7c** rename equality for 0x0080E5D0 and 0x007846B0 (whole object); **7d** for 0x0064BFBA.
- Owner link, residual-binder census, tracker moves == `EXPECTED_MOVES.tsv`, booking. `reloc_bindings.tsv` unchanged.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n04 \
      "land: three callers bind SmearedLine, ClearHighlighted and RemoveDeedStillSearchingForWitnesses by their landed PDB selves (naming kit n04)" \
      "Callee-identity audit WITNESS_WRONG_SELF: each callee body confirms the landed self; bytes unchanged, relocations equal under the rename."

Metadata (0x0080E5D0): the catalog name (`ORACLE_EDITS.tsv`), the manifest label (`MANIFEST_RELABEL.tsv`) and a labels line (`LABELS.tsv`) change
`...IfInsideRing>` to `...IfInsideSmearedLine>`. Both rows gain full `// Leaf:` lines: the strict-leaf grade needs a mangled leaf, and the
anonymous-namespace one ends at `?A0x`, as vland allows.
