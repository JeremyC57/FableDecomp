# Landing BEH16 (2026-12-06): 0x0051EAB0 onto the shared headers (rsM) and 0x004CC000 CTCBattleCharge::SetThingCollisionPtr (rsBC)

| record | rows | kind |
|---|---|---|
| this (rsM) | 0x0051EAB0 `?PreparePrimitivesForEngine@CThingManager@@QAEXABVCEnginePrimitivePrepareInfo@@@Z`: every row-local model replaced by the shared headers (existing opt-ins only); its callee now binds the PDB `?RemoveFromRenderList@CThingManager@@QAEXAAVCThing@@@Z` (landed 0x0051E000), so the `PAV` second spelling is gone (`PRIORITY beh16`) | port |
| `..._beh16_rsBC` | 0x004CC000 `?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z` (FableWin one PDB set; was the made-up `?AssignTarget_004cc000@CClass_004cc000@@...`), its temporary onto engine/CIntelligentPointer.h; binder 0x004C8DA0 (local stand-in class name only; objects identical under the name map) | port x2 |

Coordinator checks: no header changed. land_check pre PASS x2 at HEAD 3e0ee609b4; land 3, 0 held; TABLE_CHANGES replace 1 (the made-up
`?OnThingCollision@CTCCollisionHandler_0xA8@@...` -> SetThingCollisionPtr at 0x004CC000); relabel 0x004CC000 (manifest name / class); tracker
over the round exactly the 1 expected move (0x004CC000 split_unknown -> agree_pdb; agree_pdb 33,461), re-run after the relabel; pk 0 NEQ;
witness OK on both. The name 0x004CC000 rests on three checks: its one caller calls it on component 0xA8 = TCI_BATTLE_CHARGE, it follows
the AssassinRush sibling 0x004CBFB0 with the same body, and Ego_r's CTCBattleCharge has `CIntelligentPointer<CThing> CollidedThing` at
+0x24, the store target. Its file keeps the old name (`CTCCollisionHandler0xA8_OnThingCollision_004cc000.cpp`), as other respelt rows do.

## Rulings on RULINGS_NEEDED.tsv
1. **vtgate2: BEH16's default stands.** A dword ends a retail table only when proven to sit mid-instruction (capstone sweep from the
   nearest entry, cap 0x100); every other .text dword fails as RETAIL_LONGER. CThing's next dword 0x00444E45 is the string "END\0" (BEH14
   ruling 1) and lands inside a `call` at 0x00444E41, so it is not a function and the 46-slot table is right. The literal "never END" rule
   would fail a correct table. The tool is now `coordinator/vtgate2.py` (selftest with planted controls).
2. **rsM's byte-neutral `reinterpret_cast` is accepted for now.** The default CEnginePrimitivePrepareInfo.h form keeps Interpolate as an
   opaque 0x34-byte array; the cast reads it as the shared CInterpolationInfo with no byte change. HEADER_REQUESTS 1 (an add-only typed
   opt-in) is granted to the next BEH agent, which removes the cast (`PRIORITY beh17`).
3. **rsBC lands now**, ahead of the slot-41 unit: it replaces a made-up name with a one-PDB name and changes no bytes in 0x004C8DA0.

Header requests: 1 granted (BEH17, CEnginePrimitivePrepareInfo.h); 2 granted (BEH17, engine/CTCBattleCharge.h add-only
`SetThingCollisionPtr` declaration, so 0x004CC000 drops its local CTCBattleCharge model); 3 already landed: DEF12 added
CThingComponentSet.h `FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES` (typed `CSmallVector<CEntry,8>` + nested CEntry) in
`landing_def12_tbd`, so slot 15 can use that opt-in without a further edit.

Held / not reached: the slot-41 unit (7 rows: 0x004CC000 done here, 0x004C8DA0, 0x00839080, 0x007037D0, 0x00667310, 0x006AD580, 0x00832840;
closure in AGENT_NOTES.md), slot 15, rsC, BRIEF_BEH16 item 6.

Worktree HEAD at hand-back 6f6c94b069; landed on 3e0ee609b4.
