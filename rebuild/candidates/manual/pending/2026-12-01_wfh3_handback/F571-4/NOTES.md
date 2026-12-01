# WH3F F571-4 (wfh3) notes

- **Unit:** UNITS/wh3f_f571_4 (one row, 0x0041735A CMainGameComponent::InitWorld). Every gate is in its README.md.
- **Verdict: held** for RULINGS_NEEDED RWH3F-2 only. land_check pre's screen flags the spaced-hex comment in HEAD's own landed source,
  which orig/ and head/payload.json must copy. Every other gate passes.
- **Diagnosis:** NF571's DIFFER(189v190) was the CCharString argument temporary (built after the float push), not the CWorldInit ctor.
  A block-scoped named local, HEAD's form, gives retail's order.
  - The ccl rebuild of NF571's draft was a reproduction, not a probe.
- **Probe budget: 1 of 2 used.** Probe 1 passed on the first vland grade, both modes.
- **Field set:** retail-indifferent; five fields on the Ego_d length (63 = VC7.1 /Od of the 5-field body). Non-blocking ruling
  RWH3F-1.
- **Header hunks:** add-only, plus one assert pin (FABLE_STATIC_ASSERT_AT(15, ...), the same typedef name).
- **Tracker:** 004a67d0 -> agree_pdb; 004193e8 split_unknown -> split_fixable (PDB narrowing). 0 NEW_SPLIT.
- **relabel.tsv:** 004193e8 -> boost::scoped_ptr<CWorld>::reset. FOLLOWUPS.tsv WH3F-FU1 is that row's own self respell.
- **tools/:** copied from F570-1's folder and repointed. New here: job_vl1.sh, job_link1.sh, job_gsrc2.sh, job_equiv.sh, job_objeq.sh,
  job_trk.sh, job_ng.sh, callee_pairs.py, noflag_reach.py.
  - job_gsrc2.sh's grade_src output is not used: it compiles with the base flags, not the row's /O1 /Oy-.
- **Lock:** 0041735a released.
