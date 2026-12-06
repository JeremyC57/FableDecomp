# Agent BEH16 (2026-12-06): behaviour lane after BEH15 (worktree wt_BEH16 = HEAD 6f6c94b069)
Tools: BEH15's tools/ copied (paths -> agentBEH16 / wt_BEH16, oracle tag BEH16_); new tools/lcpre.sh (land_check pre real + no-claim).
Overlay: no run of this agent changes a header (graded with the empty overlay $A/emptyovl); staged_rsC/ (CThing.h _ORIGINAL_SAVE) copied
from BEH15 for the CThing probe only. Tracker baseline $A/trk/rec.json = naming_status --dump-rec on the worktree.

## Item 1: vtgate2 gap -- DONE (tools/vtgate2.py; logs/vtgate2_*.txt)
- Function start = known entry, or after 0xCC padding, or (new) after a `C3` ret or a `C2 xx 00` ret imm16 (also used for every slot).
- Dword after the retail table: a function start -> RETAIL_LONGER (BAD). Any other .text dword -> RETAIL_LONGER (BAD) unless PROVEN
  mid-instruction: a capstone linear sweep from the nearest known entry at most VTG_MIDCAP (default 0x100) bytes below steps over it.
  Fable.exe has no base-relocation directory (no exact fixup test). VTG_STRICT_END=1 = the brief's literal "never END" (fails the CThing
  probe: RULINGS_NEEDED 1).
- `vtgate2.py --selftest`: planted controls with FN emptied (entry after C3 -> start; after C2 xx 00 -> start), a boundary non-entry
  (0x004CBFB3) -> not proven -> fail, mid-instruction 0x004CBFB1 / 0x00444E45 -> END, beyond the cap -> fail: SELFTEST PASS.
- CThing probe (probe/vt.cpp, staged CThing.h): ??_7CThing 46 slots OK, END 0x00444E45 inside `call` at 0x00444E41 (sweep from entry
  0x00444E10) -> GATE2 OK; strict variant GATE2 BAD; control probe/vtshort.cpp RETAIL_LONGER -> GATE2 BAD (still caught).
- Every BEH15 landed object re-run from HEAD (0x00A372D0 ??_7CClass, 0x004C78F0, 0x004C7BF0, 0x0051EAB0, 0x007040E0): GATE2 OK x5
  (??_7CClass 3 slots, next dword not in .text).

## run rsM (READY): 0x0051EAB0 onto engine/CThingManager.h (PRIORITY beh16) -- runs/rsM/README.md
- Port: every row-local model gone; callee binds ?RemoveFromRenderList@CThingManager@@QAEXAAVCThing@@@Z (landed 0x0051E000); the PAV
  second spelling is gone (the derived add line in rs44 HAND_TABLE_CHANGES_not_applied.tsv is no longer wanted). Strict headers + strict
  leaf RELOCATION_MATCH PASS; pk 0 NEQ; GATE2 OK; no tracker move; land_check pre: claim-only FAIL, no-claim PASS.
- One reinterpret_cast over the default CEnginePrimitivePrepareInfo's opaque Interpolate (RULINGS_NEEDED 2, HEADER_REQUESTS 1).

## run rsBC (READY; land_check pre: claim-only FAIL, no-claim PASS): 0x004CC000's PDB name + binder 0x004C8DA0 -- runs/rsBC/README.md
- 0x004CC000 = FableWin ?SetThingCollisionPtr@CTCBattleCharge@@QAEXPAVCThing@@@Z (one PDB set; three checks in the README). Port onto
  engine/CIntelligentPointer.h (vftable symbol now the bound ??_7?$CIntelligentPointer@VCThing@@@@6B@); local CTCBattleCharge kept
  (HEADER_REQUESTS 2). Binder 0x004C8DA0: stand-in class renamed only, MAP_EQUAL. Both RELOCATION_MATCH PASS (non-strict headers, as
  HEAD); pk 0 NEQ; GATE2 OK x2; trksim = EXPECTED_MOVES (004cc000 split_unknown -> agree_pdb).

