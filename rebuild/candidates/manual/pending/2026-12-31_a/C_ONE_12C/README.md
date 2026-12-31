# C_ONE_12C: 30 addresses of the sound code keep one name each

Third part of C_ONE_12. 40 rows with a text of their own; 47 rows proven by the builder with the rows it adds (0x012140B0 0x012140BB 0x01214A10 0x01214A30 0x01214A38 0x01215F22 0x01216750). In 26 rows every byte is HEAD's and only names change; in the other 14 the row's own function keeps its bytes and call targets, and helper copies change. 28 own names change. Eight shared headers get additions behind switches that are off by default. No new flag for the compiler, no inline control, no new row, no home that changes. No asm, no volatile.

**On top: decisions, open work and what needs reading**

- **0x00C73AF0 `CreateDecoderStream` held a second full body of `ClassifyAudioExtension`,** which is 0x00C73A00. The second body goes; libpk/IAudioStream.h already declares the function. CreateDecoderStream keeps its 672 bytes and all call targets, and its unwind block of 85 bytes is equal to HEAD's, bytes and targets.
  - Without this, 6b stops: both rows and the six funclet rows would define the name.
  - The funclet rows 0x01216762 0x0121676D 0x0121677B 0x01216786 0x01216794 0x0121679F change only through the file they include. The builder does not list them as owners, because it grades a funclet row inside its parent's object; logs/unwind_00c73af0.txt has the comparison.
- **Seven EH unwind rows are in the kit because their parents take another name.** They compile the parent's file, and their own code does not change.
  - 0x01214A10 (parent 0x00C39AF0), 0x01214A30 and 0x01214A38 (0x00C388A0), 0x01216750 (0x00C73A00) get one comment line `// Leaf:` with the parent's present name. Without it they would keep the parent's old name in self_symbols.tsv, and no gate step stops at that. After the build, C's check unwindself.py finds none missing (logs/unwindself.txt).
  - 0x012140B0 and 0x012140BB (0x00C31560), 0x01215F22 (0x00C4C1D0) are taken in by the builder, because a header that this kit changes alters their text (libpk/CBankProcessor.h, libpk/CRACBuffer.h). Their files do not change. The other four use no changed header, so the builder does not see them by itself.
  - Five of the seven (all but the two of 0x00C31560) need a line of their own in HAND.tsv for the parent's `__ehhandler$` name. Without the line for 0x01215F22 the builder stopped; for the other four it was written ahead.
- **Seven own names were stand-ins, wrong or unproven, and are not in the plan's table; they change with this kit.**
  - 0x00C51EB0 is `CCodaEAX::SetEAX4FXSlot`, 0x00C52980 is `CCodaEAX::SetEAXParams`. The bodies in CodaEAX.obj of the GameCODA SDK 2.10 make the matching calls: the first the same two; the second the same mode switch, the same three calls that make the environment and the same tail call in hardware mode. They are not equal: the SDK's first one returns 0 and its second one goes on with SetEAX4FXSlot. No direct caller of either in Fable.exe.
  - 0x00C36650, 0x00C37E80, 0x00C45030 were `T::ScalarDeletingDestructor_<address>`. They are the deleting destructors of `CAmbientEmitter`, `CAmbientSource`, `CPKVoiceHandle`, each named by the destructor it calls (0x00C44F80, 0x00C473F0, 0x00C61C90).
  - 0x00C34010 and 0x00C34140 are `CODA_3DSourceSetVelocity` and `CODA_3DSourceSetConeDirection` of the SDK's C interface.
- **`CPKVoiceHandle::~CPKVoiceHandle` stands at 0x00C61C90 and is one byte, `ret`.** Two places call it: `CAmbientEmitter::ClearEvents` 0x00C44D30 and the deleting destructor 0x00C45030.
  - Its name rests on the landed caller 0x00C44D30, which releases and deletes a CPKVoiceHandle there (descriptive_names.tsv, one-source:caller-binding). The class name is descriptive: it is in none of the three PDBs. The name of 0x00C45030 is no stronger than that.
