## R-B3-1 (B3b, 2026-12-20): two brand-new headers for B_TRACKROUGH_1 (0x0093CC60 binder of 0x0093CDB0) need a standalone commit first
Case: binder 0x0093CC60 CAIStateGroup_NonVillageGuardPatrol::IsRunnable (local model + same-TU sink stand-in of GetPBestThingInRoughArea)
ports onto the shared headers and then matches (leaf RELOCATION_MATCH, pk_all 0 NEQ, its copies of 0x0093CDB0 / 0x0093C9A0 / 0x0065E0F8 /
0x0065E117 all retail-exact; pa vs the rows: identical, except that 0x0065E0F8's own local-model vtable copy ??_7 differs from the shared
one). It needs two classes no header defines: CThingFilter_HasTrackName (Ego_r: CCharString TrackName) and CAIStateGroup_NonVillageGuardPatrol
(Ego_r sizeof 0x1C, CIntelligentPointer<const CThingTrackNode> CurrentGuardpostThing +0x14, plus a size-owner opt-in for that pointer's
ctor / ??_G). respell_batch build refuses untracked files ("rows and shared headers only"), and EXTRA_RULES says a brand-new header with no
includers may be committed alone (engine/CBaseList.h). Options: (a) main commits the two files as they are in
$S/p9_b3/k10/newheaders/ (no includers at HEAD; default-off parts guarded), then I build and gate B_TRACKROUGH_1 (rows 0x0093CC60 +
0x0093CDB0's local filter declaration -> the header; CThingCompare_Nearest.h gains OUTOFLINE_BODY; patch in k10/src/full.patch);
(b) I fold both classes into existing headers as opt-ins (CThingFilter_HasTrackName into engine/CThingTrackNode.h, the state group into
...? no fitting header). Recommendation: (a). The kit is held until then; I go on with other rows.

## R-B3-2 (B3c, 2026-12-20): B_KIDTAGRUN_1 (binder 0x00934920 of 0x00935040 / 0x0090E090) needs B_WAITMSG_2's CMessageEventFilters.h opt-in
Case: the ported binder must not emit a pick-any copy of the IsOriginatedByThing ctor (strong home 0x006AF2B0, gate 6b), which needs
FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINATED_CTOR_DECL, added by B_WAITMSG_2 (committed on B, not yet on origin/FullDecomp). Options: (a) hold
B_KIDTAGRUN_1 until A lands B_WAITMSG_2, then build and gate (source ready: $S/p9_b3/k13, NOTE_REBUILD.txt); (b) carry the same opt-in text in
this kit too (a duplicate hunk that conflicts at A's landing). Recommendation: (a). I go on with other rows and check the tip between units.
The kit also adds one guarded default-off opt-in to engine/CTCCreatureGroup.h (inline StatGetInterfaceType) and a per-row /d2inlT107
(CATALOG_EDITS; evidence: same retail object as 0x00934E50, which carries it; pk_all NEQ 1 -> 0 only with it).
