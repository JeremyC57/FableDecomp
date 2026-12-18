# Kit P2_AIS_2: three more CTCAIScratchpad statics (QuitTavernGame, TradingPriceMult, BoastingEnabled) take their PDB data names in all 19 binders, 19 rows, 3 tracker moves

Producer P2 (PLAN6, lane C units), queue batches P2:L:006 (0x013BAE1C, order 27) and P2:L:002 (0x013833D4 / 0x013833D8, order 23),
the CTCAIScratchpad statics left after kit P2_AIS_1. Built at f164ee5f52 with `respell_batch.py prep` / `build --headers` (38 rows proven:
the 19 binders plus 19 header includers that see the new declaration; 19 renames, 12 table lines, 0 left).

**Rebuilt at HEAD (same kit name).** The first P2_AIS_2 gate ran before kit P2_AIS_1 landed, so the landing check stopped on five
P2_AIS_1 rows that now include engine/CTCAIScratchpad.h with FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS on: 0x00751B30, 0x00751C70,
0x00752930, 0x0088FAE0, 0x0088FAF0. This build measures them as header includers (object-equal with the added TradingPriceMult line);
the kit's edits are unchanged.

Each row drops its descriptive `extern` (the 0x0088FC00 setter also drops its `int` definition) and reads or writes the static member
engine/CTCAIScratchpad.h declares under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS (the row adds FABLE_RETAIL_DEF_CLASS_BASE, that define,
engine/ETCInterfaceType.h and the header, the P2_AIS_1 form). QuitTavernGame and BoastingEnabled were already declared there; the header
gains one add-only line, `static float TradingPriceMult;` (Ego_d `?TradingPriceMult@CTCAIScratchpad@@2MA`), in the same block. The
setter 0x0088FC00 now defines `float CTCAIScratchpad::TradingPriceMult;` and stores its int argument through `*(int*)&` (bytes unchanged;
the 0x0088FA80 setter form). A comment line on each row records the respell; four row comments that called the names unproven are
corrected. Every row is object-equal under the rename map. The names are Ego_d.pdb PUB32 data symbols (one PDB name set: used as proven,
owner 2026-11-30, tracker ONE_PDB note); the CGameScriptInterface Set/Get accessors pin each address. The behaviour tests of these rows
are standalone mirrors (none links a row object) and stay as they are.

- 0x013BAE1C `?QuitTavernGame@CTCAIScratchpad@@2_NA`: 0x0088FB00, 0x0088FB10, CTCTavernGame 0x005E9B20, 0x005E9B70, 0x005E9C50,
  0x005E9D60, 0x005EADC0, 0x005EAF30, 0x005EB080, 0x005EB180, 0x005EB9E0, 0x005EC0F0, 0x005EC650 (was g_quitTavernGame /
  g_QuitTavernGame / g_bTavernGameQuitRequested / g_bTavernSkipYesNo).
- 0x013833D4 `?TradingPriceMult@CTCAIScratchpad@@2MA`: 0x0088FC00, 0x0088FC10, CTCShop::GetCurrentSellPrice 0x007743B0 (was
  g_tradingPriceMult / g_TradingPriceMult / g_sellPriceScale_013833d4).
- 0x013833D8 `?BoastingEnabled@CTCAIScratchpad@@2_NA`: 0x0088FC20, 0x0088FC30, CTCBoastingCrowdControl::Startup 0x00783850 (was
  g_boastingEnabled).

**Renamed local models around the header include** (coordinator ruling 2026-12-18, EXTRA_RULES "a scoped rename around a
shared-header include"). Seven rows keep their own
row-local models of classes the header chain also defines, so the include sits under a scoped rename, the 0x0069E980
`#define CWorld CWorldPdb` form, each followed by `#undef`: 0x005E9C50 and 0x005E9D60 (CWideString), 0x005EB080, 0x005EADC0 and
0x005EAF30 (CWideString, CCharString), 0x005EC650 (ETCInterfaceType, CTCBase), 0x00783850 (CTCBase, CCharString). The rename only
touches the header's declarations, none of which the row emits; the rows' own models and code are unchanged (object-equal). No new
row-local class is added (header policy clean). 0x005EC0F0 takes the include after its own engine/CTCQuickAccessMenu.h include, with
no rename.

**OWNERS leaves by hand.** Three header includers carry their `// Leaf:` comment past line 1, so the tool left their OWNERS.tsv
leaf empty; each is filled by hand with that comment's leaf: 0x0092A220 (CAIStateGroupApprenticeHeroMethods::MoveToAppropriateDummy,
line 2), 0x00752930 (CTCLook::SetEyesLooking, line 2), 0x00751B30 (CTCLook::GetHeadPos, line 11).

**Shared rows.** 0x0088FC00 is in SHARED_ROWS.tsv (A,C): its self (the stand-in `CGameScriptInterface_SetTradingPriceMult`, assign
a/E3) is lane A's and is not touched here; this kit only respells the data it defines. No other row is shared, and no pending kit,
pending decision or RESERVED line touches them.

**Addresses taken.** 013bae1c, 013833d4, 013833d8 (lane C / P2).

**Moves (3).** 013bae1c, 013833d4, 013833d8 split_unknown -> agree_pdb.

**Leaf comments.** The build's step 0 wrote full mangled Leaf lines for 0x005EC0F0, 0x005EC650 and 0x005EB080 and added one to 0x0088FC00. Each names the row's own emitted symbol (EnterGame and SetStateAfterOK still differ from the PDB spelling, existing model debt the comment now makes explicit); comment-only, no byte change.

## Landing
- Queue subject: `land: P2_AIS_2, three CTCAIScratchpad statics (QuitTavernGame, TradingPriceMult, BoastingEnabled) take their PDB data names in all 19 binders, 19 rows, 3 tracker moves (PLAN6 kit P2_AIS_2)`
- Body: `QuitTavernGame, TradingPriceMult and BoastingEnabled (Ego_d.pdb data symbols, one PDB name set, declared in engine/CTCAIScratchpad.h, which gains the float TradingPriceMult line) replace the descriptive g_ spellings in the CGameScriptInterface accessors, eleven CTCTavernGame rows, CTCShop::GetCurrentSellPrice and CTCBoastingCrowdControl::Startup. Each row is object-equal under the rename map; seven rows include the header under a scoped rename of their own local models. Built at f164ee5f52: 3 moves to agree_pdb.`
