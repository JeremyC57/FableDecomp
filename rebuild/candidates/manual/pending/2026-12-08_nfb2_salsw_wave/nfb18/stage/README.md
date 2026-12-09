# NFB18 stage (cumulative overlay of the SalSw wave, PRIORITY nfb6) -- resume point

FABLE_ROOT = wt_BEH69 at ba0073c239. Overlay: `stage/HEADERS/` (cumulative; use it as FABLE_HDR_OVERLAY / HOV for every later step):
- engine/CSalVoice.h: R-NFB4-1 opt-in `FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER` (with PASS22: Create, Release, SetBuffer, IsSoftware, Is3D,
  IsCreated); ppid 54 includers same (evidence/PPID_CSalVoice_slot_order.txt); probe x/probe/vtp.cpp: the full ??_7CSalBaseVoice /
  CSalSwBaseVoice / CSalSwVoice now have retail's slot order (evidence/VTGATE_SLOTORDER.txt, VTABLE_<addr>.tsv). Not yet in a run.
- engine/CSalSw3DVoice.h `FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES` (probed: evidence/PROBE_2D3D.txt, 28 slots; the 2D half of H-NFB4-2 is not written) and engine/CSalSwBuffer.h `FABLE_RETAIL_CSALSWBUFFER_MOVEFROM`: in run slotleaf.

Cut map: evidence/CUTS.tsv (per address: the minimal closed cut = the address + its landed referencers as binder ports), evidence/REFGRAPH.tsv
(self today, target, code refs -> owner, .rdata refs, witnesses, B marks). Tools: tools/refgraph.py + tools/cuts.py regenerate both from $W.

| step | rows | state |
|---|---|---|
| R-NFB4-3 | 0x00C59880 | ANSWERED: propagated label -> SDK self ?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z + descriptive line (stage/DESCRIPTIVE_NAMES_STAGED.tsv; the root DESCRIPTIVE_NAMES.tsv holds only slotleaf's 16 lines). Moves with its binder 0x00C5A2E0 (CUTS min(00c59880)) |
| slotleaf | 16 leaf slot functions + MoveFrom | HANDED BACK (runs/slotleaf), land-ready |
| held | 0x00C3F450 IsCreated, 0x00C3F460 SetBuffer | closed alone, held on R-NFB18-1 (slot identity; body != SDK). Blocks every step-03 vftable emitter |
| 01_bufdef + 02 | 0x00C5CF00 / CF20 / CFD0 / CEA0 (NFB4 stage/01_bufdef, sources unchanged) + 0x00C44320 / 0x00C44270 / 0x00C35D10 / 0x00C432F0 | NOT closed alone: needs binder ports of 00c35a10 00c43a10 00c54f30 00c5a250 00c5a2a0 00c5a5b0 00c5af50 00c5b030 00c5b0f0 00c5b300 00c5b480 00c73050 (each keeps its self and its untouched stand-in callees, respells only its calls to the 8 definers). 01_bufdef must be regraded at ba0073c239 first. Not started here |
| next small cuts | min(00c59880) = {00c59880, 00c5a2e0}; min(00c5b030) = {00c5b030, 00c5b480}; min(00c5ceb0) = {00c5ceb0, 00c5a250}; min(00c35d10) = {00c35d10, 00c5b300}; min(00c59860) = {00c59860, 00c5a2a0} | each = one respell + one binder port. NOT recommended: a binder such as 0x00C5A2A0 / 0x00C5B480 would then sit on two buffer models and be ported twice; do the bufdef+queue composite instead (one port per binder). 0x00C59880's staged descriptive line is stage/DESCRIPTIVE_NAMES_STAGED.tsv |
| 03 statics + forced flips + ctor | 0x0143BF68 / 88 / C5C0 / CBC0, 01224c00 / 01224be0 / 0122ae50 / 0122ae40, 0x00C5A2A0, 0x00C5A5B0, 0x00C5B1A0 (+ funclets), D-NFB1-1 | unblocked by the CSalVoice.h opt-in (vftable emitters now match retail order for Base / SwBase / SwVoice); min cuts in CUTS.tsv (0x0143BF68 pulls 7 incl. B's 0x00C5B7C0, which already references the target spelling ?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A unbound: F-NFB4-2, not a blocker) |
| R-NFB4-4 | 0x00C3E4C0 | not probed (7 referencers: 0x00C5D0C0 + 6 funclets / thunks) |
| 04 / 05 / 06, 0x00C5ACB0, g_OpenAL, slot 19 | as NFB2's order | not started |

Disk: delete runwork/<run>_work/lvw_* and x/trk_<run> after each run is recorded (x/trk_before/rec.json is reused).
