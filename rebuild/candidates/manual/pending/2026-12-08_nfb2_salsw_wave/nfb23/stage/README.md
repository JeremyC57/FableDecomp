# NFB23 stage (cumulative overlay of the SalSw wave, PRIORITY nfb6) -- resume point (NFB22's, updated by NFB23 2026-12-09)

NFB23 update (2026-12-09), base main 473921bdeb (wt_BEH69):
- **Handed back land-ready:** runs swleaf (Mix 0x00C5B0F0, StartRunOut 0x00C5A6B0, PlayQueue 0x00C5B250; 0x00C5ACB0 left with one name),
  bvleaf (PlayBuffer 0x00C59720, EAXGet 0x00C59820), bufsz (Validate 0x00C5CEB0 + binder 0x00C5A250, SetSize 0x00C5CE60 +
  UpdatePlayBuffer 0x00C5A3C0; opt-in FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE in CSalSwBuffer.h).
- Run **create** (stacks on bufsz): Create 0x00C5CE00, SetPlayBuffer 0x00C5A2E0, InitPlay 0x00C5C290 (F-NFB22-2), binder ports 0x00C556E0 and
  the held ctor 0x00C5B1A0 (calls only); opt-ins FABLE_RETAIL_CSALSWBUFFER_CREATE (CSalSwBuffer.h), FABLE_RETAIL_CSALSW2D_INITPLAY
  (CSalSw2DVoice.h); 0x0143BFA8 -> ?m_asFrameBuffer@CSalSw2DVoice@@0PAFA.
- **Landing order:** swleaf and bvleaf in any order; bufsz before create. The four runs do not share a row.
- **Next, in order** (nothing below is started or built: that cuts 1-3 close without the destructors is inferred from x/refgraph.tsv;
  0x00C72FE0 / 0x00C72930 / 0x00C72600 are not in UNMATCHED_ROWS.tsv, recheck against B's batches before touching them; basis per row is in evidence/SDKCMP2_survey.txt):
  1. InitParams cut: 0x00C5BD00 (one-source pending R-NFB23-1: 69 / 69 instructions, 200 v 203 bytes) with callers 0x00C551D0 and
     0x00C5C2D0 (the 3D / 2D InitParams, SDK bodies of the same length; they need selves too, they are OPEN slots).
  2. Create pair: 0x00C5A1D0 (same length as the SDK) + 0x00C596E0 (fork: 11 v 38 bytes, slot-position) with callers 0x00C556E0,
     0x00C5C1B0, 0x00C72930.
  3. InitQueue 0x00C59BC0 (F-NFB23-1): cut {00c59bc0, 00c5b250, 00c72fe0}.
  4. The ctor / dtor unit (HELD.tsv): Release pair + the two destructors + ??_E pair + ctor with 0x00C59BA0 / 0x00C6B9A0 / 0x00C5D0A0 and
     the binders 0x00C3F600 / 0x00C3F760 / 0x00C555E0. Needs the header opt-ins listed in HELD.tsv and the R-NFB4-1 CSalVoice.h order.
  Ask main to move $W forward once bufsz + create have landed before stacking 1 or 2 on them (0x00C556E0 is in both create and 2).
- **The ctor 0x00C5B1A0 is still HELD** (root HELD.tsv has the exact remaining closure).
- x/refgraph.tsv + x/cuts.tsv are regenerated at 473921bdeb (tools/refgraph.py, tools/cuts.py; inputs x/closure_all.tsv and
  evidence/VTABLE_*.tsv copied from agentNFB18).
- Tools added: tools/sdkcmp2.py (instruction-level SDK COMDAT v retail comparison: structural v displacement-only differences; use it for
  every SDK-based descriptive line), tools/qcmp.py <obj> <addr> <symbol part> (one object v retail, relocs masked).
- stage/HEADERS = main + the R-NFB4-1 CSalVoice.h opt-in (still used by no run).

## Lessons (NFB23)
- A row that includes engine/CSalBuffer.h needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 for the clang gate (CSalOpenALBuffer).
- A binder port whose test stubs the old callee spelling fails LINK_FAIL: ship a tests/<addr>_test.cpp with the new stub (create: 00c556e0).
- For a stacked tracker run, concatenate the descriptive after-files of all stacked runs (one run's file hides the others' lines).
- The slots at and after IsSoftware (4) are the same in the default PASS22 order and in the retail order, so leaf rows that only call
  slots >= 4 need no CSalVoice.h opt-in.
- CCodaSource.h's inline GetBuffer / IsLooping / GetSourcePlayCursor (macros PASS22 + UPDATE_PASS30 + CSALOPENALVOICE_QUEUE_CORE_PASS31)
  reproduce retail's shape in PlayBuffer; no view of the source is needed.
- The witness derive reports table gaps that predate a run (bvleaf: the 0x00C4E380 pair): add them as in-run TABLE_CHANGES adds, then
  rerun trkrun3 + wit.
- The Release pair (0x00C5A1F0 / 0x00C59710) has the two destructors 0x00C3F3D0 / 0x00C3F490 as binders. Those TUs emit the voice
  vftables (stand-in classes today), so their re-port belongs to the ctor / dtor unit; a call-only port would leave the retired
  ?Stop@... spelling in the stand-in vftable slot.

---
(NFB22's text is in rebuild/candidates/manual/pending/2026-12-08_nfb2_salsw_wave/nfb22/stage/README.md, unchanged.)
- 0x00C72600 (the other caller of 0x00C59BA0) is named in B's batch notes (batches/2026-12-08_landing_acctB_b12b16/NOTES_00c724f0.md): settle its owner with main before the ctor unit ports it.
