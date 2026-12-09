# run setplay (agent NFB19, 2026-12-09): 0x00C59880 takes the GameCODA SDK self CSalBaseVoice::SetPlayBuffer, with its binder port 0x00C5A2E0 (PRIORITY nfb6)

2 rows, both ACCEPT, MATCH / RELOCATION_MATCH + test PASS, strict headers + strict leaf and non-strict. FABLE_ROOT wt_BEH69 at cbf7f3fdea
(orig/ also equals the main checkout after the queue landing). Cut S of NFB18's "bufdef+queue" group; independent of bufdef and queue.
No header change.

## Self respell (R-NFB4-3, answered by NFB18 as F-NFB18-1: the old self is a propagated label, not a fold)
| address | was | now (one-source:gamecoda-sdk) | SDK v retail |
|---|---|---|---|
| 00c59880 | ?AddExclusiveObserver@CObservable@@QAEXJJ@Z | ?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z | 10 bytes identical |
- Source on engine/CSalBaseVoice.h (existing opt-ins; the same four macros as the slot36 rows): `m_pcBuffer = &rBuffer;`.
- Test re-authored as production-linked (HEAD's was a self-contained mirror of another struct): raw storage at the header layout, a
  test-only derived accessor for the protected member, checks +0x0C for both bResume values and that no other byte changes. Prints the catalog
  pattern `00c59880_TEST PASS`.
- DESCRIPTIVE_NAMES.tsv: 1 line, ADDED (no line for 00c59880 at HEAD). It is NFB18's staged line with the [STAGED] tag removed.
- SELF_SYMBOLS.tsv: 1 line, replaces HEAD's. relabel.tsv: CSalBaseVoice SetPlayBuffer.

## Binder port 0x00C5A2E0 (self unchanged, RESULTS col 3 == col 4)
- The closing base call `CCodaVoice::SetBuffer(buffer, resume)` becomes
  `reinterpret_cast<CSalBaseVoiceSetPlayBufferView*>(this)->CSalBaseVoiceSetPlayBufferView::SetPlayBuffer(*reinterpret_cast<const CSalBuffer*>(buffer), resume)`.
  The view is `struct CSalBaseVoiceSetPlayBufferView : CSalBaseVoice { using CSalBaseVoice::SetPlayBuffer; };`. It is row-local and declares
  no function. SetPlayBuffer is protected and the stand-in CSoftwareVoice does not derive from CSalBaseVoice, so the call needs an access path.
  - A first draft used an inline forwarder. VC7.1 expanded it at the call site but also emitted it as a 5-byte COMDAT (`?Call@...`). That is a
    made-up symbol, so it was replaced; pk_all now finds nothing gained.
  - The alternative was a `friend` opt-in in the shared header, which would name a stand-in class there. It was not used.
- The stand-in CCodaVoice loses its slot-18 `SetBuffer` declaration. The base keeps 18 slots, so CSoftwareVoice::SetBuffer is still slot 18
  and slots 19-21 keep their offsets (the bytes prove it).
- The row adds the four CSalBaseVoice macros and `#include "engine/CSalBaseVoice.h"`, plus a 6-line comment. Nothing else changes.
- evidence/BINDIFF.txt: identical .text bytes (instructions + relocation kinds) and raw bytes v HEAD. The symbol sets differ only by
  ?SetBuffer@CCodaVoice@@... -> ?SetPlayBuffer@CSalBaseVoice@@....

## The cut and its closing proof: evidence/CUTS.tsv, evidence/REFGRAPH.tsv
- **Code references:** the only retail code reference to 0x00C59880 is the call at 0x00C5A3B1 in 0x00C5A2E0, a row of the run.
- **Other references:** the .rdata references are vftable slot 18 entries with no landed emitter and no binding.
- **Bindings:** its one reloc_bindings line is respelt.
- **B rows:** none references it.

## reloc_bindings lines (TABLE_CHANGES.tsv)
| action | symbol | target | witness |
|---|---|---|---|
| delete | ?SetBuffer@CCodaVoice@@UAEXPAVCSoundBuffer@@_N@Z | 00c59880 | 00c5a2e0 |
| add | ?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z | 00c59880 | 00c5a2e0 |

## Gates
- **Grades:** new ns / st MATCH + RELOCATION_MATCH, PASS. HEAD st had LEAF_MISMATCH on 00c59880, which is now cleared.
  - In the after state (after2.sh) the only warning left is HEAD's own GetDesc alias RELOC_NAME on 0x00C5A2E0 (0x00C3C4A0, accepted earlier).
    The SetPlayBuffer RELOC_NAME is gone once the run's tables are applied.
- **Objects:** relsym 2 objects, 0 problems. pk_all finds nothing gained and no NEQ. symeq finds no ??_G / ??_E / ??1. purity: genuine x2.
  passchk: OK.
- **Tracker:** one move, 00c59880 split_unknown -> agree_descriptive (EXPECTED_MOVES.tsv).
- **Re-witness:** 0 missing. The one other_spelling pair is HEAD's GetDesc alias at 0x00C3C4A0, which is unchanged.
- **land_check:** pre stops only at the open NFB19 claim (expected). The rest (lcrest) PASS.
