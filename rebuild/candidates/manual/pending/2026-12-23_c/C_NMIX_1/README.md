# C_NMIX_1: the two full-HRTF renderers get their classes, and 14 rows of the mixer the platform object

Account C kit, made on C's second machine. 57 rows, 30 new tests and 27 revised ones, 2 new shared headers, one shared header with one switch that is off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at 6abb1be221, gated at 692a9641d7.

**On top: what needs reading**

- **Two classes without a name get one.** The class table 0x012BEDCC belongs to `CSalRenderHrtfMMX`, a class of the GameCODA SDK 2.10: eight functions of the SDK's own object have exactly the instructions of Fable.exe, two more differ by a lock that is in line and by one block size (section 1). One source: no PDB and no RTTI has GameCODA classes.
- **0x012BEDE0 is called `CSalRenderHrtfSSE2`, a descriptive name.** The SDK has no SSE2 class of this family. Searched: Fable.exe, FableWin.exe, ego_r.exe, the three PDBs, the GameCODA 2.10 libraries. The functions are the twins of the MMX class, one by one, and the SDK has SSE2 classes beside MMX classes for `PanDelay`, `Pan` and `Disable`.
- **`mmxMemcpy128` 0x00C70040 and `sse2Memcpy128` 0x00C70A60 are descriptive names,** in the style of `mmxMemcpy192`, `mmxMemcpy64` and `sse2Memcpy64` of the SDK. They were called a member of `CPreTransposedBoneMatrix`, with which they have nothing to do.
- **26 lines of DESCRIPTIVE.tsv,** one for each function of the two classes and the two copy functions; the eight older lines of these addresses are replaced, the two `generated:link-only` ones among them.
- **23 addresses move in the name tracker, all to `agree_descriptive`** (EXPECTED_MOVES.tsv): the two class tables and 18 functions of the two classes from `standin`, the two copy functions and `g_pSal` 0x0143BC2C from `split_unknown`. The builder forecast two of them, as `agree_std`; the file states what follows from the lines of DESCRIPTIVE.tsv and the binding table, and the tracker measured the same.
- **The class tables were wrong at HEAD** (four of five slots by another name than the function in them, and a made-up third class in the deleting destructors). Now all five slots of both agree (section 2). The names of the two tables are bound by this kit; Fable.exe has no RTTI for them.
- **0x00C55270 comes from C_NMIX_17** with the edits that kit had for it; its 14 thin rows come with it. C_NMIX_17 leaves the 15 files out.
- **The home 0x00C52E40 is still named `DetectCpu` until C_NMIX_17.** 0x00C55270 calls it `CSalCpuInfo::Initialize`, as 0x00C3F9D0 does at HEAD; the binding table has the name.
- **C_NHEAD_3 starts from this kit's engine/CSalPlatform.h.**
- **Six rows outside the kit still name 0x0143BC2C the old way, in comments only:** 0x00C4D1F0 0x00C54EA0 0x00C59960 0x00C599C0 0x00C5C800 0x00C5C880. No code does.
- **Eight more rows outside the kit still use the old names of functions that this kit renames, in comments only** (`MixVoice..`, `MixFilteredVoice..`): 0x00C78A10 0x00C79440 0x00C79FD0 0x00C7AB20 0x00C7BAF0 0x00C7E420 0x00C812F0 0x00C843F0.
- **Three placeholder names stay as at HEAD, open work.**
  - The namespaces `Row00c6eef0` and `Row00c6f990` hold the three gain mixers of those rows (0x00C6EE60 0x00C6EE90 0x00C6EEC0, 0x00C6F900 0x00C6F930 0x00C6F960). The SDK has names for them: the private static members `MixFadeIn`, `MixFadeOut` and `Mix` of `CSalRenderDisableSSE2` and `CSalRenderPanMMX`. Two shared headers would have to declare them, so they are not in this kit. 0x00C6E410 and 0x00C6FE10 have the same three mixers as free functions with descriptive names.
  - `MixQuadsMMX_00c6fc80` in 0x00C6FE10 stands for the uncalled function 0x00C6FD60, which only calls 0x00C6FC80. In the SDK's SalRenderDisableMMX.obj the calling one is `mmxMixFade` and the called one `mmxMixFadeUnaligned`. HEAD has the name `mmxMixFade` on 0x00C6FC80, a row outside this kit; both names have to change together.

