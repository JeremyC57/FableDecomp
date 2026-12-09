# NFB24 stage (cumulative overlay of the SalSw wave, PRIORITY nfb6) -- resume point (NFB23's, updated by NFB24 2026-12-09)

Base main d6fee8e495 (wt_BEH69).
- **Handed back land-ready:** runs initp (InitParams cut: 0x00C5BD00, 0x00C551D0, 0x00C5C2D0), createp (Create pair: 0x00C5A1D0,
  0x00C596E0, 0x00C5C1B0, ports 0x00C556E0 / 0x00C72930; stacks on initp by CSalSw2DVoice.h), initq (0x00C59BC0, ports 0x00C5B250 /
  0x00C72FE0; independent).
- **Next, in order:**
  1. The prerequisite cut F-NFB24-2: 0x00C4CF20 -> `??0CCodaObject@@QAE@XZ` with its eight callers (0x00C3C590 0x00C3CE50 0x00C3CEA0
     0x00C3DCD0 0x00C3DDE0 0x00C42D60 0x00C596A0 0x00C59BA0) as binder ports. NOT built; closure from the caller scan + bindings.
  2. The Release / destructor / ctor unit (root HELD.tsv has the row list). Its six core bodies already MATCH from the shared headers:
     start from stage/ctor_core/ctor_core_probe.cpp (one -D per body; flags /O2 /Oy /GX) and stage/HEADERS (staged opt-ins, not
     ppid-proven); evidence/CTOR_PROBE.txt says what made each match. Remaining work is the two ??_G rows, ??0CSalSwFilter, the five
     funclets, 10 binder ports (0x00C564B0 0x00C56850 0x00C568E0 0x00C3F620 0x00C3F630 0x00C55130 0x00C3F600 0x00C3F760 0x00C555E0
     0x00C72600), the tables, tests and gates. R-NFB24-1 is answered (a); R-NFB24-3 is open (where the release-test expression lives).
     Ask main to move $W forward once initp + createp have landed (the unit stacks on both).
  3. F-NFB24-1 (0x00C59C20 / 0x00C59FC0 / 0x00C59C60, and 0x00C59890 alone), F-NFB22-3, then 0x00C5ACB0's re-author, the g_OpenAL
     family (with D-NFB24-2) and slot 19.
- evidence/refgraph.tsv + cuts.tsv are regenerated at d6fee8e495 (tools/refgraph.py, tools/cuts.py; input closure_all.tsv copied
  from agentNFB18/x; it has no line for 0x00C59BC0 / 0x00C72FE0 / 0x00C72930 / 0x00C4CF20: use tools/callers.py for those).
- Tools added: tools/sdkrel.py <symbol>... (capstone listing of an SDK COMDAT with its relocation symbols: the SDK callee names).
- stage/HEADERS = the three runs' headers (CSalSw2DVoice.h, CCodaSource.h, CSalIIRFilter.h) + the staged ctor-unit opt-ins
  (CSalVoice.h, CCodaObject.h, CSalBaseVoice.h, CSalSwBaseVoice.h, CSalSwFilter.h).

## Lessons (NFB24)
- A stand-in row whose `// Leaf:` is a prefix grades LEAF_MISMATCH in strict mode; writing the full self on the Leaf line of a
  ported row clears it (0x00C72930, 0x00C72FE0).
- A binder port of a stand-in voice row can take engine/CSalBaseVoice.h as its base (0x58 bytes) and keep its own stand-in virtual
  as a new declaration: the self spelling does not change and protected base members (InitQueue, InitPlay) become callable.
- Header member offsets shift with the opt-in set: m_pMixBuffer is +0xD8 and m_nRunOutFrames +0xD4 (SDK +0xD0 / +0xCC); check the
  first qcmp listing before trusting an old row's unnamed field.
- For a stacked tracker run, build x/<run>_descriptive_names_after.tsv from the previous run's after-file (dnafter.py starts from $W).
- The SDK release objects are compiled without C++ EH; retail's ctor / dtor bodies are the same source with /GX. sdkcmp2's
  "structural differences" on those are the EH frame only.
- CSalVoice must have no declared destructor for ~CSalBaseVoice to match (evidence/CTOR_PROBE.txt).

---
(NFB23's text is in rebuild/candidates/manual/pending/2026-12-08_nfb2_salsw_wave/nfb23/stage/README.md, unchanged.)

## Update 2026-12-09 (wt_BEH69 at main 8474f9f4e0)

- stage/HEADERS/engine/CCodaObject.h now equals run objctor's copy (FABLE_RETAIL_CCODAOBJECT_CTOR: declares the constructor and
  drops the nine stand-in Is* slots). It is no longer a staged opt-in: it lands with run objctor.
- stage/HEADERS/engine/CSalSw2DVoice.h, CCodaSource.h, CSalIIRFilter.h were the landed runs' copies (initp / createp); take main's.
- Still staged and NOT ppid-proven (ctor unit): CSalVoice.h (RETAIL_SLOT_ORDER, PURE_SLOTS, IMPLICIT_DTOR), CSalBaseVoice.h,
  CSalSwBaseVoice.h, CSalSwFilter.h. New facts for the unit: PURE_SLOTS must also cover Create / Release / SetBuffer / PlayBuffer /
  Resume / ReleaseEnvelopes / EAXSet / EAXGet before any TU emits ??_7CSalVoice (retail table 0x012B8F78); ~CSalSwBuffer needs a
  header home; 0x00C596A0 = ??0CSalVoice joins the unit (F-NFB24-6); T3 lines nf285 / nf334 / nf370 / nf445 touch unit rows.
- stage/objctor_00c596a0/00c596a0.cpp: a graded calls-only port of the held row 0x00C596A0 (RELOCATION_MATCH PASS in the first
  objctor grade, before it was taken out of the run); usable if R-NFB24-5 allows it.
- ppid note for whoever proves a header with many includers: the symlink-copy method reports a false DIFF for any file whose
  preprocessed text carries __FILE__ of a header (11 files through engine/CThing.h GFAssert); see runs/objctor/logs/ppid.txt.
