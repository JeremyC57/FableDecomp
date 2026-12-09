# Landing def72_ccgst (2026-12-09, account A, agent DEF72)

Two rows of the generated-self family `@OnDie@4` (F-DEF71-1): 0x004BB990 `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCGameScriptThingManager@@@@SIXPAX@Z` and the Reset
row that stores it, 0x004BB9D0 `?Reset@CCountedPointer_4BB990...` -> `?Reset@?$CCountedPointer@VCGameScriptThingManager@@@@QAEXPAVCGameScriptThingManager@@@Z`. All names are in Ego_r.pdb and
FableWin.pdb. No header change.
- Table: delete the made-up `?Destroy_...@@YIXPAX@Z` line (census: only binder), add the DeleteData spelling, add `??1CGameScriptThingManager@@QAE@XZ` -> 0x004BB600.
- Tracker: 0x004BB990 split_unknown -> agree_pdb, 0x004BB9D0 split_fixable -> agree_pdb.
The existing macro FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the ReleaseData copy EQ at 0x004B7A10.