The three tests of the owner, in one line each: *matches retail:* own functions have the bytes of Fable.exe. *Behaves as retail:* 57 tests run the rows' own objects. *Clean portable C++:* the local stand-ins of the platform object (24 rows) and of the two renderers are gone, calling conventions are guarded, no new asm, no volatile.

**Used copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 0 | 0 |
| unused | 2 | 0 |

New ones: none. At HEAD the unused two were constructors of the made-up classes. The copies of the two deleting destructors have their homes in this kit (0x00C70A30, 0x00C71400).

**Pairs of HEAD that the check before the build let through: 3 lines, three names, one row.** 0x00C6CC60 holds strong copies of `MixDelayTap` 0x00C6CC10, `MixDelayTapRampDown` 0x00C6CB80 and `MixDelayTapRampUp` 0x00C6CAF0, whose homes are strong too. HEAD has the same three. What let them through is one early check of this builder's own build line (clash_t.py, before the build; the user's answer of 2026-12-28 for it: "Let old ones through"): it passes only pairs that HEAD has with the same name, home, row and selections. The full gate is unchanged and knows no such list; its step 6b compares with HEAD by itself and passed with "0 clashes, 3 HEAD debt" (logs/land_check.log). logs/HEAD_PAIRS.tsv, control in logs/HEAD_PAIRS_CONTROL.txt. The cure is one source file for the four functions, as in Fable.exe; it is not in this kit.

## 1. The two classes

SDK: CODAApi.lib and CODAApiDbg.lib of GameCODA 2.10, SalRenderHrtfMMX.obj; the debug object's CodeView has the class, the base, the members with their order and access. "Alike" counts instructions with the numbers masked; the MMX and the SSE2 function give the same count.

| Function | MMX | SSE2 | Bytes in the SDK | Alike | Evidence in Fable.exe |
|---|---|---|---|---|---|
| the constructor | 0x00C70120 | 0x00C70B00 | 167 | 42 of 42 | class table stored at 0x00C70147 / 0x00C70B27, member order |
| the destructor | 0x00C701D0 | 0x00C70BB0 | 11 | 2 of 2 | stores the class table, jumps to `~CSalRender` 0x00C6E630 |
| `ClearFilterHistory()` | 0x00C701E0 | 0x00C70BC0 | 19 (Fable.exe: 92 / 66) | the clear is in line here, a call of `mmxMemclear192` in the SDK | slot 1 of the class table; no arguments; zeroes exactly the 64 samples in front of `m_pAudio` that `Process` keeps |
| `HrtfFadeIn` | 0x00C70240 | 0x00C70C10 | 160 | 50 of 50 | called by `Process` after the swap of the sets; gain starts at 0, step +0x100 |
| `HrtfFadeOut` | 0x00C702E0 | 0x00C70CB0 | 163 | 50 of 50 | called by `Process` before the swap; gain starts at 0x7FFF, step -0x100 |
| `Hrtf` | 0x00C70390 | 0x00C70D60 | 228 | 66 of 66 | called by `Process` when there is no update; a silent filter mixes nothing |
| `Process` | 0x00C70480 | 0x00C70E50 | 294 | 88 of 94 | slot 2; arguments: samples, reference to four outputs |
| `Params3DInit` | 0x00C705B0 | 0x00C70F80 | 415 | 118 of 118 | called by `UpdateFilters` for the left and the right filter |
| `UpdateFilters` | 0x00C70750 | 0x00C71120 | 225 | 58 of 63 | called by `SetGain` and `SetPosition`; sets `m_bUpdate` under the lock |
| `SetGain` | 0x00C70840 | 0x00C71210 | 92 | 29 of 29 | slot 3; arguments: gain, two macro gains, flag |
| `SetPosition` | 0x00C708A0 | 0x00C71270 | 397 | 122 of 122 | slot 4; calls `filter3dGetFilterPair` 0x00C400D0 with the output configuration |
| the deleting destructor | 0x00C70A30 | 0x00C71400 | 36 (Fable.exe: 30) | 11 of 12 | slot 0; calls the destructor and `CodaFree` 0x00C3C370 |
| `mmxMemcpy128` / `sse2Memcpy128` | 0x00C70040 | 0x00C70A60 | - | not in the SDK in this size | one caller, `Process`; the SDK calls `mmxMemcpy192` there |

