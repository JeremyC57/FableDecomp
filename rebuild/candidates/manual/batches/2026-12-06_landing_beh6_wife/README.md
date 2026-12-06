# BEH6: runs wife + gdtor, b1 (2 rows) (2026-12-06, Account A)

**Header:** engine/CTCWife.h, new add-only opt-in `FABLE_RETAIL_CTCWIFE_NOTICEQUERIES` (three public declarations, the private static table, a
forward enum; no layout change), unchanged at HEAD since BEH6's base 1d6ab4d391; 43 landed includers PASS (MATCH 5, RELOCATION_MATCH 38).

**wife** (`PRIORITY beh5`; land_check pre / land / tracker / pk / rename / witness, `checks/`): ported onto CTCWife.h: 0x006CEEF0
`?WantsNiceGift@CTCWife@@QAE_NXZ` (was the CTCWife_Retail stand-in), 0x006CED50 `?GetAppearanceChangedNoticed@CTCWife@@QAE_NAAW4EWifeAppearanceCategories@@@Z`
(was a pointer form), 0x006CECD0 `?ClearAppearanceChangedNoticed@CTCWife@@QAEXAAW4EWifeAppearanceCategories@@@Z` (not queued; its binder calls it),
binder 0x00985F40 WifeClothingUpdate (self unchanged, local model replaced by the header; strict HEADER_POLICY as at HEAD, not worse). Global
0x0125ED00: descriptive `?g_AppearanceCategoryPriority@@3QBJB` -> `?AppearanceChangePriorities@CTCWife@@0QBJB` (FableWin.pdb S_PUB32 + S_LDATA32 at
its address, read by FableWin's own GetAppearanceChangedNoticed, 64 bytes equal retail; Ego_d carved names agree): the descriptive_names line is
removed. Table: 3 `replace` lines. **T3_PORT_QUEUE nf378 (0x006CEEF0) removed**: it asked for exactly this port.
**gdtor** (`PRIORITY beh5`): 0x0062E0B0 `??_GCCreatureAction_Talk@@UAEPAXI@Z`, 0x0062D920 `??_GCCreatureAction_ThrowGameObject@@UAEPAXI@Z` (FableWin
only: one PDB, used as proven) on BEH5's new headers in the landed 0x00B3ECA0 copy-ctor harness form (existing opt-ins CCREATUREACTIONBASE_COPYCTOR,
CINTELLIGENTPOINTER_COPY); strict HEADER_POLICY -> RELOCATION_MATCH. relabel: catalog "scalar_deleting_destructor" -> "scalar deleting destructor".
pk: the gained `??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z` copy reads EQ_AMBIG / EQ at all four folded addresses (0x004A9730, 0x006A2BA0,
0x0080DEC0, 0x0080E1A0): R-WFB1-AMBIG, an EQ read, accepted.
**Gates:** pre OK x2; land 4 / 2, 0 held, multi-target 22 -> 22; tracker exactly the 6 expected moves (agree_pdb 33,384); pk wife 0 NEQ; rename
OK; witness 0 missing (wife control 4/4).

**b1 (`../2026-12-06_landing_beh6_b1`):** 0x00986140 WifeGiftWantedIsRunnable, 0x00985E90 WifeClothingIsRunnable, RELOCATION_MATCH strict, tests
passing, BEST AFTER wife; each callee is the respelt self. New binding 0x006CEEF0; no address gains a second spelling.

## Rulings on BEH6's questions
1. nf378: pulled; wife landed. 2. 0x006CECD0 and the 0x0125ED00 global respell: accepted (two sources each).
3. **pca (0x008B7F80) held:** T3 nf297's open text is the binders that still call 0x008B7F80 under other spellings (0x009091D0 and the others it
   lists); the run fixes the owner only (spellings 4 -> 3). It lands with those binders in one run, then nf297 is pulled. BackAwayUpdate
   0x00986830 waits on it.
