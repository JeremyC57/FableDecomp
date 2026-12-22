# ATEXIT_3: atexit thunks whose static is already declared in a shared header (5 pairs)
Nothing was compiled. 12 rows edited: 5 thunks, 5 initializers, 2 callers (letters only). No header change.
| thunk / initializer | datum | static (Ego_d spelling, read) | header that declares it | other binder with the right name at HEAD |
|---|---|---|---|---|
| 012288D0 / 01219EB0 | 013B7D4C | private CUserProfileManager::PClass, CCountedPointer | fable_user_profile.h, opt-in _PCLASS | 0040D2A0 |
| 01229E40 / 0121F3F0 | 013BAEF8 | private CTCAvoidRegionExit::ExitMarkers, list<CIntelligentPointer<CThing> > | engine/CTCAvoidRegionExit.h | 007E9460 |
| 01229E60 / 0121F410 | 013BAEFC | private CTCAvoidRegionExit::EntranceMarkers | same | 007E9460 |
| 01229EF0 / 0121F490 | 013BAF14 | private CTCAISummon::AllSummonedCreatures | engine/CTCAISummon.h | 007FE040 |
| 0122AA80 / 01224310 | 013D2828 | private CSuspendableProcessMicrothread::ProcessStack | engine/CSuspendableProcessMicrothread.h | 00A44880 |
Second source for each: Ego_r.pdb has the dynamic initializer and atexit destructor of the same static, in retail's order (ExitMarkers before EntranceMarkers; 0121F3F0 before 0121F410).
## Edits
- Initializer: the stand-in class goes, the real static is defined on its header. Thunk: Option S thin row, self `_$E2`. Model: landed 0121A3B0 / 01228BF0 (counted pointer, the same 57 bytes) and 0121A440 / 01228CE0 (list of the same shape).
- Lists: the thunk calls clear 004B8050 out of line and frees the sentinel inline (27 bytes). Use FABLE_RETAIL_STLP_LIST and FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE (clear declared only), not _LIST_DTOR_OUTOFLINE (that gives a 10-byte jump).
- 007FDEB0, 007FDF60: `AllSummonedCreatures` becomes private in the local class (2V -> 0V), as in the header.
## Decisions
- clear 004B8050 has the stand-in self `clear_CRetailList_004b8050` at HEAD; ten rows already bind `?clear@?$_List_base@V?$CIntelligentPointer@VCThing@@@@...`. The new thin rows bind that name too. The home's own respelling is outside this sheet (BUILD_NOTES: after B_LISTSWAP_1). If it has not landed, the thin rows are right and unresolved, not wrong.
- 00406DF0 (Release) and 007E92D0 (UpdateMarkers) keep their stand-in globals; see rows.tsv.

STATUS: READY TO TRY (compile the five initializers; `_$E1` equal, `_$E2` = 57, 27, 27, 27, 17 bytes; header prelude per row to be cut to what compiles)
