# Kits of builder D1 (lane CB3), 28 December 2026, evening. How to work: HOWTO_D1.md
S=SCRATCH ; L=$S/lanes/CB3 ; T=$S/cr/tmp1

| Kit | Drafts | Done | Open | Accepted | Next command |
|---|---|---|---|---|---|
| **C_GETSUBDEF_1**, 53 rows | `$L/in/C_GETSUBDEF_1`, README `$L/sh2/README_C_GETSUBDEF_1.md`, kit `$S/codex_review/kits/C_GETSUBDEF_1` | first build 695d0175de (copy in `$L/keep695`), accepted by C, refused by the gate as STALE (CTCBed.h). Rebuild at a682da34d1 without CTCBed.h | see section 1 | whole kit; 7 HEAD pairs | section 1 |
| **C_GETSUBDEF_2**, 8 rows | drafts `$L/in/C_GETSUBDEF_2`, `$L/sh2/README_C_GETSUBDEF_2.md` | sources and 2 tests; no header | given to D4 (lane 4). Not mine any more. README marks @COPYLINE@ @THIRD@ @STAYS@ @CHECKS@ open, trial checks never finished | - | ask D4's state file |
| **C_GETSUBDEF_3**, 16 rows | `$L/in/C_GETSUBDEF_3`, README `$L/sh2/README_C_GETSUBDEF_3.md`, tests text `$L/hn/tests7.py` | all sources, 2 headers, 14 tests (all pass), trial checks at afc43a4078 (`$L/sh2/g3b`) | section 2 | both headers accepted by C | section 2 |
| **C_NMIX_1**, 57 rows | `$L/in/C_NMIX_1`, generators `$L/nm1`, tests text `$L/hn/tests8.py` | all sources equal in single compiles, 3 headers, comments; tests written but never run | section 3 | three headers accepted by main and C | section 3 |
| C_NENGINE_1 and the rest of `$T/ord/LANE3.tsv` | nothing begun | - | 0065ff5e, 0065ff8e call 0065f943 by a wrong name (FAULTS.tsv) | - | HOWTO step 1 |

Landed, nothing left to do: C_LASTTABLES_1, C_KRAKENBEAM_1, C_THINGCONSCIOUS_1, C_NEWROWS_1, C_MOVIE_3, C_MOVIE_5, C_HOMENAME_1 to _3, C_DISPLAYPRIV_1 and all older kits in `$L/in` that have a folder in rebuild/candidates/manual/batches. Old folders without a kit (C_GETDEF_1, _19, _19B, _19C, C_JOINT, *_CTL, *_HEAD, _MUTN2, _CTCTAB_4N) were steps towards C_GETSUBDEF_1 or controls.
`$L/out/WIP_*`, `KRAKEN_ENDATTACKBEAM`, `C_GETSUBDEF_later`, `drafts/C_SCRIPTPRED_1_left`: 00415e50, 00ef3f00, 007fc730, 007fc800 have landed. 00f051d0 (order: C_WCURE_3) and 00d71b30 (order: C_WCURE_9) landed in C_SCRIPTREST_3 and come again; the notes there say what was tried. 00659164 stands in C_GETSUBDEF_1.

## 1. C_GETSUBDEF_1
@STATE1@
- Expected in KIT.pk5.txt: 5 booked NEQ-GAINED lines, nothing else.
- After it has landed: 45 of its 53 rows stand again in later kits (34 in C_NCURE_17, 5 in C_WSCRIPT_5): start those from its texts.
- For later kits: comment in 00962c10 says 309 bytes, the function has 313; 006aebf0 calls CRegionDef +0x70 ProtectedTown, right is PreventHeroWeaponUse (rows come again in C_NIPT2_2 and C_NCURE_17).