- **`Process` differs in six instructions:** the lock is in line in Fable.exe (`push edi ; call [EnterCriticalSection]`, the same for Leave) and a call in the SDK; one `mov ebx,ecx` stands elsewhere; the history is 0x80 bytes here and 0xC0 in the SDK.
- **`UpdateFilters` differs only by the lock,** in line here too.
- **`ClearFilterHistory`** has another body (the clear is in line), so its name rests on the class table and on what it clears. The other slots take arguments, this one takes none.
- **The deleting destructor** is written by the compiler. Both are thin rows of the constructor's file now.
- **`FirFilter`** and `filter3dGetFilterPair` are the names of engine/CSalHrtf.h. The kernels (0x00C7AB20, 0x00C79440, 0x00C79FD0, 0x00C78A10, 0x00C78970 and the SSE2 ones) keep their landed names: they are the SDK's `mmxFirFade4Channel`, `mmxFirFade2Channel`, `mmxFir4Channel`, `mmxFir2Channel`, `mmxFirInitScale` and want a kit of their own.

**Layout.** Member, offset in the SDK, offset and one instruction in Fable.exe for each class:

| Member | SDK | MMX | SSE2 |
|---|---|---|---|
| `m_audioBuffer` | 0x2C short[232] | 0x28 short[200] | 0x28 short[200] |
| `m_pAudio` | 0x1FC | 0x1B8, 0x00C70133 | 0x1B8, 0x00C70B13 |
| `m_paramsA` | 0x200 | 0x1BC, 0x00C7013B | 0x1BC, 0x00C70B1B |
| `m_paramsB` | 0x648 | 0x404, 0x00C70141 | 0x704, 0x00C70B21 |
| `m_pParamsCurrent` | 0xA90 | 0x64C, 0x00C701BC | 0xC4C, 0x00C70B9C |
| `m_pParamsNew` | 0xA94 | 0x650, 0x00C701B0 | 0xC50, 0x00C70B90 |
| `m_fMacroFXGain[2]` | 0xA98 | 0x654, 0x00C701A3, 0x00C701A9 | 0xC54, 0x00C70B83, 0x00C70B89 |
| `m_fGainFront` | 0xAA0 | 0x65C, 0x00C705DA | 0xC5C, 0x00C70FAA |
| `m_fGainRear` | 0xAA4 | 0x660, 0x00C70601 | 0xC60, 0x00C70FD1 |
| `m_pFilterLeft` | 0xAA8 | 0x664, 0x00C70197 | 0xC64, 0x00C70B77 |
| `m_pFilterRight` | 0xAAC | 0x668, 0x00C7019D | 0xC68, 0x00C70B7D |
| **size of the class** | 0xAB0 | 0x66C, `push` at 0x00C55471 | 0xC6C, `push` at 0x00C55370 |
| filter: coeffData | short[264] | short[136] | short[328] |
| filter: pCoeffs | 0x210 | 0x110, 0x00C7067A | 0x290, 0x00C7104A |
| filter: itd | 0x214 | 0x114, 0x00C70631 | 0x294, 0x00C71001 |
| filter: itdMajor | 0x218 | 0x118, 0x00C70650 | 0x298, 0x00C71020 |
| filter: itdMinor | 0x21C | 0x11C, 0x00C70642 | 0x29C, 0x00C71012 |
| filter: bSilent | 0x220 | 0x120, 0x00C7065F | 0x2A0, 0x00C7102F |
| filter: bReverse | 0x221 | 0x121, 0x00C70648 | 0x2A1, 0x00C71018 |
| filter: gainAux | 0x222 | 0x122, 0x00C70673 | 0x2A2, 0x00C71043 |
| **size of the filter** | 0x224 | 0x124 | 0x2A4 |

