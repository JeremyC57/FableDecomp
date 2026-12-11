# Landing c32x_v1n (2026-12-11): 0x009C5170 CFileInstaller::~CFileInstaller from the Codex pass 32 return

Agent C32X; coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates, after the in-place unit
`batches/2026-12-11_landing_c32x_v1` (which respells its callee 0x009C6CC0 and clears the hold) in the same working tree; both go in one commit.
Codex's source is used unchanged; the test is a C32X port. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x009C5170 | CFileInstaller::~CFileInstaller (`??1CFileInstaller@@UAE@XZ`, Ego_r + FableWin) | RELOCATION_MATCH |

## Test port
Codex's test needed production objects plus a fixture supplying the `__imp__` import cells, which the verifier cannot link. The port links the
row object and runs the real kernel32 calls under Wine (real events, a real critical section, two worker threads per trial), checking the
shutdown order, stack destruction and heap deletion through `CTBaseSingleton*`, and the payload and buffer-chunk releases: 216 trials, PASS
(6 of 6 runs).

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS (links-row); purity genuine; pk_all 4 EQ,
  32 NOADDR, 0 NEQ; vtgate2 OK; objcheck9 0 bad with v1's self and this run's adds; full-definer /FORCE link 0 duplicates, also with v1's object.
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest line OK; multi-target 20 -> 20.
- **Tracker:** exactly the 2 expected moves on top of v1 (0x009C5170 and the vftable 0x0129B414 `-` -> agree_pdb), 0 new splits.

## Table
Three adds, witness 0x009C5170: v1's `_List_base<CCountedPointer<const CFileInfo> >::clear` at 0x009C6CC0,
`_List_base<CActiveFile>::clear` at 0x009C71A0, and `??_7?$CTBaseSingleton@VCFileInstaller@@@@6B@` at 0x0129B414.

## Debt
- **Test models the out-of-line callees the verifier cannot link** (CCriticalSectionLock, ClearBuffers as a checkpoint model;
  DeleteCriticalSection runs but is covered by the bytes only): R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5.
- **Open integration item:** the landed rows 0x009C7900 and 0x009C5B60 still use self spellings the new object emits as proper `??_G` symbols;
  a later respell run (tracker shows no move or split for either today).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