## Slot 41 (item 3): triage only -- not attempted as a unit (too large for this agent's remaining context)
Closure (reloc_bindings + E8 callers + self_symbols):
- 0x004C8DA0 CThing::OnCollision self ?OnCollision@CThing@@QAEXJJJPAV1@@Z -> PDB ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z
  (Ego_r 0x004CAC50 + FableWin). Bound (QAE ECollideType spelling) by witness 0x00839080; only E8 caller 0x0083909B. Its local model has
  no vptr -> port onto CThing.h ORIGINAL_VTABLE (slot 41). Callee 0x004CC000 is settled by rsBC (land rsBC first).
- 0x00839080 CThingGameObject::OnCollision self QAE -> PDB UAE (Ego_r 0x00814110). Local CThing has no vptr -> port. Bound QAE ABV by
  0x007037D0 and QAE PAV (a second alias) by 0x00667310; E8 callers 0x0066733A / 0x007037F9. Uses component kinds 0x77 (slot 28
  OnCollision) and 0x2A (RemoveTC 0x004C9840).
- 0x007037D0 CThingObject::OnCollision (Leaf QAE; no self_symbols line; no E8 callers): local CThing HAS a vptr (v00..v53 +
  IsBreakable slot 54). Making the callee virtual in its local CThingGameObject makes the row's own same-signature OnCollision implicitly
  virtual, so its self flips too: PDB ?OnCollision@CThingObject@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (protected; Ego_r
  0x005527A0) -> a port, no further binders.
- 0x00667310 CThingCreatureBase::OnCollision self QAE PAV (not a PDB spelling; PDB ?OnCollision@CThingCreatureBase@@UAEXW4ECollideType@@
  ABVC3DVector@@1PAVCThing@@@Z, Ego_r 0x00544410). Local CThing has NO vptr -> port; its self flips to the PDB UAE ABV spelling, which
  pulls in its binders 0x006AD580 (CThingPlayerCreature::OnCollision, 148 lines, no vptr, self QAE ABV; binds the QAE ABV spelling) and
  0x00832840 (CThingAICreature::OnCollision, 50 lines, engine/CThing.h, self QAE PAV; binds the QAE PAV spelling); E8 callers 0x006AD59A
  / 0x0083285B. Both selves are UAE ABV in Ego_r + FableWin (?OnCollision@CThingAICreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
  Ego_r 0x00539E10; ?OnCollision@CThingPlayerCreature@@UAE... Ego_r 0x0054AEE0), so they flip too; neither has E8 callers.
- Unit size: 7 rows (0x004CC000 via rsBC, then 0x004C8DA0, 0x00839080, 0x007037D0, 0x00667310, 0x006AD580, 0x00832840), four of them
  120-150-line local-model ports. Recommend one dedicated agent run, after rsBC lands.

## Slot 15 open question (BEH15 "not checked"): answered, port not started
- YES, it needs a DEF12 header edit: engine/CThingBaseDef.h _COMPONENTS types Components as engine/CThingComponentSet.h, whose Entries is
  still opaque (unsigned char[0x8]); 0x004CA930 reads the entry pointer at +0x39 and the signed count byte at +0x3D (Ego_r
  CSmallVector<CThingComponentSet::CEntry,8>: Start +0, Size schar +4) and per entry the name id +0 and flag +8 (9-byte entries).
  HEADER_REQUESTS line 3 filed (typed Entries + nested CEntry + accessors). The 0x004CC9B0 reserve respell is independent of it.

## Not reached (context)
- Slot 15 (0x004CA930 CreateFromDef + 0x004CC9B0 reserve respell, T3 nf374), rsC (needs slots 15 and 41), item 6 (0x00970610 /
  0x0095B280, MinionSitAtWork declarers, 0x00934920 RN564-2, CThingMarker, JackOfBladesStage3, BackAway / HeroTitle / Marriage, nested
  entity-script Allocs).

## Landing order (RULINGS_NEEDED 3: rsBC may instead be folded into the slot-41 unit)
1. rsM (independent). 2. rsBC (independent of rsM; one unit; before any slot-41 unit). Either order between them.
