# Landing p31 (2026-11-29): Codex pass 31, 8 of 57 reserved rows, the common header patch

Codex's pass 31 hand-back (57 rows reserved CODEX31 in `pending/2026-11-28_codex_pass31/`) was verified by agent C31L in a sandbox
and landed by the coordinator on the pass 30 route. Codex's stage column ordered the work; this repo's gates decided.

## What landed
- **Headers:** Codex's common patch (`hdr/PATCHES.json`, 175 records): 84 changed and 17 new headers under `rebuild/include`
  (SalFrame.h, the 18th new header, stays out with 0x00C6B260). Every base matched its recorded SHA-256; the result equals Codex's
  `final/` except 23 `FABLE_STATIC_ASSERT` pins in 6 headers that `lane_merge/pin_asserts.py` moved. All grades and the equivalence
  run used the pinned tree. No `__asm` / `naked` / `_emit`. Record 85 (CQ_OpeningGraveyardSecretPassageScript.h) carried a
  mojibake en dash; it was applied re-decoded and the file is clean UTF-8.
- **Equivalence:** over the includer closure, exactly 4 landed rows change input (`logs/equivalence_coordinator.tsv`): 0x0047756C
  and 0x00477964 (sources), and the tests of 0x0064E978 and 0x0064AE80. All 4 have byte-identical objects and equal symbols. The planted-token
  control flagged 20 of 20 (`logs/equivalence_control.tsv`).
- **7 rows by vland:** 0x00B2FD60 CEngineCamera::SetupGamut, 0x009FDBA0 CGraphicInfoFrame::UploadToVolumeTexture,
  0x00BC9B30 CEngineTreeFilerBase::FindNode (MATCH), 0x00BE3970 CLandscapePatchTesselator::TesselateEdge,
  0x00BE4660 / 0x00BE4FE0 CWaterPatchTesselatorBase<...>::TesselateEdge, 0x00A475C0 CNavigatorBase::FindNearestNavigableNode.
  Oracles were cut again from Fable.exe; they matched C31L's and the hand-out lengths.
- **3 units by land_scripted** (batches `2026-11-29_landing_c31_viewport`, `_weathervane` and `_stripifier`):
  - **viewport:** 0x009BEF80 CDisplayManager::SetViewport, the eighth reserved row, replaces the landed asm_bake row. It is now plain C++; the catalog
    `Grade = 'asm_bake'` is gone and PassPattern is `009bef80_TEST PASS`. Also in the unit: 0x009C1220 boost::scoped_ptr<CRenderManager>::get
    (one-source FableWin, registered in descriptive_names.tsv), 0x00A0AAC0 CRenderManagerCore::OnPostViewportChanged (name in Ego_r and FableWin; the 1-byte body cannot identify it, so the address rests on the 0x009BEF80 call site;
    its old best-guess line `CRenderManager::OnViewportChanged` was removed from descriptive_names.tsv) and 0x00B869A0.
  - **weather-vane:** 0x00732D00.
  - **stripifier:** 0x009B4A20 and 0x00F3B970. The binder 0x00F3D830 was re-booked in T3_PORT_QUEUE (c31 line).
- T3 lines closed by hand: nf313 (0x009BEF80, with 0x00B869A0 in the line), nf418 (0x00732D00) and nf309 (0x00F3B970) (`logs/t3_closed.tsv`).
- Catalog relabels: 0x00A0AAC0 (`_global::Nop_ret0_00a0aac0`) and 0x009C1220 (`sub_009c1220`, module `_gapscan`) now carry
  their names in auto-re-candidates.tsv, functions.tsv and build_candidates.ps1.

## Checks
- Regrade from the repo of the 18 changed rows (7 vland, 7 unit, 4 equivalence): all MATCH / RELOCATION_MATCH with tests passing
  (`logs/recheck_from_repo.txt`).
