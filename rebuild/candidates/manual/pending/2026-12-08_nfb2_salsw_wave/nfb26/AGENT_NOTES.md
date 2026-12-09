# NFB26 notes (SalSw base-voice unit U1; U2 not started)

Work dir: this directory. Source tree read: wt_BEH69 at c5883efc2a. Nothing written outside this directory; no git.

## Land-ready
- `runs/u1` (20 rows): see its README.md. All gates in the README "Gates" table.

## Verified (read or ran)
- All 20 rows compile under cl 13.10.3077 to RELOCATION_MATCH/MATCH + test PASS, non-strict and strict, on the new overlay and
  on the after sandbox (tables, catalog, headers applied). evidence/GRADE_new_*, GRADE_after_*.
- Emitted vftables: ??_7CSalVoice (17 slots), ??_7CSalBaseVoice (19, 0x012B5C10), ??_7CSalSwBaseVoice (28, 0x012B5C60) equal the
  landed selves slot by slot; ??_7CSalSw3DVoice (28, 0x012B8AE0) equal except slot 24. evidence/VTABLES.txt.
- SDK 2.10 COMDAT compare for each respelt symbol: evidence/SDKCMP.txt (ctor / Release bodies equal modulo relocation;
  the three destructors have the same statements but retail carries a C++ EH frame, SDK does not).
- Ownership: no row is in UNMATCHED_ROWS.tsv, the B pools, or a *acctB* batch; T3 holds checked (00c72600 = nf285,
  released by R-NFB24-1). evidence/OWNERSHIP.txt.
- FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR : grep of HEAD rebuild/src, include, tests, candidates, build_candidates.ps1 and tools finds one source user, landed 0x00C596A0 (a row of this run, where it is now a comment only), the header itself, a staged copy of CSalVoice.h in pending/2026-12-08_nfb2_salsw_wave/nfb25/stage/HEADERS, and prose. Block removed from CSalVoice.h; the nfb25 staged header copy still has it (do not land that copy over this one).
- B rows 0x00C724F0 / 0x00C5B7C0 still grade MATCH / RELOCATION_MATCH PASS on the after tree (read-only regrade).

## Inferred (not proven)
- That retail's EH frame in the three destructors comes from the build flags of the game's fork (/EHsc with a noexcept-unknown
  callee) and not from a source difference. The body is reproduced; the cause is a guess. Hence the slot-position basis (R-NFB26-1).
- 0x012B8AE0 ends split_unknown because reloc_bindings keeps a second name (witness 0x00C555E0, U2): verified in the table. 
- That 0x00C54F30 (slot 24 of the 3D table) is CSalSw3DVoice::Mix: slot position only; not compared to the SDK COMDAT yet.
- That 0x012BEE40 is the vftable of the class constructed at 0x00C72600 (the witness derives it; the class name is a stand-in).

## Tool notes
- tools/pkrun.sh now skips funclet self lines (`Unwind@`) in the --addrs file; feeding them gives false NEQ on the parent.
- A funclet row must keep its `// Grade: ... funclet block offset 0x..` line or the witness sim grades it as a function.
- ppid: compare a second time ignoring blank lines before reading a DIFF (clang -E -P artefact).