## 2. The class tables, slot by slot

| Slot | Function | 0x012BEDCC | 0x012BEDE0 |
|---|---|---|---|
| 0 | deleting destructor | 0x00C70A30 | 0x00C71400 |
| 1 | `ClearFilterHistory` | 0x00C701E0 | 0x00C70BC0 |
| 2 | `Process` | 0x00C70480 | 0x00C70E50 |
| 3 | `SetGain` | 0x00C70840 | 0x00C71210 |
| 4 | `SetPosition` | 0x00C708A0 | 0x00C71270 |

The tables are stored at 0x00C70147 and 0x00C701D0, and at 0x00C70B27 and 0x00C70BB0. The next table begins behind the fifth slot of each. VT_GONE.tsv has the old names of the tables.

## 3. The other rows

- **0x00C55270 `CSalSw3DVoice::CreateRenderer`:** takes both classes from their headers, and the test of the processor is a `CSalCpuInfo` object.
- **Its 14 thin rows** include it. The constructors 0x00C55070 0x00C55090 0x00C550B0 0x00C550D0 0x00C550F0 0x00C55110 lose a sentence on an older wrong label. The unwind functions 0x01216180 0x0121618B 0x01216196 0x012161A1 0x012161AC 0x012161B7 0x012161C2 0x012161CD get the `// Leaf:` line they lacked.
- **14 rows read `g_pSal` 0x0143BC2C** through engine/CSalPlatform.h (`GetSWOutputChannels`, `GetReverb`, `GetMixer`, `GetUpdate`) and no longer through a local class: 0x00C54F30 0x00C5B0F0 0x00C5C360 0x00C6CC60 0x00C6CEF0 0x00C6D150 0x00C6D630 0x00C6DE60 0x00C6E410 0x00C6EEF0 0x00C6F3E0 0x00C6F990 0x00C6FE10 0x00C72E00.
- **0x00C54F30** asks `CCodaEAX::IsHardwareEAX()` (engine/CCodaEAX.h) and no longer a local class with a cast. One new cast stands there: the shared header gives the mixer six buffers (`GetMixBufs`), `CSalRender::Process` takes a reference to four, so the array is passed as its first four.
- **Local classes that stay as at HEAD:** `CAudioRingBuffer` and `CSoftwareStreamVoice` in 0x00C5C360, the binder and the sound records in 0x00C72E00, the block of samples in 0x00C54F30, and `SDelayTap` in 0x00C6CC60 0x00C6D630 0x00C6F3E0. `SDelayTap` is a second view of `FilterPanDelay` (engine/CSalRenderPanDelay.h). It stays because the landed names of 0x00C6CC10, 0x00C6CB80 and 0x00C6CAF0, which are outside the kit, have it in their parameters; the two SIMD rows use the same view. The kit adds no local class.
- **0x00C6CF40 and 0x00C6DEA0** are thin rows of two of them; one line with an old name goes.
- **Comments:** the names `CVtable_..`, `CAudioMaster` and `CodaSystem` are gone from the text of sources and tests. 0x00C54F30 and 0x00C5B0F0 still say which stand-in name they had (`CAudioSource`, `CSoftwareVoice`), and 0x00C72E00 names `CAudioContext` in a comment and keeps its local `CAudioSource`. Kernels have the names under which they landed; a second, older block of comments in 0x00C6E410 0x00C6EEF0 0x00C6F990 0x00C6FE10 is gone, its `Retail-asm` line stands in the first block.
- The old names stay only in file names and in the `#include` lines of thin rows.
- **engine/CSalPlatform.h** gets `GetSWOutputConfig()`, an inline function of the SDK, behind a switch. With it off no reader changes: 119 rows, preprocessed text the same.

## 4. Evidence

