# Landing def72_ccatm (2026-12-09, account A, agent DEF72)

Two rows of the generated-self family `@OnDie@4` (F-DEF71-1): 0x004A9B50 `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCAtmosProcess@@@@SIXPAX@Z` and the Reset
row that stores it, 0x004AB300 `?Reset@CCountedPointer_4A9B50...` -> `?Reset@?$CCountedPointer@VCAtmosProcess@@@@QAEXPAVCAtmosProcess@@@Z`. All names are in Ego_r.pdb and
FableWin.pdb. No header change.
- Table: delete the made-up `?Destroy_...@@YIXPAX@Z` line (census: only binder), add the DeleteData spelling, add `??1CAtmosProcess@@QAE@XZ` -> 0x006B1550.
- Tracker: 0x004A9B50 split_unknown -> agree_pdb, 0x004AB300 split_fixable -> agree_pdb.
Also answers NAME_FIXES_QUEUE line c704 0x004A9B50.
