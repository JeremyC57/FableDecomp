# Check of C_NSOUND_2: faults

## 00c3a8f0, 00c38d60, libpk/CInstance.h (must_fix True)
The return type of CInterpolatedFloat::IsSettledAtZero is wrong, and a cast covers it. The kit declares `long IsSettledAtZero() const` and calls it as `!(unsigned char)m_138.IsSettledAtZero()`. The header's own reader needs the cast only because of the wrong type. With `bool` and an ordinary body both functions keep Fable.exe's bytes and the cast goes.
Evidence: n2/src/00c38d60.cpp, state 3; n2/src/00c3a8f0.cpp; n2/hdr/libpk/CInstance.h. The only call in Fable.exe is 0x00C38FC3 (Update), and the README itself says Update tests the low byte of the answer. Trial in swarm/chk_nsound2: a1.cpp (`bool ... { return m_time == m_duration && GetValue() == 0.0f; }`) gives 00c3a8f0 EQUAL; b.cpp (`!m_138.IsSettledAtZero()`, header with bool) gives 00c38d60 size 972 EQUAL. Results in swarm/chk_nsound2/cmp.log. The name becomes ?IsSettledAtZero@CInterpolatedFloat@@QBE_NXZ. The README line `returns long and is const, as its body shows`, DESCRIPTIVE.tsv, HAND.tsv and the tests of both rows must follow.

## 00c38cd0, 00c2d260 (must_fix True)
The kit gives the home 0x00C38CD0 the new name ?Setup@CInstance@@QAEXJPBDJJJPAVCInstanceManager@@JJ@Z, whose parameter types contradict the kit's own texts and the shared header. The name is a wide string, not `const char*`; the first argument is a PKCFileManager*, not long; the sixth is the reader parameters, not a CInstanceManager*; the amount and the last two are floats. Six reinterpret_casts in 00c38cd0 and a double cast in 00c2d260 serve only to bridge this.
Evidence: n2/src/00c38cd0.cpp, declaration and body: `reinterpret_cast<PKCFileManager*>(opener)`, `reinterpret_cast<const unsigned short*>(name)`, `reinterpret_cast<const PKCBufferedReaderParams&>(*segment)`, `*reinterpret_cast<float*>(&amount)`, and the same for rangeLo and rangeHi. n2/src/00c2d260.cpp, last statement: `reinterpret_cast<const char*>(static_cast<const unsigned short*>(..))`. tree/rebuild/include/libpk/CInstanceManager.h has m_segment at +0x000, m_pFiles (PKCFileManager*) at +0x31C, and SThemeRequest { float FadeIn; PKCWideString FileName; unsigned SeekType; float SeekOffset; int LoopCount; float BalanceGain; }. The only caller is 0x00C2D299, a row of this kit. Trial swarm/chk_nsound2/c4.cpp on the shared CInstance.h with typed parameters (PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float): 135 bytes EQUAL, only the two reply-box casts left (cmp.log). The caller was not compiled with the new signature.

## 00c38830, 00c38840, 00c38a20, 00c38cd0, 00c38510, 00c46f40 (must_fix True)
These rows get NEW local copies of classes that have a shared header. RULES.md says such a class stops the build and calls for a small declaration switch in the header. The README says the opposite: `Classes of their own stay in 16 rows, as at HEAD`. The `first error of the try` shown in its table is only the missing declaration, not a real obstacle; the kit already edits CInstance.h and added such a switch for GetPosition.
Evidence: HEAD had other classes: n2/head/00c38830.cpp and 00c38840.cpp `struct S`, 00c38a20 `CTCActivationReceptorBase`, 00c38cd0 `CSlotRequest_00c38cd0`, 00c38510 `CRampedParamOwner_00c38510`, 00c46f40 `CScaledQuery_Retail` / `CQuerySource`. n2/src now has local `class CInstance`, `struct CSoundAtmosChannel` and `struct CAmbientSource`, while libpk/CInstance.h, CSoundAtmos.h and CAmbientSource.h exist. Trials with the shared CInstance.h plus one declaration each: c1.cpp (00c38830), c2.cpp (00c38840), c3.cpp (00c38a20) and c4.cpp (00c38cd0) are all EQUAL (swarm/chk_nsound2/cmp.log). 00c38510 and 00c46f40 were not tried with a declaration.