## 2. C_GETSUBDEF_3 (16 rows)
0041e6d3 0042b1a6 005c3180 005c770c 006b1a20 006b1d30 006b1f30 006ea5f0 007f53b0 007f98e0 008954a0 008c0900 008c4fd0 008c89d0 008f3020 008f3100. 005c3180 comes from C_NCURE_6; 006b1a20 006b1d30 007f53b0 from C_NCURE_7 (C and D4 know).
- **Waits for:** C_GETSUBDEF_1 landed (its 005cbc36 cures the 8 clashes that the 6b trial still shows). C_WHDR_ENG has landed: HEAD's engine/NThingShot_CTCShotDefinitionBase.h is now the text this kit's header is built on; BASE.tsv is corrected (21:0x), HEAD differs from the kit's two headers only by the new switches.
- **Measured at afc43a4078:** used and different HEAD 25, now 12 (all 0041e6d3), new 0; unused different 6 as at HEAD, new 0; call targets NEW 0; includers 0; header readers 153 and 171, 0 differ; HEAD pairs 2 (DeleteData 00428b10 in 0041e6d3; MixAtmos 006b1900 in 006b1d30).
- **Not measured:** slots.py and leaf.py did not run (folder `$L/d1/run_C_GETSUBDEF_3` was missing, see HOWTO step 4): class tables slot by slot are checked only by vtpre and slot0.
- **Tests, error control** (`$L/sh2/g3b/rt2.out`, made BEFORE the last changes of the tests of 0042b1a6 and 006b1a20; run pt2 and rt2 again). Not noticed, worth a better test: 006ea5f0 (+124 facing z not used; +95 +9b +a8 the lookup; +d2 start value 60 degrees); 008954a0 (+87 +9a +a1 the lookup, +ae, +b9); 008c4fd0 (+106 +113 the lookup, +210 +215 the two bytes set to 1); 006b1f30 (+77 negative frame); 006b1d30 (+111 +19f release calls). The rest is without effect or cannot be reached: say so in the README.
- **README marks:** @CONTROL@ (counts of rt2 and the reason for each error not noticed), @BUILT@ (figures of the built objects), BASESHA by the line.
- **Rules:** 0042b1a6 goes strong -> pick-any: line in HOME_CHANGE.tsv stands, no MAY line needed (template). 007bed30 keeps its stand-in name until C_NMIX_11 (NONAME case); if step 6b or another step stops there, take the rename into this kit and tell the coordinator.
- **Same rows again later:** 006b1f30 006ea5f0 007f98e0 008c4fd0 in C_NCURE_17; 008954a0 008c89d0 in C_NMIX_11; 008f3020 in C_NMIX_24.
- **Next, in order:** both trees and PIN to the head with C_GETSUBDEF_1; `rm -rf $L/nv/vtp/C_GETSUBDEF_3`; make run_ folder (HOWTO 4); better tests in hn/tests7.py; `bash $L/sh2/chkkit.sh C_GETSUBDEF_3 sh2/g3c` with the two `*.h.diff` made anew; rt2; README; copy afterg1.sh for this kit and start it; close.sh.

## 3. C_NMIX_1 (57 rows)
**Rows.** 26 of the two classes: MMX 00c70120 ctor, 00c701d0 dtor, 00c701e0 ClearFilterHistory, 00c70240 HrtfFadeIn, 00c702e0 HrtfFadeOut, 00c70390 Hrtf, 00c70480 Process, 00c705b0 Params3DInit, 00c70750 UpdateFilters, 00c70840 SetGain, 00c708a0 SetPosition, 00c70a30 deleting dtor (thin of the ctor), 00c70040 mmxMemcpy128; SSE2 the same in the order 00c70b00 00c70bb0 00c70bc0 00c70c10 00c70cb0 00c70d60 00c70e50 00c70f80 00c71120 00c71210 00c71270 00c71400, 00c70a60 sse2Memcpy128. One: 00c55270. Fourteen with g_pSal: 00c54f30 00c5b0f0 00c5c360 00c6cc60 00c6cef0 00c6d150 00c6d630 00c6de60 00c6e410 00c6eef0 00c6f3e0 00c6f990 00c6fe10 00c72e00. Sixteen thin rows without an edit of their own: 00c55070 00c55090 00c550b0 00c550d0 00c550f0 00c55110 00c6cf40 00c6dea0 01216180 0121618b 01216196 012161a1 012161ac 012161b7 012161c2 012161cd (in 00c6cf40 and 00c6dea0 one line with an old name went out).

**Text is made by script, in this order:** `nm1/gen.py` (headers and class rows), copy `nm1/inc/engine/CSalRenderHrtf*.h` to `in/C_NMIX_1/hdr`, `rows.py`, `more.py`, `plat.py`, `four.py`, `com.py`. Change the scripts, not the output, or stop using them. Old names (CVtable_, CAudioMaster, CodaSystem) are gone from the comments; they stand only in the file names of `#include` lines.

**Measured:** every edited row EQUAL in a single compile with the catalog's flags (/GS, /EHsc, /Ob1), before the last changes of comments. 00c70a30 and 00c71400 were not compiled as thin rows. CSalPlatform.h: 119 readers, 0 differ. Nothing else.

**Open:**
1. `rm -rf $L/nv/vtp/C_NMIX_1` (half a run, 37 of 57 objects), run vtpre. GATE2 says BAD only because the names `??_7CSalRenderHrtfMMX@@6B@` (012bedcc) and `??_7CSalRenderHrtfSSE2@@6B@` (012bede0) have no binding: HAND/VT entries needed. Slots: 012bedcc = 00c70a30 00c701e0 00c70480 00c70840 00c708a0; 012bede0 = 00c71400 00c70bc0 00c70e50 00c71210 00c71270.
2. Tables in in/C_NMIX_1: only rows.txt (57) and an empty HAND.tsv exist. Missing: KIT EDITS MODEL BASE NEW (the two new headers) DESCRIPTIVE and the run_ folder.
3. Tests: `hn/tests8.py` holds 26 (both classes and the two copy functions); mkt.py knows the kit and binds `CFunction` as `_CFunction`. **None has been compiled or run.** Still to write: 00c55270. The thin rows' HEAD tests hold old CVtable_ names; respelled ones in `$L/ord/C_NMIX_1/rebuild/tests`.
4. The 14 g_pSal rows: compare each object with HEAD's; if only symbol names differ, the respelled test may stay: MODEL_TESTS.tsv, count on top of the README. 00c55270 changes a body: new test.
5. README, trial checks (chkkit), PIN, build AFTER D4's C_NSOUND_1, close.

