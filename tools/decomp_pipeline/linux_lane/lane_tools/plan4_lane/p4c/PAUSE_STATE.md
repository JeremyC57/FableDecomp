# Agent C (PLAN5 lane C) pause state, round 7, 2026-12-17

Round-6 note: PAUSE_STATE_round6.md (earlier: _round5.._round1). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-7 scripts: gate7.sh / dry7.sh / dry_check7.sh / reset7.sh (worktree $S/wt_p4c7, removed at pause; recreate:
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c7 origin/FullDecomp`; for round 8 sed s/wt_p4c7/wt_p4c8/ and 7->8 in script names).
Run gates under $S/gate_slot.sh, in background. Before picking records: `python3 tools/decomp_pipeline/naming_status.py --out $S/p4c/open_now`.
Work dirs: $S/p4c/r7 (P5C_C3_3: C3.tsv, edit.sh, build.sh, xref.py = retail/Ego_r PE data-xref scanner), $S/p4c/dm (P5C_DM_1: xform.py
GetDef_<addr> -> member template GetDef<T> transformer, recs.tsv = all 69 CDefinitionManager unit records, clash_rows.txt, d/gate1/STRONGDEF.txt).
Binaries: retail $S/dl/game/Fable The Lost Chapters/Fable.exe, Ego_r $S/dl/debug_owner/ego_r.exe.

## Round 7 kits
| kit | base gated | rows | moves | status |
|---|---|---|---|---|
| P5C_C3_3 | 091ee18f60 | 7 | 10 (013d2890, 013984d0 -> agree_pdb; 01399d44, 0137cdf0/fc, 0137ce08, 013d2e08 -> agree_descriptive; 013893b8/c4/d0 - -> agree_unverified) | handed to coordinator |
| P5C_DM_1 | 24c1b905f1 | 24 | 24 split_fixable -> agree_pdb (GetDef self rows) | queued 3fcc3fce05 |

## Rulings received (round 7)
- 013984d0 GUseSegmentationPhysics: empty basis (one-PDB name; placement via Ego_r PDB-named setter/reader) approved.
- 01382998 g_TradeSkillAttitudeScale: wait until S2_SIZE2 lands (binders 007735d0 / 00773790 in it); then respell 00773790 to non-const `float` (.data init 0.84, no writer), descriptive line best-evidence:behaviour.
- P4A_C7I landed 215a528c4b: shared rows 0x008E0780 / 0x0090FB60 / 0x00BFD290 free (base >= 215a528c4b).
- DM clash rows (U228 route): a caller with a strong `template <>` specialization drops it and takes the instance from the shared
  engine/CDefinitionManager.h member template (pick-any copy of the home, via the S2_SUBDEF-4 helper); a caller with a differing stand-in
  body becomes an Option S thin row or takes the header's body (IDENTICAL). One kit only if >=5 moves in one build round; else T3_ADD one
  line per clashing caller citing STRONGDEF.txt and move on.

## Queue (next)
1. CDefinitionManager DM_2: the 18 clash rows (clash_rows.txt; callers in d/gate1/STRONGDEF.txt, 34 CLASH lines) by the ruling above.
2. 006b2660 / 00cde280 + callers 006b1900 / 00ec2240 (define and call the stand-in; make them the template, class CDefPointer<const T>).
3. B6d GetDef rows 0056d0c0 005c0c99 0078b230 007c3a60 007cd760 0083cfa0: self respell via xform.py plus each caller's local spelling
   (0069a010/0069a1a0, 005c024a, 008c0900, 007c3040, 008e6690, 0083cc10). C7/C10/C11 GetDef targets are NOT in a PDB set (decisions_check).
4. C3 left: 01382998 (above); 013ca868, 013ca8a0, 013ca9f8, 013b8b04, 0129ba48 (type/scope changes); T3 013bae1b / 013bae1c / 013833d8.
5. Then the next units by size (_$E2 64, pair<> 43, sort_heap<> 39, CIntelligentPointer<> 38, GetSubDef<> 37, ...), B7 0125FEE4 + 006E1F80 + 00B0F670.

## Lessons (round 7)
- The gate (gate7) leaves the kit applied in the worktree; reset before hand edits (build.sh does).
- Heredoc + regex: quote the heredoc ('EOF') when the Python holds `\$`.
- decisions_check: an empty basis needs the symbol itself in a PDB name set; a name known only from `dynamic initializer for 'X'` takes basis two-source:pdb-dynamic-initializer + DESCRIPTIVE line.
- DESCRIPTIVE on an address that already has a descriptive line: use `replace` with `was:<old>` in the note (delete+add trips "one address one name").
- respell_batch keeps a table line (rewitness) when another landed row references the old spelling at a different address; delete it and add the spelling at its real address instead (census pair of the referencer).
- A self respell onto a template COMDAT name can clash with landed callers that define their own copy (gate step 5 strong-definition pre-check, full gate only, not the dry run). Check callers' definitions of the target symbol before building.
- Catalog name with `_<8hex>` -> catalog_standin; fix with ORACLE_EDITS `name` lines (auto-re-candidates.tsv).
