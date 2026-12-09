# run ds3 (agent NFB35, 2026-12-09): DS output cut 3 of 3 -- constructors, destructors, scalar deleting destructors, the slot-4 base default, and the binder 0x00C3EC80

**Base:** gated on wt_BEH69 + runs csd, ds1, ds2 in a sandbox. All three have since landed on main, and this run's orig/ files, header and
table lines compare equal on main (evidence/GATES.txt, BASE_CHECK.txt), so on main it is an ordinary run, no stack left.
**Needs at landing:** CATALOG_CHANGES.tsv applied BEFORE the lander (one line: 0x00C56D60 gets `/O2 /Oy /W3 /Ob1`); TABLE_CHANGES 7 deletes
+ 6 adds; T3 pulls nf372 and nf404 (T3_PULL.tsv); relabel.tsv 7 lines; 9 descriptive lines (7 rows + 2 vftables, replacing by address).
HEADERS/engine/CSalOutputDs.h is byte-identical to main's landed file (no header change). **pk stage:** 3 by-name findings of the kind
waived for csd, evidence/PK_LANDING_FINDINGS.md (ruling RN-NFB35-5).

| row | self (old -> new) | basis |
|---|---|---|
| 0x00C572F0 | `??0CGroupA_00c3ec80@@QAE@XZ` (source leaf) -> `??0CSalOutputDs@@QAE@XZ` | one-source:gamecoda-sdk |
| 0x00C57310 | `??1CDisplayManager@@QAE@XZ` -> `??1CSalOutputDs@@UAE@XZ` (/EHsc, unchanged flag) | slot-position (SDK fork; body differs) |
| 0x012162B0 | unwind funclet of 0x00C57310: parent self | (funclet; agree_std) |
| 0x00C573C0 | `?CDisplayManager_scalar_deleting_destructor@@YIPAXPAVCDisplayManager@@HI@Z` -> `??_GCSalOutputDs@@UAEPAXI@Z` | slot-position |
| 0x00C56D30 | `??0C3DAnimationUtil@@QAE@XZ` -> `??0CSalOutputDsReverb@@QAE@XZ` (T3 nf372) | one-source:gamecoda-sdk |
| 0x00C56D60 | `??1CVtable_012b8d98@@UAE@XZ` -> `??1CSalOutputDsReverb@@UAE@XZ` (**flag /Ob1 added**) | one-source:gamecoda-sdk |
| 0x00C56E40 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@...` -> `??_GCSalOutputDsReverb@@UAEPAXI@Z` | slot-position |
| 0x00C572C0 | `?Get@T@@QAE_NH@Z` -> `?CreateReverbBuffer@CSalOutput@@UAE_NI@Z` (T3 nf404) | style |
| 0x00C3EC80 | unchanged `?CreateSwDirectSound@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z` | binder port: `new CSalOutputDs` / `new CSalOutputDsReverb` from the header replace the two classes named by address |
| 0x01215140, 0x0121514B | unchanged (parent self) | sources byte-equal to main's; in the run only so that they are re-graded on the changed parent |

The stand-in names `CDisplayManager` / `C3DAnimationUtil` / `CLandscapeBackgroundPatch` on these rows were never the real classes of those
names (the real `??1CDisplayManager@@UAE@XZ` is 0x009C01C0); the run removes them and the stand-in vftable spellings with them.

## Row notes
- The two `??_G` rows are thin rows that `#include` the CONSTRUCTOR row of their class (0x00C572F0, 0x00C56D30): the compiler emits `??_G` with the
  vftable, and in a TU where the destructor body is not visible it has retail's call form. They have no code of their own.
- 0x00C57310 `#include`s the landed row 0x00C57010 (`Release`, run ds1): retail's destructor has `Release()` expanded in line.
- The constructor rows and 0x00C57310 define B's two inline-destructor opt-ins (FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS,
  FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR), so their pick-any copies of the base members equal retail (`??_GCCodaObjectBase` EQ at 0x00C3C840).
