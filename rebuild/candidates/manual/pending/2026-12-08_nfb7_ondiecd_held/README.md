# NFB7 run ondiecd (held 2026-12-08): 0x00668ED0 -> `??$checked_delete@VCThingBodyReorienter@@@boost@@YIXPAVCThingBodyReorienter@@@Z`

Name from FableWin 0x01DABC70 only (one PDB, used as proven, noted). Held because the row-local stand-in becomes a local CThingBodyReorienter
while engine/CThingBodyReorienter.h exists (R522-7: a port onto that header). H-NFB7-1 (FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL) is
granted (landing_nfb7_deletedata README, RN-NFB7-2); its header form, ppid and hdrcheck2 are in run_ondiecd/evidence/H-NFB7-1/ and need a
regrade before landing. Its one table line (delete `??1CTCMapwho@@QAE@XZ 00863790 00668ed0`) lands with it. Queue: `PRIORITY nfb9`.

**Superseded 2026-12-08:** landed by agent NFB9 as `batches/2026-12-08_landing_nfb9_ondiecd` (with the held delete of `??1CTCMapwho@@QAE@XZ 00863790`).
