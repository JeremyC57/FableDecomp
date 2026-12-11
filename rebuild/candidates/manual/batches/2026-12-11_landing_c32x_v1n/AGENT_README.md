# C32X run v1n: Codex pass 32 row 0x009C5170 CFileInstaller::~CFileInstaller (new row with a test port; cleared by run v1)

Row: 0x009C5170 `??1CFileInstaller@@UAE@XZ`, 410 bytes. New row, C32V run form.
- Codex's source is unchanged.
- PDB sets: egor, fablewin. No BOUNDS line: the 416-byte extent is the body plus six INT3 bytes.
- The object also emits the two scalar-deleting destructors and both one-slot vtables, `??_7CFileInstaller@@6B@` and `??_7?$CTBaseSingleton@VCFileInstaller@@@@6B@`. vtgate2 is OK.
- STATUS before: HELD on TRK:009c6cc0 and TEST:port. v1 clears the first; this run does the second.

## Test port (tests/009c5170_test.cpp, from ovr/009c5170_test.cpp)
Codex's test linked production objects and a separate fixture.obj that supplied the `__imp__` kernel32 cells. The verifier links only the test object and the row object, and its gates reject linker symbol aliases. So the port:
- Defines FABLE_TEST_LINK_SUBJECT itself and links the row object.
- Runs the real kernel32 calls (Wine): real manual-reset events (with duplicated handles to watch them), a real critical section, and two real worker threads per trial. Each worker waits for its event, yields, then takes the installer's lock and sets its finished flag. It can only get the lock while the destructor has released it in its wait loop.
- Checks the destructor's order:
  - ClearBuffers runs under the lock, before any signal.
  - Both events are signalled; the two pause events are not.
  - All four handles are closed before the lock is released.
  - The lock is released and retaken in matched pairs, at least once when a worker is pending and never when both flags start set.
  - Members are destroyed after the handles are closed and the lock is gone: every payload is released and every owned buffer chunk is deallocated.
- Covers stack destruction (explicit destructor call) and heap deletion through `CTBaseSingleton<CFileInstaller>*` (the row's virtual scalar-deleting destructor).
- Defines models of the out-of-line callees: the CCriticalSectionLock ctor / Release / Lock / dtor (enter, or leave when locked, as the landed rows 0x00A62920 / 0x00A62960 / 0x00A62980 / 0x00A629A0 do, plus order checks); ClearBuffers as a checkpoint only (the landed 0x009C5110 frees the buffers under its own nested lock); the two list clears (the shared STLport body); __destroy_aux; ~CBufferChunk (the body 0x009C6D60 expands); and Codex's CMemoryAllocator fixture folded in. The erase leaves of the empty string trees and ~CActiveFile `require(false)`.
- DeleteCriticalSection runs for real but the test cannot observe it (Codex's import-cell fixture did). Its call and position (after the four closes, before member destruction) are covered by the bytes only (RELOCATION_MATCH: the `__imp__DeleteCriticalSection@4` relocation).
- Runs 216 trials. It passed 6 runs out of 6 (about 2 s each).
- DEBT: R-HOSTMODEL (DEBT.tsv).

## Gates
- **Grade:** RELOCATION_MATCH PASS, strict and plain, test links-row. Purity genuine. No banned text.
- **pk_all:** 4 EQ (the set / map / two _Rb_tree destructors), 32 NOADDR, no NEQ.
- **objcheck9:** 1 bad at HEAD (the std clear spelling is not bound until this run's add), 0 bad with v1's self symbol and this run's adds (evidence/OBJCHECK9_after_v1.txt).
- **Link:** 0 own duplicates at HEAD, and 0 with v1's new object (evidence/LINK_with_v1.txt).

## Table (TABLE_CHANGES.tsv: three adds, witness 0x009C5170)
- `_List_base<CCountedPointer<const CFileInfo> >::clear` -> 0x009C6CC0 (v1's new self spelling).
- `_List_base<CActiveFile>::clear` -> 0x009C71A0 (its own self spelling).
- `??_7?$CTBaseSingleton@VCFileInstaller@@@@6B@` -> 0x0129B414.

## Tracker
- evidence/TRACKER_SIM.tsv: the increment on top of v1, 0x009C5170 `-` -> agree_pdb and 0x0129B414 `-` -> agree_pdb.
- evidence/TRACKER_SIM_combined_v1_v1n.tsv: v1 + v1n together.
- evidence/TRACKER_SIM_without_v1.tsv: this row on HEAD alone, where 0x009C6CC0 splits. That is why v1 lands first.

## Follow-up, not in this run
The landed rows at the two scalar-deleting-destructor addresses still carry other selves:
- 0x009C7900 is `?ScalarDeletingDestructor@CFileInstaller@@QAEPAXI@Z` (rtti_identified).
- 0x009C5B60 is `??_GCTBaseSingleton@@UAEPAXI@Z`, which is unparameterized.

The new object emits `??_GCFileInstaller@@UAEPAXI@Z` and `??_G?$CTBaseSingleton@VCFileInstaller@@@@UAEPAXI@Z` for them. Codex's PROBES flags them for an integration review. The tracker sim shows no move or split for either. Both emitted bodies have the same instructions as retail 0x009C7900 (30 bytes) and 0x009C5B60 (31 bytes), relocations aside (objdump against the retail disassembly).

## T3_PORT_QUEUE lines settled
None. T3_PULL.tsv is empty.

## Landing order
After v1.
