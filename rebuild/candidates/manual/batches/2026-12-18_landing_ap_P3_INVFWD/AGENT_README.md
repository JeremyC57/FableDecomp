# Kit P3_INVFWD: CTCInventoryWeapons / CTCInventoryQuests forwarders become their PDB overrides (unit NInventory::CTCInventoryBase)

PLAN6 producer P3 (lane B), unit `group:NInventory::CTCInventoryBase` (follow-up of P4B_R24A). Hand probes proven and assembled by
`respell_batch.py prep / build --headers`; kit input `logs/P3_INVFWD.tsv`, edits `logs/edits.patch`.
Built at a78fbce8c9. Gated at a78fbce8c9: `KIT_P3_INVFWD_GATES_PASS`, 212 s (`logs/gate_P3_INVFWD.log`).

## Rows and evidence
Each thunk row was `extern "C" void ForwardTarget_<base>(); extern "C" void <Class>_<Method>() { ForwardTarget_<base>(); }`. It becomes the member
override on the shared class header, `void CTCInventoryWeapons::X() { NInventory::CTCInventoryBase::X(); }` (VC7.1 emits the same 5-byte `jmp rel32`; objeq).
Names: Ego_r.pdb and FableWin.pdb both carry each override and base spelling; slots read from the exe vtables and the header slot list.
- 0x005C2E63 `?ProcessButtonBReleased@CTCInventoryWeapons@@UAEXXZ`: vtable 0x01253FF4 slot 59 -> base 0x005BC66F (slot 59).
- 0x005C2E25 `?ProcessButtonAHeld@CTCInventoryWeapons@@UAEXXZ`: slot 54 -> base 0x005BC65B.
- 0x005C2DFD `?GlobalUpdate@CTCInventoryWeapons@@UAEX_N@Z`: slot 26 -> base 0x005BDD39 (`bool paused`).
- 0x0061A0B0 `?GetInventoryGuildValidity@CTCInventoryQuests@@UAE_NXZ`: vtable 0x012585B4 slot 49 -> base 0x005BDC77 (declared under the header's existing
  FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC block; no header edit).
- Targets 0x005BC66F, 0x005BDD39, 0x005BDC77: self already PDB-spelt, the thunk was the last stand-in binder (move split_fixable -> agree_pdb).
  0x005BC65B loses the 0x005C2E25 binder but keeps 0x00574647 (CTCInventoryExperience::ProcessButtonAHeld's local CTCInventoryBase stand-in): no move.
- No header edits. DECISIONS.tsv: 7 lines, PDB (none for 0x005BC65B, whose binder 0x00574647 stays outside the kit). Lane: the four thunk rows are plan5 truth F2b_toolchain_c_name (also listed in lane B PILOT_CGROUPS; decisions_check gives them lane TRUTH), the targets lane B; 0x005BDC77 is also a plan5 lane A C7 row and is in the P3 plan6 queue.

## Not in this kit
- 0x0056E60A / 0x0056E62D (CTCInventoryExperience::ProcessButtonBHeld / ProcessButtonYHeld, vtable 0x0124F11C slots 55 / 57) and 0x005C2E5E (a
  CTCInventoryWeapons `_Forward` to 0x005BC66E) are the same thunk shape but parked in plan5 D6_shared_other (shared stand-in name `_Forward`). Probes
  for the first two compile and match (they need a guarded 2-line opt-in in CTCInventoryExperience.h); they would close 0x005BC66E and 0x005BC691.
- 0x00574647 / 0x0057469F (CTCInventoryExperience Held handlers) still model CTCInventoryBase locally: these need a header port, not a respell.

## Tracker moves: EXPECTED_MOVES.tsv
7: 0x005C2E63, 0x005C2E25, 0x005C2DFD, 0x0061A0B0 agree_unverified -> agree_pdb; 0x005BC66F, 0x005BDD39, 0x005BDC77 split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: three CTCInventoryWeapons and one CTCInventoryQuests forwarders take their PDB override names on the shared headers, closing three NInventory::CTCInventoryBase virtuals, 7 tracker moves (kit P3_INVFWD)`
- Body: `The 5-byte overrides CTCInventoryWeapons::ProcessButtonBReleased / ProcessButtonAHeld / GlobalUpdate and CTCInventoryQuests::GetInventoryGuildValidity were free extern "C" forwarders to ForwardTarget_<addr> placeholders; each is now the member override on engine/CTCInventoryWeapons.h / CTCInventoryQuests.h calling NInventory::CTCInventoryBase::X (VC7.1 emits the same jmp). CTCInventoryBase::ProcessButtonBReleased, GlobalUpdate and GetInventoryGuildValidity lose their last stand-in binders. Built at a78fbce8c9: 4 agree_unverified -> agree_pdb, 3 split_fixable -> agree_pdb.`