- Tracker: agree_pdb 31,396 to 31,402, 0 new splits, 0 catalog stand-ins. 0x009BEF80 stays split_fixable: 3 spellings, narrowed
  as expected; its callers are T1 work.
- Coordinator checks: bindings 1 known (NullCoord), funclets 0 broken, S units 0 failed, descriptive names 0 FAIL.

## Held: 49 rows stay reserved CODEX31
Each row's gate is in `pending/2026-11-28_codex_pass31/RESERVED.tsv` and `handback/VERDICTS.tsv`.

| Gate | Rows | Detail |
|---|---:|---|
| primary differs | 17 | regraded once, still DIFFER |
| strong duplicate (LNK2005) | 11 | against landed rows' strong definitions of header-inline functions. Port those definers onto headers first (RULINGS_NEEDED, R3 debt). |
| tracker | 6 | new splits that only Codex's ungranted companions fix: 0x006E3B90, 0x008D5AA0, 0x00850A80, 0x009F57A0, 0x00A19430, 0x009A2000 |
| pk_all | 5 | an NEQ copy. 0x00E93EB0's only NEQ is a table-bound copy that may be mis-bound: a ruling. |
| purity | 3 | includes 0x00C6B260 |
| bounds | 3 | 0x00931390, 0x00795300, 0x00C72200 |
| unit / grade, tracker / name, reloc identity, overlay | 1 each | the camera's registered_camera overlay is not in the header set |

## Owner items
- **Bounds:** the catalog has nothing at 0x009322B0 (19 B), 0x00797740 (14 B), 0x00797750 (11 B) or 0x00C724F0 (18 B). Adding those
  entries lets 0x00931390 drop to 3,863 B, 0x00795300 to 9,268 B and 0x00C72200 to 741 B. The three rows also have other holds.
- **0x00C6B260** (Codex: "approved original SIMD"): held under ASM_RULES rule 3.2. The `// Retail-asm:` line cites addresses but no
  instruction, so purity.py grades it naked_asm. It has no dual-path test, only 8 of 10 intrinsic attempts are recorded, and its
  name is not registered.
- **0x00B4D370** (verified) is an Option S thin row on Codex's rewrite of the landed owner 0x00B4B8B0. It lands with that owner unit
  and the binders 0x00788AEF / 0x00C0B130, in a later pass.

## Files
`handback/` holds C31L's verdicts, notes, rulings, catalog and evidence (grades, link definers, pk_all, tracker and unit diffs; no
retail or donor bytes). `logs/` holds the coordinator's regrade, equivalence and T3 records.

## p31b (2026-11-29, coordinator): 0x00931390 and its bounds fix
- **Catalog addition 0x009322B0** (19 B) in functions.tsv: `operator!=<CThingBuilding>(CIntelligentPointer<CThingBuilding> const&,
  CBaseObject const*)`. Its identity: FableWin.pdb names it in ai_state_group_minion_react_to_criminal.obj right after Update, retail
  puts it nine alignment bytes after Update's return, and the body is GetPItem then compare with edx. Ego_r inlines it. Retail has no
  caller of it (no call, jump or dword reference), and our Update TU inlines that overload, so it emits no copy: the row stays open (not
  landed). That needs a reason VC7.1 emits it out of line.
- **0x00931390** CAIStateGroup_MinionReactToCriminal::Update landed at the corrected 3,863 B: RELOCATION_MATCH, test PASS. The oracle
  was re-cut from Fable.exe and equals C31L's. Its calls to 0x0082DE20 / 0x0082DD90 spell the PDB names IsLocked / IsLockable, which
  0x00926C50 already spells (no new split).
- **The 11 minion sort respells** (batch `2026-11-29_landing_c31_minion`, one unit) take the const CThing* spellings. The sources were
  unchanged at HEAD since the package was built. There were 10 table deletes and 9 adds: apply_table writes nothing when a line misses,
  and land_scripted's first try missed on one duplicate add, so the table was applied again without it.
