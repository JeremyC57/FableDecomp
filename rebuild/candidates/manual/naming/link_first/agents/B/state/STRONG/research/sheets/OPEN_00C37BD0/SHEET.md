# OPEN_00C37BD0: the visitor constructor 00c37bd0 and its caller 00c37c40

## Names (descriptive; owner rule of 2026-11-25 allows them)
- 00c37bd0 `??0CCreateEntryVisitor@@QAE@PAVCSoundEmitter@@@Z`. Vtable 0x012B528C; its slot 0 (00c379f0) sends each item to the emitter's CreateEntry 00c37990. The stem is already used in 00c37c40's source, and CAllocateVisitor 00c36270 / 00c362f0 is the same pattern in the same module.
- 00c37c40 `?CreateEntriesForSource@CSoundEmitter@@QAEXXZ`. The class is the landed spelling for vtable 0x012B5370 (00c37a00, 00c37a10, 00c37a30, 00c37a40, 00c37ad0).
- Searched without a result: the GameCODA SDK (both CODAApi libraries), SR18's libpk lists (this pass); PDB names, retail strings, sibling sources (SR7's pass).
- Do not merge it with CEmitterCreateEntryVisitor (vtable 0x012B44B8, 00c2bab0): another class, which walks emitters instead of items.

## Rows to edit (3; four unwind rows follow without an edit)
- New header rebuild/include/libpk/CSoundEmitter.h (drafts/CSoundEmitter.h).
- 00c37c40 owns the unit and defines both bodies. 00c37bd0 becomes a thin row that includes it (Option S, GOTCHAS 2026-11-24), so there is one definition and no copy to compare.
- 00c37c90 calls 00c37c40 as `Init2` today; it takes the new name.

## Settled: do not decide again
- The constructor body must be visible, called, and outside auto_inline(off): retail keeps `this` in edx across the call.
- The landed pair already compiles in this form (local model, /EHsc). The draft changes names and moves the model to the header.
- CEmitterSourceItems exists because PKCTRList<T> is abstract and cannot be a member.

## Other sheets
- No other sheet or claim names 00c37bd0, 00c37c40 or 00c37c90.

## Follow-ups (not in this kit)
- 00c379f0 (slot 0, later `?Visit@CCreateEntryVisitor@@UAEXPAX@Z`) and 00c37f20 (deleting destructor) are held by account A.
- 00c37f10 is `??1CCreateEntryVisitor@@UAE@XZ` and can become a thin row of this unit together with 00c37f20.
- 00c36270 / 00c362f0 define CAllocateVisitor's constructor twice in the same way; the same Option S edit fits.
- The emitter's constructor and destructor (00c37c90, 00c37da0) still have stand-in class names.

## Read or inferred
- Read: the bytes of all addresses above, the only caller of each, the landed sources and tables.
- Inferred: that the drafts compile and match. Nothing was compiled; a reader check found no missing header and no class defined twice.
- To check first: 00c37bd0 under /EHsc (its row has no flags today), then 00c37c40 (75 bytes in the oracle) and 00c37c90 (263).

STATUS: READY TO TRY (compile 00c37c40, 00c37bd0, 00c37c90; re-grade 01214687, 01214699, 012146a4, 012146ac)
