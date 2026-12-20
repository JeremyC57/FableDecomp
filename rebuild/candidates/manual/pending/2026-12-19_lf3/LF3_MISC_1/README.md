# LF3_MISC_1: CGraphicDataBank::SetUnloadFrameDelay and CEngineScene::FrameEnd define their PDB names

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_MISC_1.tsv`, `logs/edits.patch`). Built at 06392aa6b8. Gated at 06392aa6b8: `KIT_LF3_MISC_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x009FD0F0 `?SetUnloadFrameDelay@CGraphicDataBank@@QAEXK@Z` (was `?AddExclusiveObserver@@YIXPAUS@@PAX1@Z`), 0x00B94A30 `?FrameEnd@CEngineScene@@QAEXXZ` (was `?h2_00b91980@@YIXPAUS@@@Z`), 0x00B948E0 `?ForEachUpdate@CEngineScene@@QAEXXZ` (was `?`), 0x00B91980 `?ClearNonPersistent@CEngineScene@@AAEXXZ` (was `?`).

**Headers.** engine/CEngineScene.h: guarded opt-in FABLE_RETAIL_CENGINESCENE_FRAMEEND (FrameEnd, ForEachUpdate, private ClearNonPersistent; declarations only).

**Callers.** 0x00B94A30 calls ForEachUpdate 0x00B948E0 and ClearNonPersistent 0x00B91980 by their PDB spellings. RELABEL: 0x00B94A30 (the catalog name was a stand-in). 0x00BF2880 was cut out to LF3_TREEFILER_1.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Link items cleared (4).** 0x009FD0F0 and 0x00B94A30 (both C_strong): each stops defining a shared stand-in spelling and defines its PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 009fd0f0 split_fixable -> agree_pdb; 00b91980 split_fixable -> agree_pdb; 00b94a30 split_fixable -> agree_pdb; 00b948e0 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CGraphicDataBank::SetUnloadFrameDelay and CEngineScene::FrameEnd define their PDB names, 4 rows, 4 tracker moves (LF3 kit LF3_MISC_1)`
- Body: `CGraphicDataBank::SetUnloadFrameDelay 0x009FD0F0 and CEngineScene::FrameEnd 0x00B94A30 take their PDB names on the CEngineScene FRAMEEND opt-in. Built at 06392aa6b8: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