- **0x00C56D60 /Ob1.** The leaf is the same 11 bytes with and without it. The flag is for the TU's pick-any `??_GCSalOutputDsReverb`: without it
  the destructor is expanded into `??_G` (36 bytes, NEQ at the table address 0x00C56E40: a gained copy the landing gate holds, NF532-4); with it
  the copy is retail's 30-byte call form (EQ). Why this is retail's flag and not a workaround: retail's `??_G` 0x00C56E40 calls the destructor
  and lies at the end of the class's contiguous block (0x00C56D30 ctor, 0x00C56D50 inline GetMinBufferSamples, 0x00C56D60 dtor, 0x00C56D70
  CreateReverbBuffer, 0x00C56E40 `??_G`), so it came from the TU that defines the destructor; that TU gives the call form only under /Ob1
  (tested: destructor alone and constructor-then-destructor order both expand it under /Ob2; the vendor's SDK 2.10 object, an /Ob2 build, has
  the 36-byte form). Two checks made after the gate pass (evidence/OB1_UNIT_CHECK.txt): (1) the TU's other three rows (0x00C56D30, 0x00C56D70 of
  run ds2, 0x00C56E40) compile to SAME under /Ob1 as well, so one /Ob1 unit reproduces every function of the class; (2) the 16 landed rows of
  0x00C6CA20..0x00C71400 that carry /Ob1 are GameCODA TUs of the same library (CSalRender = SalRender.obj, CSalRenderPanDelay, the voice-effect
  classes: constructors, destructors and `??_G` rows), so /Ob1 is already the landed reading of other units of this library. Still an
  inference: that the retail unit was built /Ob1 (it is the flag that explains the bytes; the vendor's 2.10 build is /Ob2). Only 0x00C56D60
  gets the flag in this run; the three other rows are DEBT D-NFB35-5. Ruling RN-NFB35-6.
- 0x00C572C0: the base default of the retail-only slot 4. The reference census (evidence/SLOT4_REFERENCES.txt) finds the body only as slot 4 of
  six CSalOutput-family vftables: that is the second source T3 nf404 asked for; the name is the slot name B's header declares (descriptive).

## Tables
- TABLE_CHANGES.tsv deletes (stand-in spellings whose only witnesses are in this run): `??0CGroupA_00c3ec80@@QAE@XZ 00c572f0 00c3ec80`,
  `??0CGroupB_00c3ec80@@QAE@XZ 00c56d30 00c3ec80`, `??_7CGroupA_00c3ec80@@6B@ 012b8df8 00c572f0`, `??_7CDisplayManager@@6B@ 012b8df8 00c57310`,
  `??_7CDisplayManagerBase_00c57310@@6B@ 012b5868 00c57310`, `??1CVtable_012b8df8@@UAE@XZ 00c57310 00c56d60`, `??_7CVtable_012b8d98@@6B@ 012b8d98 00c56d60`.
  Adds: `??_7CSalOutputDs@@6B@ 012b8df8 00c572f0`, `??_7CSalOutputDsReverb@@6B@ 012b8d98 00c56d30`, `??0CSalOutputDs@@QAE@XZ 00c572f0 00c3ec80`,
  `??0CSalOutputDsReverb@@QAE@XZ 00c56d30 00c3ec80`, `??1CSalOutputDs@@UAE@XZ 00c57310 00c56d60`, `??1CSalOutputDsReverb@@UAE@XZ 00c56d60 00c56e40`
  (the last four are the lines the witness stage derived in the first pass).
- EXPECTED_MOVES.tsv, 10 moves: 00c572f0 standin, 00c57310 split_unknown, 00c573c0 agree_unverified, 00c56d30 split_fixable, 00c56d60 standin,
  00c56e40 standin, 00c572c0 standin, 012b8df8 split_fixable, 012b8d98 standin -> agree_descriptive; 012162b0 agree_unverified -> agree_std.
  0x00C3EC80 and its funclets do not move. No address leaves the tracker. From-states were measured on the worktree.
- T3_PULL.tsv: nf372 (0x00C56D30), nf404 (0x00C572C0).

## Gates
evidence/GATES.txt. 11 rows PASS (RELOCATION_MATCH x10, MATCH x1) non-strict and strict on the HEAD the run meets and in the after sandbox;
witness 12 / 12, nothing derived; tracker sim = expected moves; purity genuine; tests unchanged. Open at hand-back: the 3 pk by-name findings
(waiver needed), and the fact that the chain ran on the worktree sandbox, not on main.

## Verified v inferred
Verified: the grades; every pick-any copy with a table address reads EQ after the two fixes; the retail byte quotes; the equality of orig/,
header and table lines with main. One source (SDK): the class and member names. Inferred: the /Ob1 reading of the retail TU; that the
from-states of EXPECTED_MOVES are the same on main as on the worktree.
