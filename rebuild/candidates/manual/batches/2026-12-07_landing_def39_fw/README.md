# Landing DEF39 (2026-12-07): F38-2's outside binders (fw), the quick-access globals (qa), 0x005BFA44 (gn), F38-3 first half and the `list<CSliderAnimator>` ctor (ie4), the CTCInventoryAbilities dtor (ad), the R38-5 fix (mc)

Landing order fw, qa, gn, ie4, ad, mc (17 rows).

| record | rows | kind |
|---|---|---|
| this (fw) | F38-2: full ports of the five witnesses 0x005FD0B0 / 0x0061B5F0 / 0x00576C39 / 0x005C2E82 / 0x005C99FD (add-only declaration opt-ins in CTCInventoryQuests.h / CTCInventoryExperience.h / CTCInventoryMap.h / CTCInventoryWeapons.h), which takes 0x005BC66F / 0x005BF4ED / 0x005BFB01 out of split_fixable; 0x005CBDFA respelt to FableWin `operator==<CThing>`; relabel | port |
| `..._def39_qa` | 0x0068E3C0 / 0x0068E450 / 0x0068E4D0 bind `?ItemIndex@` / `?ButtonIndex@CInputProcessQuickAccessItems@@0JA` (Ego_d PUB32, one PDB) instead of the made-up `g_quickAccess*` globals | respell |
| `..._def39_gn` | 0x005BFA44 `GetAllNonEmptyInventoryItems` (narrow); relabel; 1 hand line (R39-4) | port (narrow) |
| `..._def39_ie4` | 0x0057832D's CBase table, 4 slots as in retail (narrow); 0x005792BF `list<CSliderAnimator>` ctor on a new add-only `FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE` in stlport/fable_containers.h; relabel | port |
| `..._def39_ad` | the CTCInventoryAbilities dtor 0x005F3CFE (full port, vtmi GATE2 OK) with its three member-dtor selves 0x00579616 / 0x005F8FE6 (`~_Rb_tree`) and 0x005FA0E7 (`~vector`, FableWin); T3 nf334 / nf399 retired; relabel; DEBT.tsv (R39-3) | port |
| `..._def39_mc` | 0x0072DB90 declares the CTCInventoryMagic dtor (the existing `_PASS22_DTOR` opt-in), so its object no longer carries the 97-byte NEQ pick-any copy | fix |

## Rulings
1. **R39-1, accepted:** the narrow ports 0x0057832D (ie4) and 0x005BFA44 (gn), on R37-2's terms. Each fails strict headers only as it did at
   HEAD. Their full header ports stay listed debt (HELD.tsv).
2. **R39-2, accepted:** 0x005CBDFA's self is FableWin's `??$?8VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z`,
   proven under the one-PDB rule. The body matches the landed 0x00933250, its `!=` twin sits beside it, and both callers emit exactly that
   symbol.
3. **R39-3, listed debt:** 0x005F3BCF's object (the ab ctor) carries a different `~vector<pair<long, CDefPointer<const CHeroAbilityDef> > >`
   copy (cdecl `__destroy_aux`, /O2 cleanup) that reads NEQ at 0x005FA0E7 (`..._def39_ad/DEBT.tsv`; the R38-4 pattern).
4. **R39-4:** gn's hand line binds the 0x005BFA44 spelling for the landed OnSerialise object 0x005BFD5E. Landing def38 skipped it as a second
   spelling, and it is now the target's own self. It was applied after the land, and the hand-line gate confirms it.
5. **R38-5 is closed by a fix (mc, F39-1).** No VC7.1 link order keeps both 0x0072DB90's select-any copy and 0x0072DBE0's NODUPLICATES
   definition (LNK2005 in both orders). The ctor TU now declares the dtor, as retail's TU must have. The 0x0072DB90 queue line
   (R-LINKORDER-1) is marked done.

## Coordinator checks
Header bases unchanged since the agent's worktree (ed702a88a3). land_check pre PASS x6; land 6 + 3 + 1 + 2 + 4 + 1, 0 held. pk 0 NEQ on all
six. Witness OK on all six; the controls reproduced 4 / 4 / 1 / 11 / 4 / 25 table lines.

Derived slot lines: 7 (ie4 1, ad 1, mc 5). slotscreen marks all 7 CONFLICT (one is the made-up `?v00@`, two are `??_E`, the rest meet
stand-in spellings still on the target), so none were applied. They are listed debt under R27-2 (`DERIVED_skipped_conflict.tsv` in each
record).

Tracker: exactly the 16 expected moves (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 12 to agree_pdb.
- 3 to agree_std (0x005792BF, 0x00579616, 0x005F8FE6).
- 0x005BFA44 to split_fixable.

agree_pdb is now 33,831; agree_std is 5,518.

## Open (`PRIORITY def40`)
- DEF39's NAME_FIXES: the tree `clear()` selves 0x00579353 / 0x005F8890, 0x005C1E30, 0x005F9A7D's binder.
- 0x005BFA44's outside binders 0x005BFA8E / 0x005BFB96.
- F39-2 / F38-3 second half: 0x0057832D's primary table.
- The nf308 primary bases.
- The narrow rows' full header ports.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
