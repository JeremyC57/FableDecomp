# buf (NFB2, 2026-12-08): HELD whole -- the wave's closure crosses the header set (R-NFB2-1)

Brief scope 1: respell the stand-ins of NFB1's census (_syms.txt, 12 spellings) and port every D:/U: row. Before porting, the wave's
one-name closure was rebuilt by ADDRESS (evidence/RETAIL_REFS_BY_FUNCTION.txt: every retail function that calls, jumps to or addresses
a wave address, mapped to its landed row) and by the SDK's own relocations (all 116 CODAApi.lib Release members). Result: root CLOSURE.tsv.

What the census missed:
1. **Third spellings already present**: 0x00C35D10 (self CEntryTable_00c35d10::GetCurrentEntry + CircularQueue binding), 0x00C5D0A0
   (??0CAudioRingBuffer + ??0CStatic_00c5d0a0), 0x0143BF68 / 0x0143BF88 (g_mixRing / g_monoRing + g_CStatic_00c5d0a0_* +
   g_AutoTinyThunkObject_* in the atexit thunks), 0x00C5CE00 (Init@CAudioRingBuffer + Open@CAudioStream_00c5c290).
2. **Siblings pulled by the type change**: a user ported onto engine/CSalSwBuffer.h must spell every buffer member it calls the SDK way:
   0x00C5CEB0 Validate (00c5a250 calls it beside Remove), 0x00C5CE00 Create and 0x00C5D0A0 the ctor (ctor, static initializers,
   CSalSw2DVoice / CSalSw3DVoice ctors 00c3f760 / 00c555e0, SetPlayBuffer 00c5a2e0, CSalSw2DVoice::InitPlay 00c5c290, Create 00c556e0).
   The Advance port emits ?RemoveBuffer@CCodaBufferQueue (0x00C44270, also called from 0x00C35A10).
3. **Forced self flips** (R-NFB2-2): m_ProcessBuffer is private and m_FormatBuffer protected in the SDK (llvm-nm `0` / `1`), so every
   landed user of 0x0143BF68 / 88 must become the SDK CSalSwBaseVoice member: 00c5a2a0 InitPlay, 00c5a5b0 ConvertFormat, 00c5b1a0 the
   ctor (+ funclets 012162f0 / 012162f8; this is D-NFB1-1), plus the static-storage rows 01224c00 / 01224be0 / 0122ae50 / 0122ae40.
4. **Header-set crossings**: the ctor port calls the base ctor 0x00C59BA0 (??0CCodaVoice = SDK ??0CSalBaseVoice) and unwinds into
   0x00C3F3D0; the InitPlay port calls the base 0x00C59860 (?Reset@CCodaVoice); all three need engine/CSalBaseVoice.h (not in this
   brief's set, H-NFB2-1). The atexit thunks / funclet reach the ICF-folded 0x00C3E4C0 (??1T placeholder, R-NFB2-3). 0x00C73050 is
   CSalOpenALVoice::Update (SalOpenALVoice.obj), with a local CAudioSource model.

Size: about 40 landed rows (CLOSURE.tsv, 50 lines incl. data and unchanged rows) versus NFB1's ~20. Per the brief ("hold the whole wave
rather than leave one address with two names") the wave is held; the staged proof is held/bufstage (4 definers MATCH PASS strict).

reloc_bindings lines deleted or respelt by this run: none (held). The wave-time deletes are listed per row in CLOSURE.tsv /
NAME_FIXES.tsv / held/bufstage/TABLE_CHANGES.tsv.

Frees: nothing yet. B's 0x00C5B7C0 keeps 4 RELOC_NAME warnings (ProcessSamples 0x00C5B480, SetNextPlayBuffer 0x00C5B300,
ProcessSilence 0x00C5AF50, and the accepted GetDesc alias at 0x00C3C4A0).