- **Before the build, on trial objects:** own functions equal in 49 of 49 rows, and the 11 bytes of the 8 unwind functions. Every number that the functions load has the value it has in Fable.exe. Call targets: 358 functions compared, 0 new differences. New local classes: 0. Selection of functions: no change. Clashes of strong definitions: 0 new. Rows outside the kit that include a source of it: 0.
- **Class tables:** 57 of 57 objects as in Fable.exe, read with the names that this kit binds.
- **Tests:** all 57 link the row's own object and none links without it. 30 are new. 12 are the landed tests of the `g_pSal` rows, 10 of them with more cases. 15 are the test of `CreateRenderer`, which now also lets each of the eight constructors throw: the unwind function gives the block back, and the exception reaches the caller.
- **Errors put into the objects:** 1102 in 41 rows, one at a time, in the own function; the tests notice 1082. What was changed:
  - in all 41 rows each conditional jump, turned round (252), and each `mov` that stores a register at a one-byte offset from a register other than esp and ebp, the offset changed by 4 (22);
  - in 27 of them, those with no such store or with fewer than three places of the two kinds, also one bit (4) of every other offset in an operand without esp (587) and of every constant of `add`, `push`, `cmp`, `mov`, `shr`, `imul` (241), addresses left out.
  - The other 14 rows had jumps and stores only, no other field and no number: 0x00C6CF40 0x00C6D150 0x00C6DEA0 0x00C6E410 0x00C6EEF0 0x00C6F990 0x00C6FE10 0x00C70750 0x00C70840 0x00C708A0 0x00C71120 0x00C71210 0x00C71270 0x00C72E00. The smallest are 0x00C70750 0x00C70840 0x00C71120 0x00C71210 with four errors each.
- **The 20 errors that no test notices:**
  - 0x00C54F30: the copy of the block takes 16 bytes more than it should; they fall into the next block of the frame, which is written later. 0x00C5B0F0: the changed place is padding between two loops.
  - 0x00C55270 (9): the number of the unwind state. The eight unwind functions have the same bytes and free the same word of the frame, so a wrong number out of the eight changes nothing; before the first `new` no unwind function runs.
  - 0x00C6D150 (5): four comparisons with four channels. Fable.exe compares the new gains before they are rounded to floats, so they are never equal to the stored ones. The fifth asks for `bForce` where everything is stored and updated anyway.
  - 0x00C70120, 0x00C70B00 (2 each): 16 bytes more are cleared; the constructor writes them afterwards or clears them again.
- **The six constructors, the two destructors and the eight unwind functions** are too short for that. Two errors in each constructor and unwind function and one in each destructor, by hand: all 30 noticed.
- **The built objects against Fable.exe alone** (logs/retail.tsv): 57 of 57 rows EQUAL, all bytes, the target of every relocation, unwind blocks and strings.
- **Calls of the built objects:** 359 references, 0 wrong targets, 0 wrong values; one name differs from its home, `CSalCpuInfo::Initialize` for 0x00C52E40 (see on top). 0 clashes of strong definitions; 57 tests pass (logs/kit_tests.log).
- **Copies in the built objects:** 295 copies equal their home, 256 of them used; none differs. Six more are the two deleting destructors, which have no landed name yet: two are the rows 0x00C70A30 and 0x00C71400 themselves, four stand in 0x00C70120 0x00C701D0 0x00C70B00 0x00C70BB0. All six equal Fable.exe, targets included (logs/COPIES_DELETING_DTOR.txt).
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 57 of 57 missing none | names with another letter 0. The used copies are the same as above.

## 5. Not checked

- The rows on a processor without MMX or SSE2.
- The errors of section 4 were put into the objects of the trial before the build, not into the built ones. Since then only comments of sources and tests changed, and three unused lines left the tests of 0x00C54F30 and 0x00C5C360; these two ran again with the errors in the built objects, with the same counts.
- The names of the FIR kernels in the SDK are a finding, not a change of this kit.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the two full-HRTF renderers of the sound library get their classes, 14 mixer rows the platform object (C_NMIX_1)`
- Body: `CSalRenderHrtfMMX is the SDK's class; its SSE2 twin has a descriptive name. CreateRenderer and its unwind functions come with them. No own function changes a byte.`
