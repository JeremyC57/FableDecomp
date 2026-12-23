# B4 state (2026-12-23 02:45 UTC)
Order from main: B_DSHOW_2, then new kits on landed HEAD (next DirectShow kit, next vector kit); B_SALREVERB_1 after B7's B_REVERB_3A has landed.
| Kit | Folder | Rows file | State |
|---|---|---|---|
| B_DSHOW_2 | k_d4 | k10/rows_d4f.txt (66, builder proves 65) | building: `bash x/bg37.sh` (kit tables, build, checks, orph, gate, include tests). Claimed: the rows, CDynamicOutputPin.h, CBaseOutputPin.h, CBasePin.h, CBaseVideoRenderer.h, CTextureRenderer.h and three new headers. Resume: rerun x/bg37.sh from the start |
| B_VECCLEAR_3 | k_v3 | k10/rows_v3.txt (31) | gate PASS at 4ccf3150e8, reviewed, pushed to A, folder frozen |
| B_REFPAIRS_1 | k_rp | 15 rows | with A, not landed at 16b65cd8e2 |
| B_SALREVERB_1 | k_sa | rows_sa | HOLD, joint kit after B_REVERB_3A (k_sa/NOTE.txt, B7's notes in p9_b7/k3b/for_B4) |
| landed | k_sr k_ti k_tr k_dv k_d3 k_ds k_vc | | SCALAR_READERS, TREEIT_1, TREEIT_2, DATAVALUES_1, DATAVALUES_2, DSHOW_1, VECCLEAR_1 |
Next kits: k_d4/NEXT.txt (DirectShow, about 20 rows), k_v3/NEXT.txt and the README of B_VECCLEAR_3 under Left (vector).
Where sources live: the builder reads k10/src/<addr>.cpp and the objects of k10/f. After a change in k_X/src copy the file to k10/src, then FABLE_ROOT=x2 python3 k10/fin1.py ADDR and FABLE_ROOT=w2 python3 x/hg.py ADDR (x/bg40.sh shows it), then build.
Tools: tools/bt.sh KDIR KIT ROWS N (update w2, build), tools/wq.sh KDIR KIT [inc] (checks, pre-check, 7b, orph, gate on $W), tools/inc.sh KIT, tools/wmoves.sh KDIR, sr/orph.sh ENV KIT (step 3d), sr/strongpre.py (before a build: copies whose home is strong). seqN.sh and inc.sh take wtree.lock.
Builder patches: sr/patches_B4_respell_test_note.patch and sr/patches_B4_respell_kit_flags.patch, with A; tools/rb_new.py has both.
Parked: ABILITY + SPLINEPOS (k_ab) until the list of 317 is done.

## 2026-12-23, vector kits
- B_DSHOW_2 has landed. B_VECCLEAR_3 is with A, not landed.
- B_VECGROW_1 (k_v5): 19 rows claimed, k_v5/ROWS. stlport/fable_containers.h is CLOSED for it (no #elif in the middle; only add-only opt-ins below its last line). README: retail bytes for /Gr on seven rows; 0047c140 compiled against engine/CHeroLogBook.h before and after A's queued kit. Tell main it is there for review_toolset_cat.py.
- B_VECCOPY_1 (k_v4): 12 rows claimed, waits for B_VECCLEAR_3 landed; then repeat outdiff.py. 0046916b 00469012 00469149 are claimed too: only with a block below the header's last line or an explicit body in the row.
- Open vector homes not in a kit: differing copy outside 0066c3f0 00673f90 006f25a0 0088cc20 004adb50 0070b240 0086cc50 0086e5c0 00a82380 00a82480; gains a strong constructor 00477169 009e1750; caller to respell too 0043212b 00f261a0 00f27440 00f26150 00f26ae0; list kit 00471b73 00471be9 00471c19 00471c40 00471c79.
- 2026-12-23: B_REFPAIRS_1 landed (6f23dbd018); 00c6ac00 00c6ac10 00c71740 are free for B_SALREVERB_1, which still waits for B_REVERB_3A (queued at A). A's order: TREE_BOUNDS_1, DELDTOR_4, CALLTARGETS_1, B_VECCLEAR_3 (then B_VECCOPY_1).
- 2026-12-23: B_DSHOW_2 landed (f58d920151). Order: B_VECGROW_1 gate, B_VECCOPY_1 (15 rows: 12 + CRGBColour trio), B_DSHOW_3 (exact row list to main for the claim BEFORE editing), B_SALREVERB_1 when B_REVERB_3A has landed. Later: B_VECARENA (00f261a0/00f25980 00f27440/00f26c30 00f26150/00f25f90 00f26ae0/00f26920).
