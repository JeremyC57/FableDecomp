# B_TRACKROUGH_1: CAIStateGroup_NonVillageGuardPatrol::IsRunnable 0x0093CC60 leaves its local model for the shared headers and binds GetPBestThingInRoughArea<CThingFilter_HasTrackName, CThingCompare_Nearest, CThingTrackNode> 0x0093CDB0 and the CIntelligentPointer<const CThingTrackNode> vftable 0x0125A894

REVIEW: header edit (one guarded default-off opt-in in engine/CThingCompare_Nearest.h) and a binder port of a row-local class model (0x0093CC60).

Account B link-first kit (B3, group 2: 0x0093CDB0 split_fixable, "binders with same-TU stand-ins"). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_TRACKROUGH_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 8a755922e2. Gated at 8a755922e2.
Held until the two headers of B_HDR_TRACKROUGH_1 were on the tip (R-B3-1; landed c08aa7a7c9).

**Problem.** GetPBestThingInRoughArea<CThingFilter_HasTrackName, CThingCompare_Nearest, CThingTrackNode> 0x0093CDB0 carries its PDB spelling
(Ego_r.pdb 0x00960510, FableWin.pdb 0x02B82640), but its only caller CAIStateGroup_NonVillageGuardPatrol::IsRunnable 0x0093CC60 was a local
model (CAIStateGroupBase / CAIBrain / C2DBoxI / filter / comparator / pointer stand-ins) whose same-TU noinline stand-in
`?GetPBestThingInRoughArea@CThingSearchTools@@QBE_NABVC2DBoxI@@ABVCThingFilter_HasTrackName@@ABVCThingCompare_Nearest@@PAPAVCThingTrackNode@@@Z`
split the self, and whose pointer temporary stored a local `??_7CIntelligentPointerTrackNode@@6B@` for retail's vftable 0x0125A894.

**Rows (2, all in band).**
- 0x0093CC60 binder port: shared headers engine/CAIStateGroup_NonVillageGuardPatrol.h (FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL +
  _POINTER_OWNER), engine/CThingFilter_HasTrackName.h, CThingSearchTools.h with the template row's BESTROUGH_BODY opt-ins (so this TU's pick-any
  copy equals 0x0093CDB0's), CThingCompare_Nearest OUTOFLINE + the new OUTOFLINE_BODY. RELOCATION_MATCH, 0 NEQ (was a local model).
  Leaf proved by leafeq under two map lines: the template call (census pair) and the vftable (HAND,
  `??_7?$CIntelligentPointer@$$CBVCThingTrackNode@@@@6B@`, Ego_d name set; retail 0x0093CC60+0x112 stores 0x0125A894).
- 0x0093CDB0: the source's comment block names the filter header (landed); bytes unchanged, RELOCATION_MATCH, 0 NEQ.

**Headers.** engine/CThingCompare_Nearest.h, one add-only opt-in, default off (build `--headers`: 62 includers, 2 differ, both kit rows):
FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY (with OUTOFLINE): the operator() template defined after the class, not inline. The TU sees the
body (VC7.1 then loads Pos's three words before storing them, 0x0093CD1A..) while /Ob1 keeps the call out of line (0x0093C9A0, whose pick-any copy
the TU emits identical). No flags changed.

**Names.** IsRunnable, the template instance and the vftable are in the PDB name sets (no descriptive line). Old spellings: definer_check 2 deletes,
0 kept.

**Link items cleared.** 0x0093CDB0 (split_fixable) and 0x0125A894 (split_fixable, vftable; out of band, target only, in no pause file).

**Home changes.** None.

**Moves.** EXPECTED_MOVES.tsv (2): 0x0093CDB0 split_fixable -> agree_pdb; 0x0125A894 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CAIStateGroup_NonVillageGuardPatrol::IsRunnable 0x0093CC60 leaves its local model for the shared headers, binding GetPBestThingInRoughArea<CThingFilter_HasTrackName, ...> 0x0093CDB0 and vftable 0x0125A894, 2 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B3): 0x0093CC60's local model called a same-TU non-template stand-in of the track-node rough-area search and stored a local pointer vftable, splitting 0x0093CDB0 (Ego_r + FableWin name) and 0x0125A894. It now builds on the landed CAIStateGroup_NonVillageGuardPatrol / CThingFilter_HasTrackName headers and CThingSearchTools.h (the template row's opt-ins) with one new default-off CThingCompare_Nearest opt-in (out-of-line visible operator() body). RELOCATION_MATCH, 0 NEQ, the TU's pick-any template copy identical to the row's.`
