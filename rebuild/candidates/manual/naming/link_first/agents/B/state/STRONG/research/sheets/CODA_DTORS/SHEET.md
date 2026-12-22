# CODA_DTORS: destructors and deleting destructors of the sound library that share ??1T, VecDel or the CLandscapeBackgroundPatch name

Settles 00c6ac50 (4 blocks), 00c71cd0 (2), 00c73ea0, 00c77650, 00c88890 (1 each). 7 sources, one header patch (add-only, off by default).
Replaces the sheet BASEREVERB_DTOR. Its rows 00c54090 and 00c54110 are dropped: both wrote the same local class CSalSwReverb, which is refused now, and under the rule of 14:45 they need no edit (private names).

## Names
- 00c6ac50 ??1CSalBaseReverb, 00c71cd0 ??_GCSalOpenALReverb, 00c71710 ??0CSalOpenALReverb: GameCODA SDK 2.10 CODAApi.lib (SalBaseReverb.obj, SalOpenALReverb.obj) and engine/CSalOpenALReverb.h. No PDB: descriptive lines.
- 00c71cf0 ??1CSalOpenALReverb: stores the table 012bedf4 of that class.
- 00c77650 ??_GCVtable_012bf0c8: landed descriptive class name. The SDK proves the real one: ReverbDspEngine.obj has equal bytes for the constructor 00c77440, the destructor 00c775a0, Commit (00c774a0), Process (00c774f0): class CReverbDspEngine.
  Respelling that family is a later naming job (12 rows, four of them in sheet REVERB_DSPMODULE); not needed for the link.
- 00c73ea0 ??1CTestToneAudioStream, 00c88890 ??1CNullAudioStream: each is called only by the deleting destructor in slot 0 of that stream's table (012bf014, 012bf1dc). Class names from libpk/IAudioStream.h.

## Facts of the two thin rows (standing permission of 14:51)
- 00c71cd0: only reference is slot 0 of 012bedf4; calls 00c71cf0; parent 00c71710 stores the table, so its object emits the copy.
- 00c77650: only reference is slot 0 of 012bf0c8; calls 00c775a0; the object index shows ??_GCVtable_012bf0c8 in the parent 00c775a0 today.

## Rows to edit, in this order
1. 00c73ea0, 00c88890, 00c77650: no header edit.
2. header.patch, then 00c6ac50, 00c71cf0, 00c71710, 00c71cd0. If 00c71cf0 changes, leave 00c71cf0 out: then 00c71cd0 still works, because 00c71710 only declares the destructor.
- If the ??_G in 00c775a0's object has the destructor expanded instead of called, leave 00c77650 out and report it.
- 00c775a0 is also edited by REVERB_DSPMODULE (same self): any order works, the thin row follows its parent.

## Read or inferred
- Read: retail references and bytes, tables, SDK symbols and bytes, headers, sources, object index.
- Inferred: that the qualified call emits the implicit destructor (landed form in other rows), that the new headers keep the bytes of 00c71cf0 and 00c71710.
- Found beside it, no edit here: 012bf02c (slots 00c73fb0 .. 00c74230) and the table after 012bf1dc (00c88a40 ..) are CReverbFns / CReverbFnsSSE of the SDK (ScaleSamples has equal bytes); the landed names CDspOps / CMixKernelsSSE are guesses.

STATUS: READY TO TRY (compile 00c6ac50, 00c71cf0, 00c71710 and both stream destructors)
CHANGED 15:34 (main): 00c77650 is out, it goes with REVERB_DSPMODULE (see there).
CHANGED (SR29): 00c6ac50, 00c71cf0, 00c71710, 00c71cd0 and header.patch moved to sheet SALREVERB, with the slots of their table. This sheet is now only 00c73ea0 and 00c88890 (no header edit, no table). Everything above about the moved rows is history.
STATUS: READY TO TRY (compile 00c73ea0 and 00c88890)
WAITS (B7, 17:10): both rows go from a written destructor to the implicit one, and condition 1 of the owner's four (PDB flag) cannot be shown: libpk is in no PDB. Out of B_OWN_2 until there is a decision; main asks A. Drafts that match, the table records and the two retail bodies: from_b7/. The
  byte evidence: each body only stores the base's table 012beffc, not its own (012bf014 for the test tone), and the shared header declares no destructor for either class.
DECIDED (17:20): both rows stay in B_OWN_2 as strong destructors written out of line (opt-in FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS in libpk/IAudioStream.h); no implicit form.
