# run longfind2 (agent NFB17, 2026-12-09; NFB16's draft finished): 6 long-key find binders onto the member-template find (D-NFB16-4, part 1)

6 binder-only ports, all ACCEPT, self unchanged. Every row was already on stlport/fable_map.h; each one now defines an existing find opt-in
before its includes, so it calls (or emits its pick-any copy of) the STLport member-template find that longfind1 gave the self:

| row | binder | self called | macro (existing, no header change) |
|---|---|---|---|
| 0x00801920 | CTCIdleScheduler::RegisterIdleStateGroup | 0x008014F0 map<EIdleStateGroup,long> | FABLE_RETAIL_STLP_TREE_CONSTFIND -> FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY |
| 0x0055F3B0 | CTCHeroOnlineScoreboard::UpdateScoreForActivity | 0x00566F50 map<EOnlineScoreboardActivity,float> | + FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE |
| 0x007735D0 | CTCShop::GetAttitudeBuyPriceMultiplier | 0x00701FC0 map<EOpinionAttitudeType,float> | + FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE |
| 0x00773790 | CTCShop::GetAttitudeSellPriceMultiplier | 0x00701FC0 | + FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE |
| 0x008028D0 | `anonymous namespace'::GetTargetingRangeForTargetType | 0x007F9830 map<ETargetingType,float> | + FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE |
| 0x00802B60 | `anonymous namespace'::GetTargetingRangeForTarget | 0x007F9830 (the TU's own copy of CTargetingDef::GetTargetingRange) | + FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE |

NFB16's draft had the first four (rows unchanged apart from the comment). 0x00773790 and 0x00802B60 are new here: the census found them as the
only other objects referencing two of the deleted spellings, so each pair goes in the same run.

## Census (evidence/CENSUS.tsv)
- 383 landed sources compiled with VC7.1 (catalog CompilerFlags), nm read, 0 CLFAIL:
  - 348 that name a made-up container of the 19 lines, a member or type of these trees together with a find call;
  - plus the full transitive includer closure of engine/CTargetingDef.h (28 sources; its inline GetTargetingRange calls find);
  - plus every row that owns a retail call site of the 14 finds (longfind1 evidence/CALLERS.tsv).
- Each of the 19 binder lines is referenced by exactly the binder rows of longfind1's BINDERS.tsv, plus:
  - 0x00773790 for the EOpinionAttitudeType line;
  - 0x00802B60 for the ETargetingType line.
- The 4 non-template `?find@?$_Rb_tree@...` lines this run deletes have no other referencing object.
- The other 15 lines stay; their binders are local-model ports (later sub-runs or DEBT).
- Retail call sites that map to no binder spelling:
  - 0x006C606A (0x006C6040) already defines the template find. Its row is on fable_map.h with FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE.
  - 0x006C7D0B, 0x007F988B / 0x007F98B1 and the `call find` forwarders: their rows reference nothing bound to these addresses.

## Tables
- TABLE_CHANGES: 4 deletes plus 4 adds, one per (symbol, target).
  - Each delete is the non-template const / non-const `?find@?$_Rb_tree@...` spelling. Targets 0x008014F0, 0x00566F50, 0x00701FC0, 0x007F9830.
  - Each add is the longfind1 self spelling at the same target, witnessed by a row of this run: 0x00801920, 0x0055F3B0, 0x007735D0, 0x008028D0.
  - Old witnesses of the deleted lines: 0x00801920, 0x0055F3B0, 0x007735D0, 0x008028D0.
- SELF_SYMBOLS / HAND_TABLE_CHANGES / relabel / T3_PULL / CATALOG_CHANGES: none (headers only). No `// Flags:` line changed.

## Grades (evidence/GRADE_*.txt)
- HEAD ns / st: 6 RELOCATION_MATCH PASS. New ns / st: 6 RELOCATION_MATCH PASS.
- After-tables sandbox (this run's tables applied): ns / st 6 RELOCATION_MATCH PASS.
- The one WARN RELOC_NAME on 0x0055F3B0 (the nested-enum label compare) is also at HEAD.
- Strict is identical to HEAD, so no R-NFB11-3 exception is needed.

## Other gates
- relsym:
  - Against HEAD's tables (RELSYM.txt), 4 UNDEF problems: the template spellings, not bound yet.
  - With the after tables (RELSYM_after.txt), 0 problems. RELSYM_HEAD.txt has 0.
- pk_all new v HEAD (pk_new_*.tsv): same verdict counts per object; no new NEQ. The gained symbols are:
  - the template find (D, the pick-any copy in 0x00801920 / 0x0055F3B0);
  - the TU-path anonymous-namespace hash of the TU's GetTargetingRange copy (0x008028D0 / 0x00802B60).
- Post simulation (POST_SIM.txt): 0 holds.
  - The leafref NEQs (GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CShopDef> 0x005130A0) are HEAD's and are not in this run's tables.
  - The two `leaf-line BAD` lines are the anonymous-namespace hash (path-dependent; pk merges it).
- ppcheck: 6 same. vtgate2 / vtmi: GATE2 OK new and HEAD. purity: genuine / genuine.
- Witness (evidence/witness/): control 14 / 14 reproduced. Derive: every find pair is bound after the adds.
  - The one `missing_anon` pair is 0x00802B60's call of the anonymous GetTargetingRangeForTargetType, through a path hash. It is pre-existing.
- land_check pre: screen OK, stops at the claim check. lcrest: holds / results / stale OK, PASS.
- Tracker (trkrun): 1 move, 0x00566F50 split_unknown -> agree_std.
  - 0x008014F0 / 0x00701FC0 / 0x007F9830 stay split_unknown. Their made-up binder lines remain: CWeightMap 0x00801A50; CToleranceMap 0x00701940;
    CDistanceMap 0x007F98E0 and CTargetingRangeMap 0x00802890.

## reloc_bindings lines deleted
- `?find@?$_Rb_tree@W4EIdleStateGroup@@...QBE...` -> 008014f0 (witness 00801920)
- `?find@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@...QAE...` -> 00566f50 (witness 0055f3b0)
- `?find@?$_Rb_tree@W4EOpinionAttitudeType@@...QBE...` -> 00701fc0 (witness 007735d0)
- `?find@?$_Rb_tree@W4ETargetingType@@...QBE...` -> 007f9830 (witness 008028d0)
(full spellings in TABLE_CHANGES.tsv)
