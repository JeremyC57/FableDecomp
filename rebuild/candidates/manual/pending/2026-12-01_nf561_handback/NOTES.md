# NF561 notes (2026-11-30 .. 2026-12-01)

Pool: 22 rows (POOL.tsv after the coordinator swapped in 8 rows for 8 NF554 nodecl rows).
- Base: tracker base1 at 14127e071e (agree_pdb 32,566, agree_std 5,338, REPO_STABLE; DATUMS.md).
- orig/ re-checked after NF560 landed: identical to the tree.
- NF559 / NF560 old spellings (r29/nf559_spellings.tsv, nf560_spellings.tsv; 20 symbols): no hit in any census object or new object of
  this hand-back (evidence/oldspell.txt).
- No repo file is newer than the base (work/newer_at_trk.txt and newer_after_trk.txt are empty); same REPO_STABLE hash.

## Verdicts (VERDICTS.tsv)
- **ported 16**, in three batches:
  - B1: the 10 NF554 slot-named rows, each onto its engine header with its PDB self.
  - B2: 0x00958CB0, 0x0055B880, 0x00661AA0.
  - B3: unit 0x00724240, covering 0x00724240 + 0x00724A90 + 0x00724A50.
  - 0x00960760 is ported pending RN561-2.
- **header_lane 1:** 0x0092D7C0 (F561-1: CTCSleep SetIsReadyToSleep opt-in; overlay probe 604/604).
- **held 5:**
  - 0x00941210: NEQ (F561-2).
  - 0x00979260 / 0x0097AAE0: RN561-1 / F561-3.
  - 0x00932990: F561-4.
  - 0x00934920: F561-5.

## Gates (every row full gates, R521-2)
Per row: VERDICTS.tsv. Per batch: batches/<b>/evidence.
- **vland non-strict:** RELOCATION_MATCH / MATCH PASS on 16/16, HEAD and new.
- **vland strict:** PASS on 13. HEADER_POLICY on 0x0091EB60, 0x00960760 and 0x00958CB0, which are HEADER_POLICY in HEAD too.
- **objcmp:** leaf raw-equal HEAD v new on 15/16.
  - 0x009365E0 differs from HEAD's object, because HEAD picks the GetInterface helper.
  - Its new leaf is instruction-identical to retail (rcmp 26/26, batches/B1/evidence/objcmp/009365e0_rcmp_retail.txt) and grades
    RELOCATION_MATCH.
- **.drectve:** EQUAL on 15/16. 0x00724240 adds one /alternatename for the std::__find_if instance. NF531-1 conditions:
  - the declaration is in stlport position_algorithms.h;
  - the RHS `?__find_if@std@@YI..` is in no table, self or source;
  - no drectve-unit T3 line exists for 0x00724A90.
- **pk:** no NEQ in any new object.
  - Every gained reach=y copy reads EQ: LowerBound 0040f020 / 004365b0 / 006804c0, and remove_copy_if 00724a50.
  - The rest are NOADDR, leaf n, reach n (R524-1).
- **Definer links** (32 HEAD census objects, work/cenlist_all.txt): unit 0 added duplicates in B1 / B2 / B3. Planted controls: 1 added
  duplicate each, as stated in EXPECT_link.txt before the link.
- **clang layout** (laymove548): every HEAD-field / header-member pair is SAME_OFFSET (evidence/layout).
  - 0x00724240's two vector members were read by hand from the clang dump; laymove cannot match a template record name.
  - 0x009365E0 and 0x0055B880 read no member.
- **Slots** (witness501s slots_obj + derive): B2 / B3 have no missing slot pair. B1 has one, from 0x0091EB60's row-local module
  vftable; it is identical in HEAD's object and was not added (F561-9).
- **Includers check:** not applicable. No header is edited; 0x0092D7C0's header change is a header_lane follow-up.
- **name_gate:** not worse on any row (counts in VERDICTS). 0x0055B880's HEAD self `_Forward` is not a mangled leaf, so the gate
  cannot run its HEAD side. B3's remaining split_unknown lines are the table's old free spellings, which the two replaces retire.
