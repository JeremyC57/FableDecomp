# runs/uMS2 (agent BEH43, 2026-12-07): CModeSummonerSummon ??_G 0x008CC310 + ??1 0x008CC330 (BEH42's held_uMS; landing beh42 ruling 5) -- READY after uAU + uAF

Land **after runs/uAU and runs/uAF** (vtgate2 reads CModeBase slot 2 and CAnimFilterOfGroup slots 0 / 1 against their new selves).

| address | change | grade |
|---|---|---|
| 0x008CC310 | port + respell `?CModeSummonerSummon_scalar_deleting_destructor@@YIPAXPAUCModeSummonerSummon@@HI@Z` (made-up free stand-in) -> `??_GCModeSummonerSummon@NCreatureMode@@UAEPAXI@Z` (Ego_r 0x009039A0 + FableWin 0x029F0BD0; vftable 0x01282BA0 slot 0): BEH42's held source (implicit-copy helper) plus four declaration-side opt-ins: CModeStandBase `_ACTIVATE` / `_DEACTIVATE` (slots 5 / 6 now name 0x008621A0 / 0x00861D00's Leafs instead of CModeBase's), CIntelligentPointer `_COPY` (the GetPItem / SetPItem copy: pk EQ where the implicit member-wise copy was NEQ x4), and the NEW `FABLE_RETAIL_CMODEBASE_INLINE_DTOR` + `FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29` (typed WeaponBasedFilter), so the emitted `??_GCModeBase@CTCCreatureModeManager@@UAEPAXI@Z` copy is byte-EQ to retail 0x00739EE0 (retail inlines ~CModeBase into it). relabel.tsv: catalog `` `scalar_deleting_destructor' `` -> `` `scalar deleting destructor' `` (NF424; vland's STANDIN_LEAF warning is catalog-based and stays until the relabel is applied) | RELOCATION_MATCH PASS strict |
| 0x008CC330 | port (self `??1CModeSummonerSummon@NCreatureMode@@UAE@XZ` unchanged, Ego_r 0x00903940 + FableWin 0x029F0C10): BEH42's held source with the helper changed from the implicit-copy expansion to a qualified destructor call (`mode->NCreatureMode::CModeSummonerSummon::~CModeSummonerSummon()`): the ??1 COMDAT is emitted with exactly retail's callees and no base copy constructors / vtables. **Recipe change (RULINGS_NEEDED)** | RELOCATION_MATCH PASS strict |

- Header: engine/CTCCreatureModeManager.h (BEH set; not in BRIEF_DEF36.md's set): the typed view's `virtual ~CModeBase();` wrapped in the add-only
  `#ifdef FABLE_RETAIL_CMODEBASE_INLINE_DTOR` (inline empty body) / `#else` (the old line) / `#endif`; no layout change; the NO_CONTAINERS view is
  untouched. hdrcheck2 (logs/hdrcheck2.txt): CHANGED, default and every pre-existing macro `=same`, the new macro DIFF. Includer proof
  (logs/incproof_*): 394 includers, 394 SAME / 0 DIFF / 0 ERR.
- TABLE_CHANGES: delete `?CModeSummonerSummon_dtor@@YIXPAUCModeSummonerSummon@@@Z` (0x008CC330, witness 0x008CC310, its only emitter).
- Tests: HEAD's tests modelled header classes under their own names (`struct CModeSummonerSummon`, `class C3DVector`): renamed to model types
  (nf425 test rule), same registered pass lines (`CLandscapeBackgroundPatch_008cc310_TEST PASS`, `008cc330_TEST PASS`).
- Gates: strict headers + strict leaf 2/2 RELOCATION_MATCH PASS (logs/vland_s1.log 0x008CC330, vland_s2.log 0x008CC310); pk_all NEQ=0 (EQ 11 / 4);
  vtgate2 with uAU + uAF + this run's SELF_SYMBOLS as VTG_EXTRA (logs/vtgate2_extra.txt): ??_7CModeSummonerSummon 12/12, CModeStandBase 12/12,
  CModeBase 12/12, CAnimFilterOfGroup 3/3, CIntelligentPointer<CThing> 1/1 OK; **the only BAD is `??_7CAnimFilterBase@@6B@` slot 2** (the
  ??_E/??_G copy: retail 0x0041CCE4 is the /Os form `pop ecx`, ours `add esp,4`; a compiler-flag difference, not a header one) -- exactly landing
  beh42 ruling 4's accepted debt, which the landed 0x008AC3F0 / 0x008CC0B0 also emit. Against HEAD alone (logs/vtgate2.txt) the CModeBase slot 2
  and CAnimFilterOfGroup 0 / 1 lines also read BAD until uAU / uAF land. Relocation symbols (logs/relocs.txt): ??1 (0x008CC330's self, NOBIND as a
  self), operator delete / free (landed), ??_7CAnimFilterBase (data). wsweep: nothing missing. trksim2: 0x008CC310 agree_unverified -> agree_pdb,
  0x008CC330 split_fixable -> agree_pdb. land_check pre (no-claim): see logs. No T3 line names a row; ppcheck n/a.
- No HAND_TABLE_CHANGES, no DESCRIPTIVE_NAMES, no R522-7 rename (ports), no T3_PULL.
