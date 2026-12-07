# Landing DEF32 (2026-12-07): gf (CMenuEntry::GForceProcessing to protected; g_MenuTimer extern removed); he held

| record | rows | kind |
|---|---|---|
| this (gf) | 0x013B8AA8 respelt from the public `@@2_NA` to Ego_d's `?GForceProcessing@CMenuEntry@NUISystem@@1_NA` (protected static, one PDB set) in its two users CManager::Action 0x0041E6D3 and CMenuEntry::ProcessEvent 0x0053D200 (R522-7 access only, each row one `#define`); NUISystem_CMenuEntry.h: add-only `FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING` (the public declaration stays behind `#ifndef`), and the sanctioned removal of the unused `extern double g_MenuTimer;` | rename x2 |

## Rulings
- **The g_MenuTimer extern removal** (sanctioned in BRIEF_DEF32): all 52 landed includers compiled before and after, 51 objects identical,
  0x0053D200's differing only in `$L` label numbers and the object path (code and section bytes identical).
- **R32-1:** removing the public `GForceProcessing` fallback is allowed later on the same proof, once no includer needs it. Not urgent.
- **R32-2: run he held** (CTCHeroExperience ctor 0x006D7170, implicit dtor 0x006DB7E0, `~_List_base<pair<EDamageAttribute,long>>` 0x006DA9A0).
  The ctor and dtor objects gain five NEQ pick-any STLport copies (the `pair<long,long>` list and `vector<long>(n)` functions), one of them
  leaf-referenced (the dtor's call to 0x0053C965, 62 v 23 bytes), and none is shown identical to a copy a landed object carries. The agent's
  explanation (retail's linker kept /Os copies from other objects) is the R-LINKORDER-1 /Os-owner case, so the recipe must be completed
  first: each copy's retail owner landed (0x0053C965's is, landing def30_nf), a retail-order VC7.1 link showing the owner's copy is kept, and
  DEBT lines. The run is kept in `held_he/` (`PRIORITY def33`).
- **R32-3:** when he lands, its vftable slots 6 / 11 / 12 (landed owners with made-up selves) are accepted as listed conflicts, as R27-2.

## Coordinator checks
Header base unchanged since the agent's worktree (cd0dc88917). land_check pre PASS; land 2, 0 held. pk PASS: 0x0041E6D3's 32 NEQ lines are
all NEQ in HEAD's object too (its row-local models; strict headers HEADER_POLICY as at HEAD). Witness OK (178 / 178 control lines); 3 derived
slot lines, slotscreen kept none. Tracker exactly the 1 expected move (0x013B8AA8 agree_unverified -> agree_pdb); agree_pdb 33,711.

## Open (`PRIORITY def33`)
Run he under the /Os-owner recipe; the CTCHeroExperience slot owners 0x006D8B00 / 0x006D6330 / 0x006D8CA0; campaign run 4 (0x0047E07F, a full
retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0); 0x0056FC5D; the CWorld rows (BEH lane's CWorld.h).