- **Names no PDB holds: 30 lines in DESCRIPTIVE.tsv.** 15 are SDK names (`one-source:gamecoda-sdk`, each symbol stands in CODAApi.lib; 0x00C59D40: `CalcLinearDelta` and the class name were searched in the three .pdb files, no hit). 15 are descriptive names of libpk, which is in no PDB; the three .pdb files were searched for the class names.
- **Shared headers, additions only:** the builder read 645 includers; the text after preprocessing differs in 20 rows and all of them are in the kit and proven.
  - libpk/CRACBuffer.h `FABLE_RETAIL_CRACBUFFER_BLOCKS`; libpk/CBankProcessor.h `FABLE_RETAIL_SDRIVERRECORD_NUMBER_CTOR`, `FABLE_RETAIL_CDRIVERRECORDMAP`; libpk/CGridCursorOwners.h `FABLE_RETAIL_CGRIDCURSOR_SCALECELLOFFSET`; libpk/CAmbientEventItem.h `FABLE_RETAIL_CPKVOICEHANDLE_DTOR`; engine/CCoda3DSource.h `FABLE_RETAIL_CCODA3DSOURCE_SETENVFXPARAMS`; engine/CCoda2DSource.h `FABLE_RETAIL_CCODA2DSOURCE_SETREVERBLEVEL`; engine/CCodaEAX.h `FABLE_RETAIL_CCODAEAX_SETEAXPARAMS`; engine/CSalBaseVoice.h `FABLE_RETAIL_CSALBASEVOICE_CALCLINEARDELTA`.
  - Rows that lie deeper than the builder's three include levels: 183 more rows name one of the headers at a deeper include level (hdrdeep.py). Their text after preprocessing, sources and tests, was compared with HEAD's: 0 differ. Control: with a marker line in each of the eight headers 30 of the 183 differ, and these are the rows that open one of them (libpk/CAmbientEventItem.h and libpk/CGridCursorOwners.h). The other 153 name a header only behind a condition that is off, and open none.
- **Local classes that go:** the nine voice rows 0x00C59C20 to 0x00C5A700 use engine/CSalBaseVoice.h and CSalSwBaseVoice.h; 0x00C44460 0x00C5A5B0 0x00C5B300 use engine/CSalBuffer.h; 0x00C31660 uses libpk/PKCAutoDeleteArray.h; the three EAX rows use engine/CCodaEAX.h.
  - 0x00C59C20 0x00C59E20 0x00C59FC0 keep their own name, so a small class `CCodaVoice : CSalBaseVoice` stands in them and in the caller 0x00C5A480. 0x00C51A20 calls 0x00C4F600 through a class `CEAXManager` for the same reason.
- **0x00C59D40 is `CSalBaseVoice::CalcLinearDelta`, by the coordinator's decision** (before: `LinearRampStep`). SalBaseVoice.obj of the SDK, in CODAApi.lib and in OpenAL32.lib, has the 60 bytes of the row under this name; only the two relocated fields differ (`TimeToFrames`, the constant 0.0f). Its only calls are 0x00C59E82 and 0x00C59EA5 in 0x00C59E20. The old name stands in no other object of the full set.
- **Six addresses keep a name that the SDK or a shared header would give otherwise,** by the coordinator's decision: 0x00C59C20 0x00C59E20 0x00C59FC0 0x00C4F600 0x00C44860 0x00C31710. Each has one name today.
- **Tests.** Nine rows have a new test on the row's own object: 0x00C31560 0x00C31660 0x00C388A0 0x00C39AF0 0x00C3BAA0 0x00C4C1D0 0x00C59D40 0x00C59E20 0x00C73A00. The test of 0x00C49820 holds the row's own source and changes only in the name of one callee.
  - **OPEN WORK: 31 rows are in MODEL_TESTS.tsv.** One of them is 0x00C49820, see above. The other 30 keep HEAD's test, which holds its own copy of the function and is not evidence for the row. In these copies some helpers keep an old name (`SecondsToMixBlocks`, `ExponentialDecayStep`, `OctaveRampStep`, `SetVibrato` in the voice rows). No object of the kit has these names, and reloc_bindings.tsv loses them.
  - **Wrong variants: 42 over the ten tests, all 42 fail when they run** (logs/WRONG_VARIANTS.txt).

## Copies without a home

Ten unused copies in the new objects have no landed home (logs/COPY_NOHOME.tsv). No row's own function calls one.

