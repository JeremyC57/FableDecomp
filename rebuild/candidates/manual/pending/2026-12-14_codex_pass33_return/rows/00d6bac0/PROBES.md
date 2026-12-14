## Pass 33 selection

The packaged pair is selected from `owner-checks/wait-flags/selected/00d6bac0/00d6bac0.cpp` and `owner-checks/wait-flags/standard/00d6bac0/00d6bac0_test.cpp`. See SELECTION.tsv and the supporting records in that source directory. The earlier copies that changed are preserved in prior/00d6bac0/. Earlier probes below describe the original controls.

# Ambush point Main

The FableWin and Ego_r procedures agree on the private virtual member of CHTE_AmbushPoint in register_scripts.obj. Alloc at 00D69D50 sets up the seven-slot owning table at 012D20BC. Its slot 1 at 012D20C0 is the only static reference to this leaf. The last RET is at 00D6BB7A and five INT3 bytes precede SpawnEnemies at 00D6BB80. The RTTI vtable is not emitted in this COFF. The packet has no Ego_d record for the procedure.

FableWin lists only this and TRetVoid _Fail_Val. Its disassembly gives the two termination checks in the registered wait, the parent’s two SpawnEnemies calls, Me.GetDataString at the first spawn, the crossbow string at the second, and RemoveThing(Me, false, true). The PDB SpawnEnemies string parameter is by value. The calls feed it the current position and counts 2 and 1. Neither runtime edit nor a new local is needed.


## Pass 33 source review

The coordinator held the previously inferred scope. I rechecked the /Od control flow at FableWin 0377DF70. Both exits call TRetVoid::Return on _Fail_Val. No additional call or named local is justified. The editor build does not have the retail-only dead expression. There is no Ego_d procedure for this script. Both PUBLIC32 name sets and the table slot support this leaf. The definition of SpawnEnemies is also present with the exact target spelling in FullDecomp.

I followed docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md, decisions for 00E72630 and 00E97070. VC7.1 puts the same store at entry when a disposable inline helper contains the conditional temporary. The real expanded Return is empty (11-byte editor, 1-byte retail), all other live calls in this body survive as direct or virtual calls. There is no live inlined body to which this expression can be attributed and no dead loop tail after a break. The plain reconstructed function compiles to 174 bytes. The selected form leaves the live statement order alone, uses an operand already present and adds no new binding, local, side effect, call or literal. It is disabled for portable and debug builds. The particular spelling remains a fitted reconstruction, subject to coordinator review. No claim of a recovered original dead statement.

Separate mutant results in FLAG_CONTROLS.tsv. The optimized production function is run over 4752 waiting and termination paths. The compatibility map repeats the suite using the 00CB7940 replacement, with the real 00F35B30 forwarding function in the entity case. Review the outstanding binders in respell/00cb7940/CALLERS.tsv before changing the registry. All test overlaps in FIXTURE_OWNERS.tsv are now inline, and each test exercises its standalone hooks separately.

Another 80 controls combined the two SpawnEnemies operations through a
shared source helper. None preserved the primary. The earlier inference
still needs review with the 00EE82D0 case.

Across this pair, 96 further live-branch controls did not replace the
inferred conditional temporary with a matching live expression. Retain
the inference review.