- **Tracker** t_ALL v base1:
  - agree_pdb 32,566 -> 32,581 (+15), agree_std 5,338 -> 5,340, splits 10,056 -> 10,051.
  - Every move is as stated beforehand in EXPECTED_MOVES.tsv (tracker/out/EXPECTED_MOVES_stated.tsv, trkdiff_ALL.tsv).
  - The one NEW_SPLIT, 0x006610C7, is the stated R495-2 repair (see Table).
  - Narrowings: 0x006C5630 and 0x006FEAE0 split_fixable 3 -> 2, 0x008FCF90 12 -> 11.
- **callee544 absolute:** B3's two NOT_BOUND lines are the unit's own new selves (std::__find_if -> 0x00724A90,
  std::remove_copy_if -> 0x00724A50). The two B3 replaces bind them; base1's rec does not know them yet. No other NOT_BOUND.

## Like-for-like warns
- **0x00960760**, strict 12 v 12, non-strict 14 v 12 (evidence/vland/00960760_warns_*.txt):
  - Added: three SHARED_HEADER_AVAILABLE lines for the row-local models that now carry their PDB class names (COpinionDeedEffectsDef,
    COpinionReactionManager, CTCHeroOpinionDeedLog). HEAD had the header-less stand-ins CDeedEffectsDef / CSpeechManager /
    CTCDeedEffects.
  - Gone: HEAD's CAIStateGroupBase / CAIStateGroup_DeedReactionRoot / CIntelligentPointer lines and both RELOC_NAME lines.
  - The empty row-local CBaseObject of the first draft was replaced by engine/CBaseObject.h (default flattened branch). Leaf still 592/592.
  - NF559-2 as written covers a strict WORSE that vanishes in non-strict. This row is WORSE by line set in both, so RN561-2 asks the
    coordinator. If it is held, VERDICTS lists what falls away.
- **0x0055B880, 0x00661AA0:** the only added line is STANDIN_LEAF, naming the new PDB self against the old catalog name.
  CATALOG.tsv / CATALOG_FIELDS / relabel.tsv carry the relabel that clears it.

## Table (apply_table --dry: 0 misses, multi-target 21 -> 21, in each batch)
- **B1:** 2 deletes, 0x00960760's stand-in callee spellings for 0x006FEAE0 / 0x006C5630.
- **B2:**
  - 3 deletes: 0x00958CB0's Methods spellings for 0x008FCF90 / 0x00958770 / 0x00958C00.
  - 1 add (R495-2 / R518-2): the untabled `?FindMostRecentDeed@CTCCreatureOpinionOfHero@@QAEPAV..` -> 0x006610C7.
    - HEAD's and the new 0x00958CB0 objects both carry it, and so do the landed 0x00958E20 / 0x00930EE0 (census nm).
    - It is one (symbol, target) pair, so one line.
    - Counts: the respell alone leaves 0x006610C7 agree_pdb with 1 spelling (agree_pdb would read 32,582). With the repair it is
      split_fixable with 2 spellings (32,581).
  - The template respell that would retire the pair was probed (F561-8) and dropped.
- **B3:** 2 replaces, 0x00724240's free __find_if / remove_copy_if -> the std instances.
- Every other new callee pair is already tabled under another witness (NF517). No HAND_TABLE_CHANGES lines.
- Old-spelling census for the 7 dropped spellings: no census object, new object or other landed source emits them.

## T3 (T3_PULL.tsv)
- No T3 line names a row of this hand-back in column 2 / 3.
- Pull: 9 (0x00958770) and 743 (0x006FEAE0).
- Narrowed, keep: 819 (0x006C5630) and 1467 (0x008FCF90).
- Unchanged, keep: 575, 1046, 3127.

## Housekeeping
- Locks: all 22 released at hand-back (LOCKS.txt, evidence/tracker/release.log).
- tracker/: inherited NF504 / NF559 tooling. tracker/out holds this run's trkdiff files and EXPECTED_MOVES_stated.tsv (copied from
  EXPECTED_MOVES.tsv, written before the dry run).
- The 32,582 figure for "respell without the R495-2 repair" is derived (32,581 + 0x006610C7), not a tracker run.
- The 0x00958CB0 engine-header probe is in evidence/probes/p958v3.txt.
