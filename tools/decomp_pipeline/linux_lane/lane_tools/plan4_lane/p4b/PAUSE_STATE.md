# Agent B (PLAN5 round 24): state at the pause (2026-12-17, owner's pause)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`. Round-24 work is in `$S/p4b/r24/a/probe/` (probe sources only; nothing compiled).
Earlier notes: PAUSE_STATE_round23.md .. _round1. Agents never commit or push. Disk rule as before.

## State
- No kit built, no gate run, no worktree made, and no cl.exe started this round. Tracker moves this round: 0.
- Round-24 scripts are ready: gate24.sh / dry24.sh / reset24.sh / dry_check24.sh (on `$S/wt_p4b24`; dry24 calls dry_check24).
- At the pause, P4B_R23A had landed (af52cf9054) and P4B_R23B was landing (queue start 22:23:40). Create `$S/wt_p4b24` once R23B
  is in `$S/landq.done`.

## Kit in preparation: P4B_R24A (CIntelligentPointer<> B5 + B4 0x0050F380 + R23B correction)
Probe bodies in `r24/a/probe/` are edited from the FETCH_HEAD (4921ff7564) text and are NOT compiled yet. Copy probe.sh from r23/b/probe, sed
wt_p4b23 -> wt_p4b24, and run it on the four binders. Then rebase the probe bodies on the tip if those files changed.
- **0x00655145** (B5, ctor of CIntelligentPointer<const CThingPhysical>, vtable 0x0125A294 RTTI `.?AV?$CIntelligentPointer@$$CBVCThingPhysical@@@@`).
  The self row is already PDB-spelt. The binders are:
  - `0064a450.body.cpp` / `00656b1b.body.cpp` (CQuestInfoElementBar ctors): local `CIntelligentPointer_CThingPhysical` replaced by the
    shared header with `FABLE_RETAIL_CINTELLIGENTPOINTER` + `_CTOR_OUTOFLINE`; `PThing` is `CIntelligentPointer<const CThingPhysical>`.
    Check: does the member's virtual dtor add EH state or an implicit dtor? The two HEAD texts have no hdr warnings; the gate's step 1e must stay clean.
  - `006463ff.body.cpp` (CQuestInfoElementBar::Update): the local template is kept (it is already present at HEAD). Changes:
    the ctor becomes `CIntelligentPointer(T* item)`; T = const CThingPhysical for PThing and the local `found`; and IS_THING_ALIVE becomes
    the template `IS_THING_ALIVE<T>(const T&)` (PDB spelling `??$IS_THING_ALIVE@V?$CIntelligentPointer@$$CBVCThingPhysical@@@@@@YI_N...`
    = 0x00655D04's self). Watch 0x00655D04 for a move or a spelling gain.
- **R23B correction, 0x00655180 (open item, coordinator ruling: fix it in this kit, 0 moves):** R23B landed it as
  `??4?$CIntelligentPointer@VCThingPhysical@@@@QAEAAV0@ABV0@@Z`. Its correct spelling is `??4?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAEAAV0@ABV0@@Z`.
  Evidence: Ego_r layout CQuestInfoElementBar::PThing +61 = `CIntelligentPointer<CThingPhysical const>`; Ego_r names
  `??4?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAEAAV0@ABV0@@Z` (egor_pdb_names 02104475); the binder 0x006463FF assigns PThing.
  Steps:
  - Change the explicit instantiation in the self source to `const CThingPhysical`, and the catalog / relabel name to match.
  - Respell 006463ff's operator= call in the same kit.
  - Add the DECISIONS line with that evidence, a README "correction of P4B_R23B" note and a FINDINGS line.
  - Check that the non-const spelling is then bound to no address (self_symbols, reloc_bindings).
- **0x0050F380** (B4, ctor of CIntelligentPointer<CThingBuilding>, vtable 0x01244344 RTTI CThingBuilding): `00931010.body.cpp`.
  - Local `CIntelligentPointerBuilding` replaced by the header template, with the default inline ctor (retail inlines it once and calls
    0x0050F380 out of line the second time, so NOT CTOR_OUTOFLINE) plus `_ASSIGN`.
  - Adds `class CBaseObject {}` + `CThing : CBaseObject` + `CThingBuilding : CThing`, because the header's SetPointer static_casts to CBaseObject.
  - Unproven: whether VC still inlines exactly one of the two. If the probe differs, try FORCEINLINE / OUTOFLINE splits, else LEFT.
- Expected moves if all binders bind: 0x00655145 and 0x0050F380 split_fixable -> agree_pdb (plus possibly 0x00655D04). That is under five,
  so bundle with the next unit kit (NInventory::CTCInventoryBase) per the brief.

## LEFT / next
- **B4 0x004A96F0** (11 binders). Retail stores vtable 0x01238C6C = CIntelligentPointer<CThing> (rtti-vtables-full), so the binders that call it
  "const CThing" (0x00961E80, 0x0096E540) are mislabelled locally. Each binder needs its own port: a large unit, not probed. Binders:
  004dabbc, 004daee9, 004db15e, 004db3db, 0065ef94, 0078839a, 00789238, 007898a3, 00961e80, 00961fb0, 0096e540.
- B3 copy ctors (Codex C11 Buynode binders), 22 B7 vftable records and A2 0x01237F1C: as in round 23.
- Side note, not acted on: 0x00967650's local CIntelligentPointerThing comment says vtable 0x01244344, which RTTI gives as CThingBuilding.
- Then: NInventory::CTCInventoryBase (33), GFSerialiseMapBinaryOut<>() (27), the __pop_heap<>() / pair<> sort TUs, CTCGraphicAppearance (16),
  CCharString (15), FindMostRecentMessage<>() (14).
