# Naming kit n06: 30 split_fixable addresses where the binders differed from the PDB self only in access / const letters (36 binder rows respelt)

Staged and gated; nothing landed. RULINGS Q6 step 2 (split_fixable). This is the tracker's T1 `access` family, where the PDB spelling is the
landed self of the target and only callers bind another spelling. In-place respell of 36 landed rows (`OWNERS.tsv`); no new row; 30 table deletes.

## Method (`access_batch.py`, kept here as the record; `TARGETS.tsv` lists every target with its binders and outcome)
1. **Screen.** The tracker's OPEN.tsv `split_fixable / T1 / access` lines (52 targets, at the tracker run on this HEAD). A binder spelling X
   qualifies only when it differs from the PDB spelling P in the letters after `@@`: private / protected / public, const, static access.
   Virtual / non-virtual differences (`U` v `Q`, 9 targets) are left: they change the model's vftable and are ports.
2. **Binder sets.** Taken by object truth: the census cache's (symbol, target) pairs of every landed row, not the table's first witness.
3. **Edit.** The member's declaration inside the binder's own local class: the access label (`private: ... public:` around it) and/or
   ` const`, with a trailing comment naming the PDB spelling. Two rows, 0x004BE4E0 and 0x007079E0, were edited by hand because their class
   bodies also hold an inline call to the member.
4. **Proof.** Each edit was kept only when the recompiled object equals the HEAD object under X -> P (`objeq_rename.py`: symbol table,
   section bytes, relocations). The gate repeats this as step 7c over `RENAME.tsv` (column 3 = owner).
5. **Table.** For each (X, target) whose every binder is respelt, the X line is deleted (`TABLE_CHANGES.tsv`). The address then has one
   spelling, the PDB self.

Names: every new spelling is the landed self's, which the tracker reads as a PDB name (Ego_r / FableWin / Ego_d sets). The
access / const letters come from the PDB.

## Left for later (`TARGETS.tsv` state `left`; 22 targets)
- **Virtual / non-virtual (9).** CCombatActionBase::FrameUpdate, CTCTavernGame(CardBase)::FrameUpdate, CDiskFileWin32::Write,
  CEnginePrimitiveManager::FrameEnd, CPSCSplineBase::DatabaseSerialise, CBankFileAsync::OpenFileReadWrite,
  CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask, CKeyboardDX / CMouseDX::SetExclusiveMode. Retail calls them non-virtually
  (`Base::F()`), so the respell is a model port.
- **Does not compile after the edit (8).** A private / protected member is called from a row whose local model makes the caller a
  non-member: C3DMeshInfo::RemoveLOD, CEnginePrimitiveOcclusionInfo::ClearHandles, CMap::GetThemeSizeZAt / GetThemeMinCameraSizeZOffsetAt,
  CTCBase::GetPLocalSeed, CTCInventory::GetQuickAccessNextFreeSlot. These callers' classes need checking first; the access letter itself
  is the PDB's.
- **Same-TU callee copy (2).** CFrontEndManager::GetProfileNames (binder 0x00599D5C) and CTCSoundPlayer::GetPotentialCriteriaStrings
  (0x0066BDF0): the edit was byte-equal, but each row defines the callee's body in its own TU, a pick-any copy that reads NEQ at HEAD under
  the old spelling. The gate counts it as gained under the new name, so the copy needs its own fix first.
- **Rows with no full `// Leaf:` line (20 owners).** These gained one (the landed self, as `self_symbols.tsv` records it): the strict-leaf
  grade needs a mangled leaf. 0x00927C80 also gained `// Flags: /Oa` (its catalog flag), since c32book's flag check reads the source line.
- **Member not declared in the binder's own source (3).** CGenericVarRef::ReadFromParserAs* (0x00A63FC0) and
  CThingBuilding::GetIsAvailableForResidency (0x00502E90): the declaration lives in a shared header and needs an opt-in.

## Gates (`land_check.sh` = r10's gate + 7c + 7d; last line `ADV_N06_GATES_PASS`; results `logs/land_check.log`)
- Regrade of the 36 owners (strict leaf; strict headers except the `HDR_AS_HEAD.txt` rows, which read HEADER_POLICY at HEAD too from their
  local models) and tests PASS.
- Byte purity, pk_all (no NEQ gained), vtgate2, **7c** rename equality per owner, owner link.
- Residual-binder census (0), tracker moves == `EXPECTED_MOVES.tsv` (30 addresses split_fixable -> agree_pdb), booking. Changes `reloc_bindings.tsv` (30 deletes).

## Landing
Independent of n01-n05 (disjoint rows).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n06 \
      "land: 36 callers bind 30 functions with their PDB access and const letters, closing 30 split_fixable addresses (naming kit n06)" \
      "Naming step 3, T1 access family: declarations respelt in the binders' local models; bytes and relocations equal under the rename."
