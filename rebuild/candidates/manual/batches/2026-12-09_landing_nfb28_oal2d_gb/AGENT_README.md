# run oal2d_gb (agent NFB28, 2026-12-09): slot 19 of the OpenAL 2D voice, ?GetBufferID@CSalOpenAL2DVoice, and the inline it expands (2 rows)

**Stacks on run oal23** (needs its HEADERS/engine/CSalOpenAL2DVoice.h opt-in FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID; land oal23 first).
**Needs at landing:** HEADERS/engine/CSalBuffer.h (+8 lines) and CSalOpenALBuffer.h (+17 lines), add-only, both carry account B's opt-ins;
TABLE_CHANGES 1 delete; relabel 2; DESCRIPTIVE_NAMES 2 (both replace existing libpk-style lines, by address). No catalog change, no T3
line, HAND_TABLE_CHANGES empty. Base: wt_BEH69 = main at e7eb469b38.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C73340 | `?GetSampleData@CAudioDeviceOpenAL@@UAEJPAUCAudioSample@@PAPAX@Z` -> `?GetBufferID@CSalOpenAL2DVoice@@MAEHAAVCSalBuffer@@AAI@Z` | natural TU: `return rBuffer.GetOpenALBuffer().GetStereoID(ruiID);` on the shared headers |
| 0x00C732F0 | `?GetPlaybackData@CSampleData@@QAEJPAPAX@Z` -> `?GetStereoID@CSalOpenALBuffer@@QAEHAAI@Z` | thin row of 0x00C73340 (the inline member's COMDAT) |

## Evidence (verified)
- sdkcmp2 (evidence/SDKCMP.txt): 0x00C73340 v SDK 2.10 SalOpenAL2DVoice.obj `?GetBufferID@CSalOpenAL2DVoice` 62 bytes, 23 / 23 instructions,
  0 structural, 0 layout; 0x00C732F0 v `?GetStereoID@CSalOpenALBuffer@@QAEHAAI@Z` 57 bytes, 22 / 22, 0 / 0. Both SDK bodies call
  `?MakeStereoBuffer@CSalOpenALBuffer@@AAEHXZ`; retail calls 0x00C4DE00, landed under that self.
- 0x00C73340's only retail reference is slot 19 of `??_7CSalOpenAL2DVoice@@6B@` 0x012B8D48 (run oal23); 0x00C732F0 has no retail
  reference and sits directly before 0x00C73340, as the SDK object emits the inline's COMDAT beside its one user.
- One VC7.1 TU emits both functions byte-equal (and the 4-byte `?GetOpenALBuffer@CSalBuffer` COMDAT, NOADDR in pk: no retail address claimed).

## Headers (add-only; default off; name them to account B)
- engine/CSalBuffer.h: `FABLE_RETAIL_CSALBUFFER_GETOPENALBUFFER` (inline public accessor `GetOpenALBuffer()`).
- engine/CSalOpenALBuffer.h: `FABLE_RETAIL_CSALOPENALBUFFER_GETSTEREOID_INLINE` (the inline body of the already-declared `GetStereoID`,
  placed after the class and its size assert, so no assert line moves).
- logs/ppid.txt: 101 landed includers, all `same`; no landed file defines either macro. No macro retired.

## Tables
- delete `?MakeStereo@CSampleData@@QAEJXZ 00c4de00 00c732f0`. Census (rule a): `CSampleData` / `CAudioDeviceOpenAL` occur in no landed
  source or test outside the two run rows; no witness to move. The new callee spelling is 0x00C4DE00's landed self (no new line: pk EQ).
- 0x00C4DE00 still has one stand-in binding from outside the run: `?KeepShadowCopy@CAudioSoundBuffer@@QAEJXZ` witnessed by 0x00C4E1B0
  (flag F-NFB28-4), so its tracker bucket (split_unknown) does not move.

## Gates
| gate | result |
|---|---|
| grade HEAD / new, ns + strict | 2 PASS each, EXIT 0 (WARN STANDIN_LEAF = catalog label, cured by relabel.tsv) |
| after sandbox (stacked on oal23) | 2 PASS ns and strict, EXIT 0 |
| pk (worktree tables) | 0 NEQ; 1 EQ + 1 NOADDR (`?GetOpenALBuffer@CSalBuffer`) per object |
| witness / purity / passchk | control 5 of 5 (stacked tree); genuine / genuine; tests unchanged |
| ppid | 101 same; control: 0x00C73340 DIFF |
| B rows regrade (sandbox root, oal23 + this run headers at landed paths) | B 0x00C71E10 / 0x00C71E90 / 0x00C724F0 / 0x00C5B7C0 and 0x00C4DE00: 5 of 5 PASS ns and strict, EXIT 0 (evidence/B_ROWS_REGRADE.txt) |
| land_check | pre stops only at the open claim; rest PASS (no T3 line) |
| tracker sim (oal23 + this run) | this run adds no move: both rows are agree_descriptive before and after (style line -> one-source line); EXPECTED_MOVES.tsv is header-only |

## Inferred
- The parameter names and the `int result` local of GetStereoID are mine; the SDK gives only the symbol and the bytes.
- Constness / access (`MAEH...` protected virtual; `QAEH` public) come from the SDK symbols only (one source).
