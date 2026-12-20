# CX1_CODADTOR_1: the GameCODA 2D and 3D source destructors (CCoda2DSource / CCoda3DSource) land in their implicit form under their SDK names instead of the shared `_Forward` stand-in

CX1 link-first hand kit (group 1, collisions (the free forwarder stand-in `_Forward`, 56 homes); implicit destructors (owner decision 2026-12-19, CX1_DEFDTOR_1 form)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CODADTOR_1.tsv`, `logs/edits.patch`). Built at 01d78d3928. Gated at 01d78d3928: `KIT_CX1_CODADTOR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00C3D0D0 `??1CCoda2DSource@@UAE@XZ` (was `_ForwardTarget_00c3cf40`), 0x00C3D0E0 `??1CCoda3DSource@@UAE@XZ` (was `_ForwardTarget_00c3cf40`).

**Headers.** Two guarded opt-ins, add-only (the existing declaration line is wrapped, not edited): engine/CCoda2DSource.h FABLE_RETAIL_CCODA2DSOURCE_IMPLICIT_DTOR and engine/CCoda3DSource.h FABLE_RETAIL_CCODA3DSOURCE_IMPLICIT_DTOR leave the destructor undeclared, so VC7.1 generates it. Only the two kit rows define them; CCoda2DSource.h's size assert is line-pinned (FABLE_STATIC_ASSERT_AT(27, ...)) and CCoda3DSource.h has none.

**Form.** Each row is the class's implicit destructor emitted by the DEFDTOR emission harness (an anonymous-namespace qualified call, never called): RELOCATION_MATCH, 5 bytes, the tail jump relocation naming ??1CCodaSource@@UAE@XZ. Implicit destructors land outside rule 3 (owner decision 2026-12-19, CX1_DEFDTOR_1).
**Names.** GameCODA SDK names (one source): DESCRIPTIVE.tsv lines. No PDB name set has GameCODA classes.
**Callee still unresolved (ruled, coordinator 2026-12-20).** Both rows now bind ??1CCodaSource@@UAE@XZ at 0x00C3CF40. That row still defines the made-up ??1CAIStateGroup_CreatureUseCoverBase@@QAE@XZ (the real ~CAIStateGroup_CreatureUseCoverBase is 0x00902F71, MAE, Ego_r + FableWin; that class is 80 bytes, while 0x00C3CF40 destroys a member at +0x54), so the binding stays unresolved until the planned kits CX1_CODAQ_1 (CircularQueue -> CCodaBufferQueue) and CX1_CODASRC_1 respell it. It replaces the equally unresolved _ForwardTarget_00c3cf40.
**Left (3, ruled shape (b)).** 0x00C3D8B0 and 0x00C3D910 (slot-0 vector deleting destructors of the 2D / 3D vftables, placeholder selves ??_ECUnprovenObject_*) and 0x00C449A0 (an unreferenced deleting destructor on the free stand-in) keep their old callee spellings, which no row defined at HEAD either. Renamed, not cleared.
**Found while preparing.** 0x00C44170 (landed ?Close@CMarkedBufferOwner@@UAEXXZ) is CCodaSource::Release (NAME_FIXES, kit CX1_CODASRC_2), and 0x00C44550 (landed ?Release@CircularQueue@@QAEXXZ) is byte-identical to CODAApi.lib CodaBufferQueue.obj ?Release@CCodaBufferQueue@@AAEXXZ (kit CX1_CODAQ_1).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00C3D0D0 (`_global::TailJmp__CAIStateGroup_CreatureUseCoverBase_00c3d0d0` -> `CCoda2DSource::~CCoda2DSource`), 0x00C3D0E0 (`_global::TailJmp__CAIStateGroup_CreatureUseCoverBase_00c3d0e0` -> `CCoda3DSource::~CCoda3DSource`).

**Link items renamed (2).** 0x00C3D0D0 0x00C3D0E0 (renamed off the 56-home `_Forward` stand-in; their deleting destructor rows keep the old callee spellings, and the shared callee ??1CCodaSource@@UAE@XZ is defined once 0x00C3CF40 is respelt)

**Link items cleared (0).** none fully cleared: the two addresses leave the 56-home `_Forward` collision; CCodaContext::Create 0x00C3DFD0's two bindings now name defined spellings; the callee ??1CCodaSource@@UAE@XZ waits for CX1_CODASRC_1.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 3 lines (LEFT.tsv): owner 0x00C3D8B0, target 0x00C3D0D0 (binder respell left (ruled shape (b), CX1_CODADTOR_1): 0x00C3D8B0 is slot 0 of the 2D source vftable 0x012B7B88, a vector deleting destructor row on the placeho); owner 0x00C3D910, target 0x00C3D0E0 (binder respell left (ruled shape (b), CX1_CODADTOR_1): 0x00C3D910 is slot 0 of the 3D source vftable 0x012B5AB0, a vector deleting destructor row on the placeho); owner 0x00C449A0, target 0x00C3D0D0 (binder respell left (ruled shape (b), CX1_CODADTOR_1): 0x00C449A0 is an unreferenced deleting destructor (no vftable slot, no caller) on the free stand-in self ).

## Landing
- Queue subject: `land: the GameCODA 2D and 3D source destructors (CCoda2DSource / CCoda3DSource) land in their implicit form under their SDK names instead of the shared `_Forward` stand-in, 2 rows, 0 tracker moves (CX1 kit CX1_CODADTOR_1)`
- Body: `The GameCODA 2D and 3D source destructors (0x00C3D0D0, 0x00C3D0E0) shared the free forwarder stand-in `_Forward`; each now lands as its class's implicit virtual destructor (a tail jump to the CCodaSource destructor 0x00C3CF40) under its GameCODA SDK name on the shared CCoda2DSource / CCoda3DSource headers, with descriptive_names lines; the callee stays unresolved until 0x00C3CF40 is respelt (CX1_CODASRC_1). Built at 01d78d3928: 0 moves expected (none).`
