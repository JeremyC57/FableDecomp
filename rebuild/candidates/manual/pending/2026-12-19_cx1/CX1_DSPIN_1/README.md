# CX1_DSPIN_1: CBaseOutputPin's implicit destructor defines its DirectShow name instead of the shared `_Forward` stand-in

CX1 link-first hand kit (group 1, collisions (the free forwarder stand-in `_Forward`, 56 homes); implicit destructors (owner decision 2026-12-19, CX1_DEFDTOR_1 form)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_DSPIN_1.tsv`, `logs/edits.patch`). Built at edf289ba94. Gated at edf289ba94: `KIT_CX1_DSPIN_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00CA85E0 `??1CBaseOutputPin@@UAE@XZ` (was `_ForwardTarget_00ca7c80`).

**Headers.** No header change. The row includes the shared engine/CBaseOutputPin.h (opt-in FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23).

**Form.** The class's implicit destructor emitted by the DEFDTOR emission harness (an anonymous-namespace qualified call, never called): RELOCATION_MATCH, 5 bytes, the tail-jump relocation naming the landed base destructor.
**Names.** DirectShow SDK name (one source): DESCRIPTIVE.tsv line; the funclets' existing bindings are the second reading.
**Not in this kit.** The two CGenericList<T> destructors 0x00CA7A10 / 0x00CAEEA0 (same `_Forward` stand-in): their funclet callers bind placeholder spellings (??1CMember_00ca7a20, ??1CVsyncCallbackTimerInfo_00cabe00) from their parents' local models, so they need those parents respelt first.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00CA85E0 (`_global::TailJmp__CVolumeData_00ca7c80_00ca85e0` -> `CBaseOutputPin::~CBaseOutputPin`).

**Link items cleared (1).** 0x00CA85E0 leaves the 56-home `_Forward` collision and defines the spelling its funclet callers bind.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00ca85e0 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CBaseOutputPin's implicit destructor defines its DirectShow name instead of the shared `_Forward` stand-in, 1 rows, 1 tracker moves (CX1 kit CX1_DSPIN_1)`
- Body: `0x00CA85E0, a 5-byte tail jump to CBasePin's destructor, shared the free forwarder stand-in `_Forward`; it now lands as CBaseOutputPin's implicit virtual destructor under its DirectShow BaseClasses name on the shared CBaseOutputPin header, the spelling its two EH unwind funclets already bind. Built at edf289ba94: 1 moves expected (standin -> agree_descriptive).`
