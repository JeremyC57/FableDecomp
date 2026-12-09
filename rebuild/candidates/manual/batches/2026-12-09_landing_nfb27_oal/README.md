# Landing nfb27_oal (2026-12-09, account A, agent NFB27)

0x00C72600 is the `CSalOpenALVoice` constructor, 9 rows: 0x00C72600 0x00C72910 0x00C564B0 0x00C564C0 0x00C56810 0x00C56860 0x01216270 0x00C56CD0 0x01216290.

- 0x00C72600 `??0C3DAnimationUtil@@QAE@XZ` -> `??0CSalOpenALVoice@@QAE@XZ` (one-source: GameCODA SDK 2.10 COMDAT of the same 7 instructions; only two
  SDK constructors call `??0CSalBaseVoice` and retail has exactly two callers; vftable 0x012BEE40 has the SDK override set, and B's landed slots
  15 / 16 / 19 already carry CSalOpenALVoice names). 0x00C72910 -> `??_GCSalOpenALVoice`, 0x00C564B0 -> `??1CSalOpenALVoice` (implicit; slot-position).
- 0x00C564C0 / 0x00C56810 / 0x00C56860 / 0x00C56CD0 keep their selves (calls-only ports); funclet sources unchanged.
- Header: engine/CSalOpenALVoice.h, 25 lines added, none removed: opt-ins `FABLE_RETAIL_CSALOPENALVOICE_CTOR` and `..._SLOT_OVERRIDES`. PPID.txt:
  all landed includers (B's 0x00C71E10 / 0x00C71E90 / 0x00C724F0 and their tests) preprocess the same; the agent regraded B's three rows read-only: PASS.
- Table: 5 deletes, 3 adds. Catalog: /EHsc on 0x00C72600 / 0x00C72910 / 0x00C564B0. Descriptive: 4 lines. T3 nf285 0x00C72600 resolved and removed.

## Rulings (coordinator)
- R-NFB27-1: an add-only opt-in on engine/CSalOpenALVoice.h (a header carrying B's opt-ins) is allowed with includer proof and a log line to B.
- RN-NFB27-3: the T3 rename2 lines of 0x00C56860 / 0x00C56CD0 are about their self respells; this run only ports their callee spelling, so the
  two lines are set aside for the landing and restored byte-identically (as R-NFB24-1 / RN67-1).
- RN-NFB27-4: the second opt-in (slot override declarations) is accepted: add-only, no landed file defines it, and without it the class is abstract.
- RN-NFB27-1 / -2: slot-position basis for the ProcessReverbMix names and the compiler-generated OpenAL members and vftable is accepted.

Left open: the thin rows include the parent by its landed file name `C3DAnimationUtil_C3DAnimationUtil_00c72600.cpp` (file not renamed); the four
calls-only rows keep stand-in class names (D-NFB27-3); the OpenAL 2D / 3D class cut is inferred only; slots 1/2/3/8/9/11/13/14 of 0x012BEE40 are still stand-in selves.

## Landing notes (coordinator)
- First attempt: the lander held six rows (`landing recheck ... symbol`) because RESULTS.tsv carried `(unchanged)` / `(parent self)` in the
  old / new columns of the calls-only and funclet rows; the lander compares the object's symbol with the `new` column. The partial landing was
  reset (`git checkout`), the two columns were filled from SELF_SYMBOLS.tsv, and the run was landed again: 9 landed, 0 held.
- pk stage: 4 findings, waived: `??3CCodaObjectBase@@SAXPAX@Z` NOREAD / ADDR_CONFLICT(EQ) on the funclet rows 0x01216270 / 0x01216290; the copy
  is EQ at its real address 0x00C33100 (funclet artefact, as nfb26_u1 / nfb27_u2a). Witness stage run alone afterwards (GATES.txt).