- **0x0097DF60** CAIStateGroupBase::AIAction_PerformActionTargetFace was retyped (batch `2026-11-29_landing_c31_targetface`) to the PDB
  signature (Ego_r + FableWin), because 0x00931390 spells the PDB name and the self was a stand-in:
  - the shared CIntelligentPointer<const CThing> (opt-ins ASSIGN + ASSIGN_DIRECT), a const CCreatureActionBase& action, protected;
  - checks: the 470 B function is byte-identical; strict HEADER_POLICY on HEAD and new (no worse); no other spelling in landed code;
    0 link duplicates against the landed ??4 / ??_G rows (0x005ED300, 0x0048A4F0).
- Tracker: agree_pdb 31,402 -> 31,406, split_unknown 6,207 -> 6,204, 0 new splits.
- **Owner (2026-11-29): "you can unlock any codex rows. codex cannot do work right now".** RESERVED.tsv: 47 rows are released to
  Claude agents. The 8 wave-2 rows (0x006E3B90, 0x008D5AA0, 0x009A2000, 0x009F57A0, 0x00A19430, 0x00850A80, 0x00B4D370, 0x00879900) are
  with agent C31W.

## p31c (2026-11-29): the purity rows and Codex wave 2 (agent C31W)
- **0x006E5A00** CScriptConversation::FrameUpdate and **0x00988E80** CShaderRenderManager::UpdateLocalisedSphereMapping landed as
  `retail_asm`. Their code was already right: each lacked a valid `// Retail-asm:` line for the shared helper it calls.
  - 0x006E5A00: added a line citing the GFFloatToLongCeil block, `fld ; fadd ; fistp dword ; fild ; fsub` at 0x006E5E63 and 0x006E5F68.
  - 0x00988E80: rewrote its line to cite the SSE multiply at 0x00988ED3 (`movaps`, `shufps`, `mulps`, `addps`).
  - Checks: RELOCATION_MATCH with tests passing, 0 link duplicates against the landed definers (0x0040F020, 0x004365B0), and pk_all
    no NEQ copy (9 EQ / 50 unbound; 9 unbound).
  - 0x006E5A00's 3 new splits closed with Codex's companions (batch `2026-11-29_landing_c31_conversation`): 0x006E55B0
    GetCurrentSpeaker, 0x006E55D0 GetCurrentListener (catalog relabel from `_unattributed::GetAttachedItem`), 0x006E5600 IsValid.
    Their sources were unchanged at HEAD since the package was built.
  - The 0x006E55B0 PassPattern went from `SPEAKER_OK` to `006e55b0_TEST PASS` (its new test).
- **C31W (wave 2, `handback_w2/`):** 2 of 10 land, 8 held (VERDICTS.tsv).
  - **0x006E3B90** CTCTalk::Update with the talk unit (batch `2026-11-29_landing_c31w_talk`): 0x006E4950, 0x006E4F30, 0x006E5100
    and 0x006E5390 were respelled onto vector<CAnimInit>.
  - **0x00B4D370** CEngineShadowRenderer::UpdateShadowSpace landed as an Option S thin row with the shadow unit (batch
    `2026-11-29_landing_c31w_shadow`): Codex's owner rewrite 0x00B4B8B0 (`/d2inlT314`), plus 0x00788AEF (relabelled
    CTCMeleeTrap::UpdateStrikeAction, Ego_r + FableWin; flags `/O1`; PassPattern `00788aef_TEST PASS`) and 0x00C0B130.
    The stand-in data names `?g_someConst@@3MA`, `_kMinPitch` and `_kMaxPitch` lost their bindings; the binders now bind retail's float
    literals.
  - Held: 0x008D5AA0 (LNK2005 on ReleaseMissile inside its own unit), 0x009A2000 (needs a 0x0122A610 respell and the font module),
    0x009F57A0 / 0x00A19430 / 0x00850A80 (binder splits with no packaged companion), 0x00879900 (pk_all NEQ and the camera overlay).
