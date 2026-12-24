# R5 state, 2026-12-24 (paused by the coordinator)
**Handed over:** USED_COPIES/ (full scan, published) and PROPOSAL_004ab170/ (260 rows, README there).
**Shape-only pairs (1,021), read:** 941 other code, 73 the same instructions, 5 only call targets, 2 only registers (tmp/real_shape_all.txt). The 78 could be a second name or a wrong target: read them one by one.

## Next, in the coordinator's order; points 1 to 3 have first trials only
1. **0x00BFEA08 = __purecall** (99 pairs). The declaration is wrong, not the match. My first message was wrong here.
   - 00c22520: all 385 pairs of 11 homes come from this one text (34 more rows include it). Trial in draft/00c22520.cpp with the landed libpk/CSoundEventSet.h (FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE): own function equal, the new ??_G equal to slot 4 of the tables in Fable.exe, all unwind functions with the same bytes. Open: names of the table slots; the 34 other rows were not compiled.
   - 00c14e40, 00c14f90 (109 pairs, 20 rows): CTCBaseShell is LHA::CAtmosSystem (17 pure slots, destructor at slot 17, engine/LHA_CAtmosSystem.h; table 0x012B27E0 agrees). The holders are PKCTRList classes (libpk/CSoundAtmos.h), CDiceQuadBase is LHA::CMixerConfiguration. Nothing compiled.
   - Not looked at: CActionBase_00c09380, CAGraphicAppearanceComponent, NPlayerGui::CStatBase, NHeroInformationScreens::CBase, LHA::CFile.
2. **463 with a __fastcall home:** five rows first. Not started.
3. **Homes by size:** tools/units.py counts by source text: 7,252 pairs, 6,274 distinct. 00488d10 (66 rows, 132 pairs, homes 0048d390 and 0048d680): two switches drafted in hdr/engine/CInputProcessJumpingAndRolling.h and CJoystickPositionTracker.h. With the first and two R4b lines for ~list (0x0048CA00, 0x0048CA60), ??_GCInputProcessJumpingAndRolling has 48 bytes as in Fable.exe, but tt.py still says "names differ" for it; own function not read. The second is not compiled. HOMES_50.tsv not started.
4. "Form in retail elsewhere": read the call target or slot in Fable.exe before a cure; wrong home names go into a list of their own, first.
5. **The 969 lines:** PLAN.tsv is not written. Last counts (tools/plan.py): no edit needed 260, copy to be cured by hand 226, READY 223, HAND 157, no state yet 84, OPEN 19. Drafts: draft/, trial results: tmp/joint, tmp/th. joint.py stopped at 1,496 of 1,985 rows (tmp/jq.txt).
6. The 23 extra pairs, KITS.tsv, OWNER.tsv, REPORT.md: not written. ED2_KEEPS.txt rows stay out.
USED_COPIES_SIZE.tsv and USED_GDTORS.tsv are old; USED_COPIES/BY_HOME.tsv replaces them.

Deleted (can be made again with full/run.py): export of c82e3b5bb4, its prefixes and objects. sz.py and full/real.py need them. No process of R5 is running.
Deleted too: prefix/ (the Wine prefix of tools/rig.py). Make it again before the first compile, as a copy of the shared wine/prefix, at the path that tools/env.sh gives for WINEPREFIX.