## 00c168b0 (must_fix True)
The row keeps the class CIntelligentPointer_00c168b0 with a CThing* argument inside libpk's wide string. It is the constructor PKCWideString(const unsigned short* text). The README says of its class `none has it`; the kit's own libpk/PKCWideString.h has it. Two reinterpret_casts bridge the wrong class. Main's order of 00:42 (yes/C_NSOUND_2.txt, written after the kit) also says the class names of game parts go.
Evidence: n2/src/00c168b0.cpp: `reinterpret_cast<PKCWideString*>(this)->Assign(reinterpret_cast<const unsigned short*>(thing))`. Trial swarm/chk_nsound2/d.cpp, `PKCWideString::PKCWideString(const unsigned short* text) { Assign(text); }` with one declaration in the header: EQUAL as ??0PKCWideString@@QAE@PBG@Z (cmp.log). A scan of .text finds no direct call of 0x00C168B0, so no caller has to change. The unwind row 01211d40 carries the old name in self_symbols.tsv and must run along.

## 00c48290 (must_fix True)
The kit renames the callee 0x00C354A0 to ~PKCThreadManager, but its home keeps the old name. At HEAD caller and home agree. RULES.md demands that the home has the same name in this kit or at HEAD. After this kit the two no longer join until C_NMIX_21 lands.
Evidence: in/C_NSOUND_2/OPEN_CALLERS.tsv: `00c48290 00c354a0 ??1PKCThreadManager@@QAE@XZ ??1CInputObject_00c48290@@QAE@XZ none yet`. tree/rebuild/oracles/self_symbols.tsv line 23049: 00c354a0 = ??1CInputObject_00c48290@@QAE@XZ. C_NMIX_21 stands at place 104 of ord/ORDER.tsv, and no such folder is in codex_review/kits. Cure: take the row 00c354a0 into this kit, or keep HEAD's callee name until then.

## 00c48300, 00c483a0, 00c48430, 00c484b0, 00c48560 (must_fix True)
The head comment names a function that the kit has removed: `CASyncDecoder::Run 0x00C47F10 answers it`. The kit names that function CASyncDecoderWorker::Run, and CASyncDecoder has no Run.
Evidence: n2/src/00c48300.cpp:1, 00c483a0.cpp:2, 00c48430.cpp:2, 00c484b0.cpp:1, 00c48560.cpp:2; compare n2/src/00c47f10.cpp line 2 and hdr/libpk/CASyncDecoder.h.

## 00c47f10 (must_fix True)
A mechanical replacement made a history comment false. It now says the segment type `Was ... PKCBufferedReaderParams`, which is the present name. The former one was SStreamSegment.
Evidence: n2/src/00c47f10.cpp, end of the agentNF57 comment: `Was IStreamOpener_00c62920 / const char* / PKCBufferedReaderParams.`; n2/head/00c47f10.cpp has `Was IStreamOpener_00c62920 / const char* / SStreamSegment.`

## 00c38cd0 (must_fix True)
The comments contradict the new text: `The class is not identified; descriptive placeholder names`, though the row now names CInstance and the instances of CInstanceManager. The first line calls the parameters owner and manager, the code calls them opener and segment.
Evidence: n2/src/00c38cd0.cpp lines 1 and 3 to 7 against the declaration below them.

## README, 00c16820, 00c169d0, 00c47f10, 00c48640 (must_fix True)
Four of the 25 uncaught deliberate errors are listed without a reason; only the 21 exception-state ones have one. The coordinator's order of 00:49, written after the kit, wants a reason for each of the 25, and a check where the test could reach the case.
Evidence: readme_nsound2_v.md section 3, second point: 00C16820 +0x53, 00C169D0 +0x103, 00C47F10 +0x2F9, 00C48640 +0x2D stand there without a why; k1.log; swarm/yes/C_NSOUND_2.txt 00:49.

