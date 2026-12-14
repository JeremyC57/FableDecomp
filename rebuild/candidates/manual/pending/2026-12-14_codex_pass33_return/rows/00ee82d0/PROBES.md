## Pass 33 selection

The packaged pair is selected from `owner-checks/wait-flags/selected/00ee82d0/00ee82d0.cpp` and `owner-checks/wait-flags/standard/00ee82d0/00ee82d0_test.cpp`. See SELECTION.tsv and the supporting records in that source directory. The earlier copies that changed are preserved in prior/00ee82d0/. Earlier probes below describe the original controls.

# OakValeRevisited Main

The out-of-line original game and editor PDB procedures and both PUBLIC32 lists identify the public virtual Main of CCS_OakValeRevisitedScript. Its parent’s table is at 012F53C0, slot 2 at 012F53C8. The registered Main member pointer at 00EE8210 resolves through the matching slot-2 virtual-call thunk. The last RET is 00EE8384 followed by eleven INT3 bytes. OakVale starts at 00EE8390 and is the final callee. This object does not emit the owning vtable. There is no Ego_d record for the function.

FableWin records this and TRetVoid _Fail_Val. It proves both PostAddScriptedEntities calls, the OakBay query, inner and after-loop termination points, story entry 100 and the subsequent OakVale call. The original class base supplies the Game reference. The picked CCharString temporary at the IsRegionLoaded call is destroyed on both source paths.


## Pass 33 source review

The coordinator held the previously inferred scope. I rechecked the /Od control flow at FableWin 03AD5090. Both exits call TRetVoid::Return on _Fail_Val. No additional call or named local is justified. The editor build does not have the retail-only dead expression. There is no Ego_d procedure for this script. Both PUBLIC32 name sets and the table slot support this leaf. The definition of OakVale is also present with the exact target spelling in FullDecomp.

I followed docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md, decisions for 00E72630 and 00E97070. VC7.1 puts the same store at entry when a disposable inline helper contains the conditional temporary. The real expanded Return is empty (11-byte editor, 1-byte retail), all other live calls in this body survive as direct or virtual calls. There is no live inlined body to which this expression can be attributed and no dead loop tail after a break. The plain reconstructed function compiles to 172 bytes. The selected form leaves the live statement order alone, uses an operand already present and adds no new binding, local, side effect, call or literal. It is disabled for portable and debug builds. The particular spelling remains a fitted reconstruction, subject to coordinator review. No claim of a recovered original dead statement.

Separate mutant results in FLAG_CONTROLS.tsv. The optimized production function is run over 4752 waiting and termination paths. The compatibility map repeats the suite using the 00CB7940 replacement, with the real 00F35B30 forwarding function in the entity case. Review the outstanding binders in respell/00cb7940/CALLERS.tsv before changing the registry. All test overlaps in FIXTURE_OWNERS.tsv are now inline, and each test exercises its standalone hooks separately.

Across this pair, 96 further live-branch controls did not replace the
inferred conditional temporary with a matching live expression. Retain
the inference review.