- 7 were found in Fable.exe: `CString::Init` 8 bytes (0x00C31560 0x00C388A0 0x00C3BAA0; only 4 of its bytes are fixed, so the place 0x00C0B8F0 proves little), `CCodaVector(const _CVECTOR&)` 25 bytes and `CCodaSource::Get3D` 16 bytes (0x00C34010 0x00C34140). In the full object set of 4390cc42b0 (52,441 objects) all other copies are equal: 82, 5 and 7 (logs/COPY_FULL.tsv).
  - `CCodaSource::Get3D` stands at 0x00C33CD0, whose row is called `CSelfQuery_Virtuals::SelfIfVirtual1`. That is a lead for later; this kit does not touch it.
- 3 are not in Fable.exe and cannot be: `Delete(CAmbientEmitter*)`, `Delete(CAmbientSource*)`, `Delete(CPKVoiceHandle*)`, 27 bytes each, in 0x00C36650 0x00C37E80 0x00C45030. They are scaffolding in an unnamed namespace, never called. The `delete` in them makes the compiler emit the deleting destructor, which is the row. Each file says so.

## How the callers were found

All references in the code of Fable.exe to the addresses of C_ONE_12, and for unused copies the symbol tables of the full object set of 4390cc42b0, newer objects where compiled (logs/oldall.py). For the own names that change outside the plan, every rel32 and every dword of the image was read again (logs/refs.tsv).

`??_GCAmbientEmitter`, `??_GCAmbientSource` and `??_GCPKVoiceHandle` also stand in 0x00C36290, 0x00C37B90 and 0x00C44D30: pick-any on both sides, bytes and targets identical (6b).

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py), as in C_ONE_12B. 59 moves: 35 to agree_descriptive, 19 to agree_std, 5 to agree_unverified. The pre-check measures exactly these 59.

## Checks

Head `cc99cb4287` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `61040c0686e1eecc2d85ada6cd338c4615490e84`, 65 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
strict leaf + headers: 67 / 67 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_ONE_12C 47 rows, 0 not PASS
OWNLINK C_ONE_12C: 47 owner objects: new rc=145 LNK2005/LNK1169 lines=8; HEAD rc=145 LNK2005/LNK1169 lines=8; gained 5
CALLTARGETS C_ONE_12C: 435 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 7 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 1 objects, 0 bad
PKGATE C_ONE_12C PASS
vthead C_ONE_12C: 1 objects, 0 refused
56778 rows read; orphans: 0
KIT_C_ONE_12C_PRECHECK_PASS
```

**The 7b line above says `gained 5`; it links one object per row.** The five are own names of functions whose unwind rows include the same file (OPTION_S.tsv, seven rows). HEAD has the same double under the old names. The gate links one object per unit (`onetu` in land_check.sh). Measured in that form (logs/ownlink_unit.sh): `OWNLINK C_ONE_12C: 47 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=8; gained 0`. The gate itself was not run.

6b, read with the texts of this kit in the tree (logs/newself_scan.log):

```
strong-definition pre-check: 47 row objects, 16 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
selection-change check (tools02g): 0 symbols an owner now emits pick-any instead of NODUPLICATES, read with the new selves
new-self check (S2_CST-2): 35 new selves (0 homes define no copy, 0 anonymous-namespace), 1616 candidate objects read (24 landed compiled, 0 not compilable), 3 define the self: 3 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
```

logs/finish.log shows `rc 1` under `== handover`. That is the same scan on the restored tree: the six funclet rows of 0x00C73AF0 then compile the file of HEAD with the second body of ClassifyAudioExtension, which gives 12 lines. With the texts of the kit there is none.

CALLTARGETS counts 2 stand-ins: the two calls of 0x00C44460 to 0x00C3D090 `CCodaContext::SetError`, whose own row still says `CAudioSystem::SetError`. HEAD has the same; 0x00C3D090 is one of the leftovers.

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- No test on the own object of the rows in MODEL_TESTS.tsv. The game was not run.

## Landing

- Queue subject: `land: 30 addresses of the sound code keep one name each`
- Body: `Members of the CODA voices, sources and EAX manager and of libpk's banks, buffers and grid take one name, from the SDK where it has one, and every caller uses it. No own function changes a byte.`