**Conditions of main and C:** (a) a line in descriptive_names.tsv for each function: SDK names with the basis CODAApiDbg.lib SalRenderHrtfMMX.obj; SSE2 names descriptive, basis the SDK's MMX twin and the SSE2 names of the sister classes; also mmxMemcpy128 / sse2Memcpy128; the old `generated:link-only` lines of 00c70040 and 00c70a60 go. (b) README: comparison table with addresses, layout table (member, offset, SDK size, one instruction of Fable.exe), class tables slot by slot, one line of evidence per function, ClearFilterHistory and the deleting destructor by class table, the differing instructions explained, what was searched for SSE2. (c) no old CVtable_ name in callers, tables, tests, headers, bindings. (d) no new asm. (e) unwind rows 01216180 to 012161cd listed. (f) build under build.lock.

**Evidence for the README.** SDK release object SalRenderHrtfMMX.obj against Fable.exe, equal instructions of all: ctor 42/42 (167 bytes), dtor 2/2, HrtfFadeIn 50/50 (160), HrtfFadeOut 50/50 (163), Hrtf 66/66 (228), Params3DInit 118/118 (415), SetGain 29/29 (92), SetPosition 122/122 (397), Process 88/94 (294), UpdateFilters 58/63 (225).
- Process differs: Enter/Leave of the lock are expanded (push edi, call [EnterCriticalSection]); one `mov ebx,ecx` stands elsewhere; the history is 0x80 bytes, not 0xC0. UpdateFilters: Enter/Leave expanded.
- ClearFilterHistory takes no argument and zeroes exactly the 64 samples in front of m_pAudio that Process keeps; the other slots take arguments. FadeIn starts at 0, step +0x100; FadeOut 0x7fff, step -0x100.
- SDK members: m_audioBuffer +0x2c short[232], m_pAudio +0x1fc, m_paramsA +0x200, m_paramsB +0x648, m_pParamsCurrent +0xa90, m_pParamsNew +0xa94, m_fMacroFXGain +0xa98 float[2], m_fGainFront +0xaa0, m_fGainRear +0xaa4, m_pFilterLeft +0xaa8, m_pFilterRight +0xaac, size 0xab0. FilterHrtfMMX 0x224: coeffData short[264], pCoeffs +0x210, itd +0x214, itdMajor +0x218, itdMinor +0x21c, bSilent +0x220, bReverse +0x221, gainAux +0x222; ParamsHrtfMMX 0x448 (right +0x224).
- Fable.exe, MMX (offset, instruction): +1b8 c70133, +1bc c7013b, +404 c70141, +664 c70197, +668 c7019d, +654 c701a3, +658 c701a9, +650 c701b0, +64c c701bc, +65c c705da, +660 c70601; filter +114 c70631, +11c c70642, +121 c70648, +118 c70650, +120 c7065f, +122 c70673, +110 c7067a. Size 0x66C, coeffData short[136].
- SSE2: +1b8 c70b13, +1bc c70b1b, +704 c70b21, +c64 c70b77, +c68 c70b7d, +c54 c70b83, +c58 c70b89, +c50 c70b90, +c4c c70b9c, +c5c c70faa, +c60 c70fd1; filter +294 c71001, +29c c71012, +2a1 c71018, +298 c71020, +2a0 c7102f, +2a2 c71043, +290 c7104a. Size 0xC6C, coeffData short[328]. m_audioBuffer short[200] in both.
- SSE2 name searched in Fable.exe, FableWin.exe, ego_r.exe, three PDBs, the GameCODA 2.10 libraries: none. The SDK has SSE2 twins of PanDelay, Pan, Disable.
- Tools: `nm1/cmp.py`, `df.py` (SDK object against Fable.exe), `cv.py` (CodeView).

**For the hand-in:** 00c55270 comes from C_NMIX_17 with its edits (g_cpuDetected 0143bc78, g_cpuHasSSE2 0143bc7d, DetectCpu 00c52e40 -> `CSalCpuInfo cpu; cpu.HasSSE2()`, engine/CSalCpuInfo.h with FABLE_RETAIL_CSALCPUINFO_ALL): C_NMIX_17 leaves the row out. C has written the claims. C_NHEAD_3 starts from this kit's CSalPlatform.h. Finding: the kernels 00c7ab20 00c79440 00c79fd0 00c78a10 00c78970 are the SDK's mmxFirFade4Channel, mmxFirFade2Channel, mmxFir4Channel, mmxFir2Channel, mmxFirInitScale (C linkage); they keep their landed names here.
