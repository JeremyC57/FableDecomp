# CX_C8_AmbientCallbacks_1

Base: e7ff7e12515cc3c2d1c8d6a3baaa90560b834d44

## Scope

This libpk module covers 13 visitor callbacks, four ambient zone methods, two grid cursor methods and the sound resource peak reset. The 20 method names are descriptive. Four existing exception cleanup entries retain the symbols of their parents as required by RP-1. The 24 owners are listed in `rows.txt` and `OWNERS.tsv`. The changes keep the original file names.

Header claims: `rebuild/include/libpk/CAmbientEvent.h` is reserved for CODEX. The default-off `FABLE_RETAIL_AMBIENT_ZONE_RESTART` guard adds declarations for `CAmbientZone::ClearEmitterCells` and `CAmbientZone::Restart` within the existing zone model. The zone methods and the UpdateLevel test use the shared model. The declarations add no data or virtual slots.

Unlisted rows: `00c36430`, `00c377a0`, `01214437`, `01214449`, `01214522`, `01214546`. Each address belongs to CODEX. None appears as a physical row in RESERVED or SHARED_ROWS, another lane's rows_touched, pending FILES or OWNERS, or the last 20 landing path lists. The other 18 owners are reserved CODEX rows.

## Naming evidence

The owner-provided executable matched SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`. Its first function pointer in each of the 13 visitor tables matches the callback address below. The executable puts the callbacks at slot 0 in tables 012b4180 and 012b4188, correcting old comments that put them at slot 1. The targets and fields come from the landed sources and the object relocation census. No PDB or RTTI name was established for these methods.

| Address | Name | Source | Evidence |
| --- | --- | --- | --- |
| 00c2a450 | `CSoundResourceResetVisitor::Visit` | `one-source:libpk visitor table 012b4168 slot 0, 00c2a450` | Slot 0 at 012b4168 is followed by the deleting destructor. Clears the resource peak at +0xc through 00c377a0 before accumulation by 00c377b0. |
| 00c2a460 | `CSoundResourceUpdateVisitor::Visit` | `one-source:libpk visitor table 012b4170 slot 0, 00c2a460` | Slot 0 at 012b4170 is followed by the deleting destructor. Immediately after the 012b4168 reset, the same +0x38 list receives this visitor at 00c2a750. It calls 00c37840 to start, stop or adjust the loop voice from the resource volume at +0xc. |
| 00c2a470 | `CGridCursorUpdateVisitor::Visit` | `one-source:libpk visitor table 012b4178 slot 0, 00c2a470` | Slot 0 at 012b4178 is followed by the deleting destructor. Passes its flag at +4 into CGridCursor::Update at 00c371c0. |
| 00c2a580 | `CAllocateEmitterVisitor::Visit` | `one-source:libpk visitor table 012b4180 slot 0, 00c2a580` | Slot 0 at 012b4180 is followed by the deleting destructor. Compares the held owner key against the resource world key, then calls AllocateFor 00c36180 on a match. |
| 00c2a5a0 | `CReleaseEmitterVisitor::Visit` | `one-source:libpk visitor table 012b4188 slot 0, 00c2a5a0` | Slot 0 at 012b4188 is followed by the deleting destructor. Compares the same owner and world keys, calling FreeAllocation 00c36290 on a match. |
| 00c36230 | `CAmbientEmitterUpdateVisitor::Visit` | `one-source:libpk visitor table 012b50d4 slot 0, 00c36230` | Slot 0 at 012b50d4 is followed by the deleting destructor. Forwards to CAmbientEmitter::Update at 00c44e80. The type and signature follow CAmbientEvent.h. |
| 00c36240 | `CEmitterClearCellsVisitor::Visit` | `one-source:libpk visitor table 012b50dc slot 0, 00c36240` | Slot 0 at 012b50dc is followed by the deleting destructor. Calls 00c44b40, clearing the count of the cell array at emitter +0x80 via 00c61c50. |
| 00c36250 | `CEmitterAddCellVisitor::Visit` | `one-source:libpk visitor table 012b50e4 slot 0, 00c36250` | Slot 0 at 012b50e4 is followed by the deleting destructor. Sends the index at +4 to 00c44b50, which checks capacity and appends to the cell array at emitter +0x80 through 00c61be0. |
| 00c36340 | `CAmbientZone::UpdateEmitters` | `one-source:libpk/CAmbientEvent.h CAmbientZone::UpdateEmitters` | Hands the 012b50d4 visitor to list slot 10 at zone +0x14, calling Update on each emitter. |
| 00c36390 | `CAmbientZone::ClearEmitterCells` | `one-source:libpk/zone collection +0x14 at 00c36390 and 012b50dc` | The 012b50dc visitor goes to slot 10 of the same collection as UpdateEmitters. Its Visit at 00c36240 clears the cell array at emitter +0x80. |
| 00c36430 | `CAmbientZone::UpdateLevel` | `one-source:libpk/CAmbientEvent.h CAmbientZone::UpdateLevel` | Uses UpdateRate at +0x70, InterpolationTime at +0xc8 and the cube at +0x4c. After interpolating the level, calls UpdateEmitters at 00c36340. |
| 00c36480 | `CAmbientZone::Restart` | `one-source:libpk/CGridRestartVisitor 00c36c80 and tail jump 00c36480` | Called on the zone in the restart pass. Preserves the receiver in ECX and transfers directly to ClearEmitterCells at 00c36390. |
| 00c36c80 | `CGridRestartVisitor::Visit` | `one-source:libpk visitor table 012b51c8 slot 0, 00c36c80` | Slot 0 at 012b51c8 is followed by the deleting destructor. CGridCursor::Restart at 00c36db0 dispatches this through slot 10 of Items. It calls 00c36480 to clear the emitter cells. |
| 00c36c90 | `CGridBeginVisitor::Visit` | `one-source:libpk visitor table 012b51d0 slot 0, 00c36c90` | Slot 0 at 012b51d0 is followed by the deleting destructor. CGridCursor::Begin at 00c36e00 wraps the origin argument in this visitor. It passes the origin at +4 to 00c361f0. |
| 00c36ca0 | `CGridEndVisitor::Visit` | `one-source:libpk visitor table 012b51d8 slot 0, 00c36ca0` | Slot 0 at 012b51d8 is followed by the deleting destructor. CGridCursor::End at 00c36e50 dispatches this through Items. It forwards to 00c36210, applying the distance range at +0x44 to the cube at +0x4c. |
| 00c36cb0 | `CGridFractionVisitor::Visit` | `one-source:libpk visitor table 012b51e0 slot 0, 00c36cb0` | Slot 0 at 012b51e0 is followed by the deleting destructor. Constructor 00c36d80 stores the fraction vector and this vtable. The visitor sends the vector to CAmbientZone::UpdateLevel at 00c36430, matching CGridCursorOwners.h. |
| 00c36db0 | `CGridCursor::Restart` | `one-source:libpk/CGridCursor.h Restart and UpdateCell at 00c36ea0` | When rebuilding, UpdateCell calls this before Begin. The 012b51c8 visitor goes to Items at +0x10. |
| 00c36e50 | `CGridCursor::End` | `one-source:libpk/CGridCursor.h End and UpdateCell at 00c36ea0` | UpdateCell ends the walk with this call. The 012b51d8 visitor goes to Items at +0x10. |
| 00c377a0 | `CSoundResource::ResetPeak` | `one-source:libpk/CAmbientEvent.h Peak at +0xc, Accumulate 00c377b0` | Clears the float peak to zero at the same offset where Accumulate raises the maximum. Called by the resource visitor at 00c2a450. |
| 00c37970 | `CAmbientSourceUpdateVisitor::Visit` | `one-source:libpk visitor table 012b5284 slot 0, 00c37970` | Slot 0 at 012b5284 is followed by the deleting destructor. Emitted by 00c37bf0 for the list at emitter +0x28. Dispatches to CAmbientSource::Update at 00c47300. |

## Cleanup records and binders

The exception entries `01214437`, `01214449`, `01214522` and `01214546` include the sources of `00c36340`, `00c36390`, `00c36db0` and `00c36e50`, respectively. The four address pairs keep the same membership as HEAD. `EH_PARENTS.tsv` and `SELF_MULTI_OK.tsv` document the relationships. The cleanup entries introduce no separate descriptive names.

The 00c2a460 adapter retains the existing CPlayer::OnModeActivityUpdate link to 00c37840. The existing CPlayer declaration triggers the same shared-header warning at HEAD. The batch places this row in HDR_AS_HEAD. The adapter at 00c37970 still binds the landed spelling for 00c47300. The operation follows the CAmbientSource::Update definition at that address.

## Pre-proof

- The pending checker accepted all 20 decisions against 40 ledger entries on the complete checkout. The CODEX reservation check returned `RESERVED_OK`. The tracker showed all 24 addresses open.
- The stock census worker compiled all 24 owners. The batch preparation found 25 spellings to change across 20 functions, including five caller bindings. The four cleanup entries use the parent symbols. The token pass covered the source and test edits, followed by hand ports for the new signatures and shared models.
- The batch checked the 16 owners outside the four exception-bearing parent and cleanup pairs. The cleanup files include their parents directly. For these eight objects the HEAD compile preceded the parent changes, and the new compile used the staged parents and shared header. Both used the catalog flags including `/EHsc`.
- All 24 whole objects passed `objeq_rename.py` under the final per-owner maps. The eight exception-bearing objects also passed `leafeq.py` with 65-byte parent functions and five relocations each. Step 7d uses the exception-handler name pairs in `LEAFEQ.tsv` so compiler-local label numbers can vary between checkouts. No owner gained a differing pick-any copy.
- The pipeline regrade with includers reported 1 MATCH and 23 RELOCATION_MATCH, all with behavior PASS. It used strict leaf checking on every row and strict headers on all except 00c2a460, as described above. The comparison of 22 header includers including cleanup sources found four preprocessing changes, all owned by this kit (`00c36390`, `00c36480`, `00c36c80`, `01214449`). The include gate carried all four cleanup inclusions. The header policy found no new warnings. The placeholder gate found no new placeholder identifiers.
- The vftable check returned identical diagnostics before and after for all eight objects defining tables. The four CParam tables at 012b50d4, 012b50dc, 012b51c8 and 012b51d8 retain HEAD's unresolved name diagnostics. No VT_ACCEPT exception was added.
- The census of 20 new spellings checked 29 outside candidate objects and found no definitions. The four references are existing calls from 00c36ea0 to Restart and End, and references from 00c36d80 and 00c36fb0 to CGridFractionVisitor::Visit.
- The five relocation changes replace names at existing targets using the actual callers. Self-only rows add no relocation witnesses. The descriptive table replaces the existing entry at 00c2a470 and adds 19. The final self table uses the measured MATCH for 00c377a0.

The batch's provisional LEFT file listed the four parents proven separately and three residual text matches outside its initial census. The follow-up census of all three matches found no residual binding. The name at 007122b0 is a different virtual method in NTCScriptedControl. The hit at 00c44b40 occurs only in a comment and the object calls 00c61c50. The hit at 01229630 is an STL template parameter named _ForwardIterator. The only relocation to 00c36480 in the table is the method call at 00c36c80, staged in this kit. The exceptions in `RESIDUAL_OK.tsv` record these cases.

## Full gate

The unmodified stock gate took 1,201 seconds on the base above. Its complete output is in `logs/gate.log`.

`KIT_CX_C8_AMBIENTCALLBACKS_1_GATES_PASS`

- The gate found no residual binders, orphaned symbols, new placeholder identifiers or new header warnings. It carried all four source inclusions. Three of the 20 direct header includers changed, all within this kit.
- All 24 objects graded MATCH or RELOCATION_MATCH with behavior PASS. The pre-proof grade breakdown was one MATCH and 23 RELOCATION_MATCH. The only pre-existing strict header exception was 00c2a460. The gate confirmed rename equality for 16 objects and leaf equality for the eight exception-bearing objects.
- No differing pick-any copy or stopping no-home copy was gained. All eight vftable objects passed with no VT_ACCEPT entry. The gate found no outside definer for any of the 20 new spellings and no strong-definition clashes. The 24 updated owner objects linked with no duplicate-definition diagnostics. HEAD had five diagnostic lines.
- Tracker moves were exactly 24 of 24 expected. Thirteen standin and seven split_unknown records became agree_descriptive. Four standin cleanup records became agree_std. No address outside EXPECTED_MOVES gained a spelling. No T3 entry was added.

LEFT: none.

## Landing

Queue subject: `land: Name libpk ambient visitors and their grid and zone methods (Codex kit CX_C8_AmbientCallbacks_1)`

Body: Name 13 libpk ambient visitors and seven related methods using their retail vtables, callers and existing shared models. Add the guarded zone declarations, update tests and keep the four cleanup entries paired with their parents. The stock gate verified all 24 moves and found no new outside definitions or differing pick-any copies.
