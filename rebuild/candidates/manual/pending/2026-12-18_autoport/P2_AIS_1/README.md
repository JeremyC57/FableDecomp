# Kit P2_AIS_1: five CTCAIScratchpad static flags take their PDB data names in their last 16 binders, 16 rows, 5 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CTCAIScratchpad (order 19, route L) with 0x013BAE1B from batch P2:L:007. Built at
2f5de2a23a with `respell_batch.py prep` / `build` (16 rows proven, 17 renames, 14 table lines, 0 left).

Each row drops its descriptive `extern` (or, in the three CGameScriptInterface setters that defined the byte, the definition) and reads
or writes the static member that engine/CTCAIScratchpad.h already declares: CheapHeadLooking under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS,
BettingActive / BettingAccept / BettingAmount under FABLE_RETAIL_CTCAISCRATCHPAD_BETTING (+ FABLE_RETAIL_BETTING_PROCESS_INPUT for
BettingAccept), GlobalTargetingDistanceOffset under FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST. The setters now define
`bool CTCAIScratchpad::CheapHeadLooking;`, `bool CTCAIScratchpad::BettingAccept;` and `float CTCAIScratchpad::GlobalTargetingDistanceOffset;`
(the 0x0088FA80 SetPlayerUsingMeleeDummies form). A comment line on each row records the respell. Each row also turns on the existing FABLE_RETAIL_DEF_CLASS_BASE opt-in and includes engine/ETCInterfaceType.h ahead of engine/CTCAIScratchpad.h (the header chain the static members need), and row 0x007E50C0's Leaf comment becomes the mangled owner leaf ?GetBetText@CTCBetting@@QAE?AVCWideString@@XZ (a comment correction). Every row is object-equal under the
rename map. The names are Ego_d.pdb PUB32 data symbols (one PDB name set: used as proven, owner 2026-11-30, tracker ONE_PDB note); the
CGameScriptInterface Set/Get accessors 0x0088FA80..0x0088FC30 pin each address. The behaviour tests of these rows are standalone mirrors
and stay as they are.

- 0x013BAE1B `?CheapHeadLooking@CTCAIScratchpad@@2_NA`: 0x0088FAE0, 0x0088FAF0, CTCLook 0x00751B30, 0x00751C70, 0x00752930 (was g_bQueryCreatureHeadPos / g_cheapHeadLooking / g_CheapHeadLooking).
- 0x013BAE1D `?BettingActive@CTCAIScratchpad@@2_NA`: 0x0069E980, 0x007E50C0, 0x007E5680.
- 0x013BAE1E `?BettingAccept@CTCAIScratchpad@@2_NA`: 0x0088FB60, 0x0088FB70.
- 0x013BAE20 `?BettingAmount@CTCAIScratchpad@@2JA`: 0x007E4E30, 0x007E50C0, 0x0088FB80, 0x0088FB90.
- 0x013BAE28 `?GlobalTargetingDistanceOffset@CTCAIScratchpad@@2MA`: 0x007E9250 (the row-local static CTCAvoidRegionExit::BestDist goes), 0x0088FBE0, 0x0088FBF0.

**Beyond a written ruling: renamed local models around the header include.** Four rows keep their own row-local models of classes the
header chain also defines, so the include sits under a scoped rename, the 0x0069E980 `#define CWorld CWorldPdb` form: 0x00752930
(`#define C3DVector C3DVectorHdr`), 0x007E5680 (CDefPointer, CDefClassBase), 0x007E50C0 (CWideString, CDefPointer, CCharString) and
0x0069E980 (ETCInterfaceType), each followed by `#undef`. The rename only touches the header's declarations, none of which the row emits;
the row's own models and code are unchanged (object-equal). No new row-local class is added (header policy clean).

**Shared rows.** None of the 16 rows is in SHARED_ROWS.tsv; no pending kit, pending decision or RESERVED line touches them.

**Left (unit 19 and neighbours).** 0x013BAE1C QuitTavernGame: 13 binders, 11 of them CTCTavernGame rows with row-local CCharString /
CThing models (a later kit). 0x013BAE50 GossipVillages (its rows are the _$E initializer pair). 0x008AEAC0 / 0x008AE660 binders
0x008AA590 / 0x008A9DB0 carry a row-local CCharString the header's by-value CCharString signature cannot take. 0x007E9250 binder
0x007E9410 (UpdateMaxExitWeight) is a same-TU strong noinline stand-in body (strong-local-copy case, not a respell).

**Addresses taken.** 013bae1b, 013bae1d, 013bae1e, 013bae20, 013bae28 (lane C / P2).

**Moves (5).** 013bae1b split_unknown -> agree_pdb; 013bae1d, 013bae1e, 013bae20, 013bae28 split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: P2_AIS_1, five CTCAIScratchpad static flags take their PDB data names in their last 16 binders, 16 rows, 5 tracker moves (PLAN6 kit P2_AIS_1)`
- Body: `CheapHeadLooking, BettingActive, BettingAccept, BettingAmount and GlobalTargetingDistanceOffset (Ego_d.pdb data symbols, one PDB name set, declared in engine/CTCAIScratchpad.h) replace the descriptive g_ spellings and the row-local CTCAvoidRegionExit::BestDist. Each row is object-equal under the rename map; four rows include the header under a scoped rename of their own local models. Built at 2f5de2a23a: 5 moves to agree_pdb.`
