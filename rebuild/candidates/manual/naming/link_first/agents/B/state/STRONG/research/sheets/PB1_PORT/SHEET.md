# PB1_PORT: five small bodies filed under the shared stand-ins T::Run / T::Hook / fn_

## Names
- 00437a30 ?FlashQuickAccessDPadIcon@CPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z. Ego_r 0044a710, FableWin 01a80aa0. Neighbour of landed 00437a10; forwards through PDrawQuickAccessIcons +0x1d8.
- 00643fe4 ?ToggleFlash@CDrawQuickAccessIcons@NPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z. Ego_r 00686ec9, FableWin 020fb33d (between ToggleCharge and OnHeroHit). Writes FlashButton +0x3c. Not in the 586 list: claim it.
- 005819a7 ?UseQuickAccessExpressionInCutscene@CTCInventory@@QAEXJ@Z. Ego_r 005eecfb, FableWin 02120eb9 (13 bytes before UseQuickAccessItem 02120ec6: an empty body, as retail's `ret 4`). UseQuickAccessItemInCutscene is in no PDB for CTCInventory (it is the CWorld action that calls this).
- 00697b60 ?SetLeftStickLookAroundVector@CGameCameraManager@@QAEXABVC2DVector@@@Z. Ego_r 006be820, FableWin 021f9730, right after SetRightStickLookAroundVector (landed 00697b10); its callee is landed as SetLeftStickLookAround@CBase@NCameraModes. The binder name SetFirstPersonLookAroundVector is in no PDB.
- 00733180 ?IsInMeleeAsAttacked@CTCCombat@@QBE_NXZ. Ego_r 0074b320, FableWin 024fcfc0; engine/CTCCombat.h line 78 already gives the order 00733170 / 00733180 / 00733190. Its callee is IsInMeleeAsAttacked@CThingCreatureBase 00662430. CanFlourish is in no PDB.

## Rows to edit (7; symbols and opt-ins: rows.tsv)
- 00437a30 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/00437a30.cpp): port to engine/CPlayerGui.h, text of landed 00437a10; new self.
- 00643fe4 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/00643fe4.cpp): port to engine/NPlayerGui_CDrawQuickAccessIcons.h; new self; size pragma below the headers.
- 005819a7 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/005819a7.cpp): port to engine/CTCInventory.h (it declares the member); new self.
- 00697b60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/00697b60.cpp): text of the landed sibling 00697b10 (same local model, one member function fewer); new self.
- 00733180 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/00733180.cpp): port to engine/CTCCombat.h, include chain and text of landed 00733190; new self.
- 0062ad90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/0062ad90.cpp): callee name.
- 0068d700 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PB1_PORT/src/0068d700.cpp): callee name.

## Settled: do not decide again
- T::Run and T::Hook are shared stand-in selves: only these rows leave them.
- 00643fe4: retail tests the byte with neg / sbb; the old text had a char parameter. If bool gives cmp / setne, write `flash ? button : ..` as `button & -(flash != 0)` last, never a char parameter (the PDB says bool).
- 008e7040 and 0041e6d3 may land before or after: no body is shared, only the binding name.

## Read or inferred
- Read: retail bytes of the five, PDB order, landed siblings 00437a10 00697b10 00733190.
- Inferred: byte equality of the 00643fe4 port.

STATUS: READY TO TRY (compile 00643fe4)