## 00c2d5e0, 00c2d260 (must_fix False)
The two spellings of 0x00C2D260 were joined on the non-const request, which costs a const_cast in 00c2d5e0 and a static_cast to const in 00c2d260. UseInstance only reads the request, so `const SThemeRequest*` would need neither cast. The third user, 00c2d490, which is not in the kit, would then have to follow.
Evidence: n2/src/00c2d5e0.cpp: `UseInstance(index, const_cast<SThemeRequest*>(request))`; n2/src/00c2d260.cpp: `static_cast<const PKCWideString&>(request->m_name)`; n2/head/00c2d5e0.cpp declared `const SThemeRequest*`. The disassembly of 0x00C2D260 only loads from the request. Not compiled.

## 00c38a20 (must_fix False)
The new test prints a pass word with the propagated old name AddTrigger. The row is now CInstance::Start. The word comes from the catalog, so it needs a CATALOG_EDITS line as well.
Evidence: n2/tests/00c38a20.cpp:18 `printf("AddTrigger_PASS\n")`.

## Checked
READ
- All changed sources against n2/head. For ten small or template rows (00c48860, 00c48960, 00c48d90 to 00c49100) I read only the new text. Rows 00c47ed0 and 00c47ee0 I saw only through their list lines.
- The CFader.h and CInstance.h diffs; the other five headers in their new text. All lists of in/C_NSOUND_2, the README and state file.
- About 20 tests in full; the others only through run1.log, noobj.log and k1.log. I ran no test myself.

BASE
- The kit's HEAD texts are the same as in the reading tree at 25d6a82207 (58 rows, 6 existing headers). C_NSOUND_1 landed at 00:54 according to main, so everything has to be repeated on the new base.
- n2/src, tests and hdr are the same as the in/C_NSOUND_2 copies.

RUN BY ME
- copiesonly.py --retail on the kit's objects: 58 of 58 EQUAL to Fable.exe (swarm/chk_nsound2/retail.tsv, retail.err).
- Eight trial compiles for 00c3a8f0 (two forms), 00c38d60, 00c38830, 00c38840, 00c38a20, 00c38cd0 and 00c168b0. One form of 00c3a8f0 (a2.cpp) differs; the other seven are EQUAL (swarm/chk_nsound2/cmp.log). Nothing in the kit was changed.
- Disassembly read by hand: 00c3a8f0, 00c38cd0, 00c48770, 00c48290, 00c2d260. Call scan: 00c48770 is called only at 0x00C48ED2, nothing calls 00c48d90, 00c38cd0 is called only at 0x00C2D299. This confirms the README.

LOGS THAT AGREE WITH THE README
- 58 PASS; no test links without its row's object; 209 errors, 184 caught; 0 gained copies; 0 wrong access letters; vt6 PASS for 4 rows; 6b PASS with 0 clashes and 1 HEAD debt; 89 outside readers, of which 12 differ in names only.
- The counts of 13 rows with shared classes and 16 with their own are right; only `as at HEAD` is wrong.

SIX POINTS OF THE FORMER BUILDER
- The worker as a member, the #error guard, the forced copy constructor with its measured sizes and the RequestOpen note are in the texts. I did not measure the copy constructor sizes again.

LEFT OUT WITH REASON
- 00c167b0, 00c167c0 and 00c16970 are in the order but not in the kit. HEAD already has the right names for 00c167c0 and 00c16970; 00c167b0 has no line in self_symbols.tsv and I did not follow it further.

NOT CHECKED
- PDB name lists (I rely on the kit's statement), 6b and vt6 again, the readers again, the build.
- Later orders in yes/C_NSOUND_2.txt also open: the slot name of 00c4b300 / 00c4ab90 (00:50), and the README proof that 00c48770 is a copy constructor and not operator= (00:49).