- Tracker after p31c: agree_pdb 31,411, 0 new splits. The coordinator checks are clean (S units 206, 0 failed).
- **Extra gates run before the p31c commit (advisor).**
  - C31W's rowcheck on 0x00931390, 0x0097DF60, 0x006E5A00 and 0x00988E80: pk_all found no NEQ copy (34 / 6 / 9 / 0 EQ, the rest
    unbound), vftables OK, and no strong duplicate against landed rows.
  - The int overload `??$?9VCThingBuilding..H@Z` that the Update TU emits has no retail address. That is the lead for 0x009322B0: one
    comparison in the source may resolve to the wrong overload.
  - The one strong definition the Update object exports, `OrderByHeight2`, lives at **0x00930D90**, which was also uncatalogued. It is now
    catalogued and landed as an Option S thin row on 0x00931390 (42 B, RELOCATION_MATCH, test PASS, strict leaf). Both PDBs name it in
    this object, and Update takes its address at 0x00931502.
- **ASM_RULES rule 4:** each purity row now cites the helper's attempt table, as the landed siblings do (0x00989230 for the SSE
  helper, 0x00750E30's 30 + 10 ladder for GFFloatToLongCeil).
- **Regrade from the repo** of the 17 rows changed in p31b / p31c: all RELOCATION_MATCH with tests passing.
- **Open leads (coordinator, not landed).**
  - **0x009322B0:**
    - VC7.1 emits out-of-line copies of inline operators it never calls: our Update object carries the uncalled `int` overload.
      So retail's uncalled pointer overload at 0x009322B0 means retail's Update used `operator!=(CIntelligentPointer const&,
      CBaseObject const*)` somewhere.
    - Rewriting line 216 as `PHome != thing_in` (with the COMPARE_ITEM_NE opt-in) emits that copy, but Update then differs
      (3863 v 3863 bytes). The comparison is another site, or the opt-in body needs retail's operand order.
  - **0x00797740 / 0x00797750** (no callers; 14 B `*ret = (*this)->left`, 11 B `*ret = *this`): the STLport `begin()` / `end()`
    pattern of a tree or vector in tc_unholy_power.obj. Which container is ambiguous, so they are not catalogued yet.
  - **0x00C724F0** (two `.rdata` references, `*out = this->+0x30; return 0`, `ret 8`): a stdcall interface getter beside
    0x00C72200 (the audio voice).
- **Correction (2026-11-29, after the owner asked "did you check the updated catalog"):** the bounds catalog items were not owner items.
  The repo already holds the boundary analysis: `rebuild/manifest/manifest-gaps.tsv`,
  `pending/never_attempted/UNLISTED_STARTS.tsv` / `EXTENTS.tsv` (0x00795300 SPLIT at 9268 + unlisted 0x00797740; 0x00931390 SPLIT at
  3863 + unlisted 0x009322B0), `rebuild/candidates/manual/BOUNDS_FIX.tsv` (0x00C72200 -> 741, next getter 0x00C724F0). Account B
  catalogues such starts itself in `rebuild/manifest/boundary-starts.tsv` + functions.tsv (`tools: catalogue ...`, e.g. 0x00733090..0x007330E0).
  Done here the same way:
  - 0x00930D90 and 0x009322B0 added to boundary-starts.tsv; functions.tsv source `boundary`.
  - Newly catalogued: 0x00797740 / 0x00797750 / 0x00C724F0, as `FUN_` stand-ins with evidence. 0x00C724F0 is the last slot of the two
    audio-source tables at 0x012B8D14 / 0x012BEE8C.
  - BOUNDS_FIX.tsv gains the 0x00795300 -> 9268 line, and UNMATCHED_ROWS lengths are 9268 / 741.
  - B's 2026-11-24 notes (`pending/2026-11-24_acctB_b24/progress/00931390/NOTES.md`) already had the 0x009322B0 lead. Its form
    `PHome != tracker->GetPThingInside()` also DIFFERs on the now-matching source (second try; stopped per the loop rule).
