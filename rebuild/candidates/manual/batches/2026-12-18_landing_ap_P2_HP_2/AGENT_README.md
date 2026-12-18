# Kit P2_HP_2: header ports of four split records (CTCBoastingPosition::OnBoastAccepted, CCombatActionBase::GetFrameUpdateTime, CThingBuilding::GetIsAvailableForResidency, CVideoSys::WaitForState), 7 rows, 3 tracker moves

Producer P2 (PLAN6, lane C units), owner directive 2026-12-18 "header ports, tool first, then hand ports" (EXTRA_RULES).
Built at 611d335dfa with `respell_batch.py prep` / `build --headers`.

**Tool first.** `hport.py plan` / `run` on P2 units 67 to 71 (R2/H, largest first) ported 3 records unattended. Those are kits
P2_R2U68P2_1 and P2_R2U71P2_1, gated separately. Most of what the tool left is rows reserved for other producers, STL-template
binder targets, or binder compile errors. The four records here are the tool's leftovers, done with its own primitives per record:
`autoport.py` on the WaitForState self, the committed `brebind.py` on 0x008F2C60 and the WaitForState binders, and brebind's
planned edit for 0x007EBBC0 (proof `$L`-only, which respell_batch's lmap pairs). Then hand cleanup. Every row is proven by the build
(objeq_rename with lmap's `$L` renames), and the tracker check matches (3 moves).

**0x00782390 CTCBoastingPosition::OnBoastAccepted(CThingCreatureBase&)** (binder 0x007EBBC0 CTCActionUseAcceptBoast::OnActionUse).
- The binder includes engine/CTCBoastingPosition.h. It calls the PDB member by reference in place of the local
  `CTCBoastingPosition_Calls` pointer stand-in.
- Opt-in FABLE_RETAIL_CTCBOASTINGPOSITION_HPORT_00782390 (add-only, off by default, declaration only): a `class CThingCreatureBase;`
  forward declaration and the member declaration.

**0x008571C0 CCombatActionBase::GetFrameUpdateTime() const** (binder 0x008F2C60 CMainGameComponent::GetCurrentFrameFinishTimeApproximation).
- The binder includes engine/C3DVector.h and engine/CCombatActionBase.h. It calls the header member, qualified (no virtual dispatch, as
  retail), in place of the free helper `gcf_helper`.
- The header already declares the member (no header edit).

**0x0082E0E0 CThingBuilding::GetIsAvailableForResidency()** (binder 0x00502E90 CWorldMap::PopulateRegionWithVillagers).
- Declaration correction in engine/CThingBuilding.h: this edit is not add-only. Inside the existing FABLE_RETAIL_CTHINGBUILDING residency
  opt-in, the declaration was `bool GetIsAvailableForResidency() const;` (QBE). Both PDBs spell it non-const:
  `?GetIsAvailableForResidency@CThingBuilding@@QAE_NXZ` (Ego_r.pdb 0x00559BB0, FableWin.pdb 0x01D83E20). The self row 0x0072F9E0's view
  already binds it.
- The only landed includer that turns that opt-in on is the kit row 0x00502E90, whose source is unchanged. Its object now binds the PDB spelling.
- The thin row 0x004FB310 CWorldMap::PeekDefinitionManager includes 0x00502E90's source, so its object carries the same call. It is
  proven by the same rename as a HAND map-only line (the census lists no such callee for it).

**0x00A3B0F0 CVideoSys::WaitForState(_FilterState)** (self, binders 0x00A3B1C0 Pause, 0x00A3B1F0 Stop). The record does not move.
- Self: `WaitForState(long)` becomes the PDB `WaitForState(enum _FilterState)`, same body. The binders call
  `WaitForState((_FilterState)1)` / `WaitForState((_FilterState)0)` through engine/CVideoSys.h under the landed-includer prelude.
- Left: binder 0x00A3B330 IsFinished keeps its local model and its old spelling. It defines its own strong stand-in of Stop so
  that retail's same-TU inlining of Stop 0x00A3B1F0 happens, and Stop 0x00A3B1F0 is a strong self. Under the strong-local-copies rule
  an inline goes only over a non-strong home (coordinator, 2026-12-18), so the row stays as it is. LEFT.tsv lists the residual text
  hit, and RESIDUAL_OK.tsv books the old spelling's one remaining table line (0x00A3B330) with that reason. The three ported rows still take the PDB spelling, which leaves one binder to the record.

**Header census.** 864 includers of the 14 headers the kit's rows touch, 3 differ: 0x004FB310, 0x00502E90 and 0x00A3B1C0/0x00A3B1F0
through their own new includes. All are kit rows, proven. The behaviour tests are self-contained models and do not link the row objects.

**Addresses taken.** 00782390 (binder 007ebbc0), 008571c0 (binder 008f2c60), 0082e0e0 (binders 00502e90, thin 004fb310),
00a3b0f0 (self, binders 00a3b1c0, 00a3b1f0) (lane C / P2).

**Moves (3).** 00782390, 008571c0 and 0082e0e0: split_fixable -> agree_pdb.

**Left in the units (measured, not staged).**
- 0x00A3B330 IsFinished: see above (strong local copy of Stop).
- 0x0082E090 (binder 0x008A1CC0 SetResidency): brebind's planned edit drops the local CThing / CIntelligentPointer models, and the row then
  fails to compile on the header (the m_flags / HomeBuilding accessors, GetScriptThing). This needs a retype of the row, not taken.
- 0x006C5630 (binder 0x0095FED0, CDefPointer<const T> return, pick-any risk), 0x00A0C380 (real byte difference), 0x007046D0 (CCountedPointer by
  value), 0x006D5850, 0x0071A940, 0x00786670, 0x0090CA60 (protected member), 0x00845CE0 (compile errors): not taken.
- 0x00449910 GetPlayer edits (0x0083C690, 0x006A9D10, 0x0082D1D0) need self ports of CPlayerManager rows 0x00449D20 / 0x0044A2A0 first.

## Landing
- Queue subject: `land: P2_HP_2, CTCBoastingPosition::OnBoastAccepted, CCombatActionBase::GetFrameUpdateTime and CThingBuilding::GetIsAvailableForResidency lose their last stand-in binders and CVideoSys::WaitForState takes its PDB spelling, through header ports, 7 rows, 3 tracker moves (PLAN6 kit P2_HP_2)`
- Body: `Binders call the PDB members through engine/CTCBoastingPosition.h (one add-only opt-in), engine/CCombatActionBase.h and engine/CThingBuilding.h, whose residency declaration is corrected to the non-const spelling both PDBs give (its only opt-in includer is the kit row). The WaitForState self and two binders take the enum spelling; IsFinished keeps its strong local copy of Stop. Tool first (hport plan/run on units 67 to 71), then autoport and brebind per record plus hand cleanup. Built at 611d335dfa: 3 moves to agree_pdb.`
