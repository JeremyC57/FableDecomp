# Plan 3 kit N1_FWD1: three forwarders get their PDB names, and CInputProcessMain::ProcessInput calls CConsole::ProcessBindKeyInput (ruling R8)

Staged and gated; nothing is landed. N1 round 12 staged this kit. PLAN4 agent A finished it: wave 1, item A1, with ruling R8 checked.

- Gated on origin tip d3c02f31c8 (`logs/GATED_AT.txt`, `logs/land_check.log`).
- The last line of the gate log is `KIT_N1_FWD1_GATES_PASS`.

**Tracker moves: 6.** EXPECTED_MOVES.tsv equals the tracker at step 8. The numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`).

| address | from | to |
|---|---|---|
| 0x004379C0 | split_unknown | agree_pdb |
| 0x00657470 | split_fixable | agree_pdb |
| 0x00749BF0 | split_fixable | agree_pdb |
| 0x00749C80 | standin | agree_pdb |
| 0x00749C90 | standin | agree_pdb |
| 0x009EA540 | agree_unverified | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (N1_FWD1) | 6 |

- No address gains a spelling.
- 0x009EA530 and 0x00687FD0 stay agree_pdb.

**Result: 5 picked, 5 passed, 0 failed, 0 unopened.**

| kind | rows | passed / failed / unopened |
|---|---|---|
| forwarder | 3 (0x004379C0, 0x00749C80, 0x00749C90) | 3 / 0 / 0 |
| binder | 1 (0x00687FD0) | 1 / 0 / 0 |
| identity | 1 (0x009EA540) | 1 / 0 / 0 |

Gate runs:
- **Run 1 (round 12, tip 78211dfe1d)** stopped at step 4 on 0x00687FD0: `RELOC_SECOND_TARGET: ?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z -> 009ea540; the table binds it at 009ea530`.
- **Run 2 (this README)** passed.

## Ruling R8: the binder's callee spelling is wrong; the table line is right
Retail 0x009EA530 and 0x009EA540 are the same 5-byte stub, `xor al,al / ret 4`. The callers settle which name belongs to which address.

Retail call sites (image scan for `call rel32`):

| target | call site | caller |
|---|---|---|
| 0x009EA530 | 0x00687FBB | 0x00687F80 CInputProcessConsole::ProcessInput |
| 0x009EA530 | 0x0042E4BB | 0x0042E3EE CNewFrontendGameComponent::Input |
| 0x009EA540 | 0x00688106 | 0x00687FD0 CInputProcessMain::ProcessInput |

The 0x00688106 call to 0x009EA540 comes straight after the call to `CTBaseSingleton<CConsole>::Get` at 0x00414C90 (0x006880FF).

Both PDBs, from their executables (FableWin's incremental-link thunks resolved):

| caller | Ego_r | FableWin |
|---|---|---|
| CInputProcessConsole::ProcessInput | calls CConsole::ProcessInput (Ego_r 0x006B313B -> 0x00B41010) | calls CConsole::ProcessInput (FableWin 0x021D4482 -> 0x030ACB00) |
| CNewFrontendGameComponent::Input | calls CConsole::ProcessInput (0x0043B8F0) | calls CConsole::ProcessInput (0x01A3ED94) |
| CInputProcessMain::ProcessInput | calls CConsole::ProcessBindKeyInput after Get (0x006B330E Get, 0x006B3315 -> 0x00B3FFD0); never calls ProcessInput | calls CConsole::ProcessBindKeyInput (0x021D473B -> 0x030ACF40) |

- `?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z` has ProcessInput's signature.
- Both PDBs put it in lib_console2.obj. FableWin's order is ProcessInput (proc 67), then ProcessBindKeyInput (proc 70), which matches 0x009EA530 < 0x009EA540.
- So `?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z -> 009ea530` is correct. NF33 (111bd33884) added that table line, with witness 0x00687F80.
- The binder 0x00687FD0 called the wrong console member. At HEAD the row already fails a plain regrade with the same RELOC_SECOND_TARGET. A strict regrade stops earlier, at HEADER_POLICY, because the row is HDR_AS_HEAD and its HEAD Leaf line is bare.
- This is HEAD debt in the binder text. It is fixed here: R8's "the fix is in the kit's binder text" branch. No table edit is needed for 0x009EA530.

## Rows
| address | change | proof |
|---|---|---|
| 0x004379C0 `?Run@T@@QAEXXZ` -> `?UpdateMouseCursor@CPlayerGui@@QAEXABVC2DVector@@@Z` | Moves onto engine/CPlayerGui.h, with the guarded opt-in FABLE_RETAIL_CPLAYERGUI_UPDATEMOUSECURSOR_DECL. Callee: `?MoveCursor@CDrawMouseCursor@NPlayerGui@@QAEXABVC2DVector@@@Z` (0x00657470's self). | LEAFEQ PASS (11 B, 1 relocation; map `?Run_00657470@Sub@@QAEXXZ` -> MoveCursor) |
| 0x00749C80 `_Forward` -> `?StartGetItemFromAnimation@CTCCupboard@@QAEXJ@Z` | CTCCupboard has no shared header, so a row model declares only the members this row uses. Callee: `?StartAnimation@CTCCupboard@@AAEXJ@Z` (0x00749BF0's self). | LEAFEQ PASS (5 B, 1 relocation) |
| 0x00749C90 `_Forward` -> `?StartPutItemInAnimation@CTCCupboard@@QAEXJ@Z` | as 0x00749C80 | LEAFEQ PASS (5 B, 1 relocation) |
| 0x00687FD0 (binder; self unchanged) | Two callee respells in its existing row-local models: `?MoveCursor@CPlayerGui@@...` -> `?UpdateMouseCursor@CPlayerGui@@...`, and `?ProcessInput@CConsole@@...` -> `?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z`. Its bare Leaf is completed. It stays HDR_AS_HEAD (as at HEAD). | OBJEQ_RENAME PASS (2 map lines, owner 00687fd0) |
| 0x009EA540 `?fn_operator@@YI_NPAXHH@Z` (ReturnFalse_ret4_009ea540) -> `?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z` | Moves onto engine/CConsole.h through a new guarded, declaration-only opt-in FABLE_RETAIL_CCONSOLE_PROCESSBINDKEYINPUT. The template is the landed 0x009EA530 row. The test is unchanged and self-contained. The source filename is unchanged. | MATCH; LEAFEQ PASS (5 B, 0 relocations) |

Names and evidence:
- **0x004379C0:** Ego_r 0x0044A6A0 and FableWin 0x01A80900 `?UpdateMouseCursor@CPlayerGui@@QAEXABVC2DVector@@@Z`, in player_gui.obj (Ego_r proc 46, after OnEventAttack 45 = landed 0x004379B0; FableWin proc 131). The made-up member name MoveCursor goes.
- **0x00749C80 / 0x00749C90:** both PDBs list `?StartGetItemFromAnimation` and `?StartPutItemInAnimation@CTCCupboard@@QAEXJ@Z` (public, non-virtual) in tc_cupboard.obj only.
- **0x009EA540:** two PDBs, as above.

Forwarder checks (EXTRA_RULES "Forwarder placement"; these rows are retail's own 5- and 11-byte bodies, already landed rows, so only the names change):
1. **FableWin lists each forwarder only in its object, among the unit's own functions.**
   - tc_cupboard.obj: StartAnimation, StartGetItemFromAnimation, StartPutItemInAnimation, FrameUpdate. Retail runs 0x00749BF0, 0x00749C80, 0x00749C90, 0x00749CA0 in that order.
   - player_gui.obj: UpdateMouseCursor (proc 131).
2. **Every binder of the losing spelling is in reach.**
   - `?MoveCursor@CPlayerGui@@...`: its only binder is 0x00687FD0, a kit owner.
   - `_ForwardTarget_00749bf0`: bound only by 0x00749C80 / 0x00749C90, both kit rows.
   - `?Run_00657470@Sub@@QAEXXZ`: bound only by 0x004379C0.
   - The only retail caller of 0x00749C80 is 0x008484EA, inside an unlanded function. The only caller of 0x004379C0 is 0x0068815F, in 0x00687FD0.
3. **The unit regrades with LEAFEQ unchanged:** steps 4 and 7d below.

Other checks:
- **Includers:** no landed source or test includes any of the 5 row sources (case-insensitive grep; include_gate: 0 includer lines).
- **Pending overlap:** no pending kit's FILES.tsv or OWNERS.tsv names these rows, engine/CPlayerGui.h or engine/CConsole.h. Both headers were claimed with the coordinator before the gate.
- **Header changes:** both are add-only opt-ins.
  - CConsole.h's size assert is already pinned, `FABLE_STATIC_ASSERT_AT(46, ...)`, so the added lines do not move it.
  - Step 4b: 303 includers via 7 headers; 2 differ, kit rows only.

## Tables
- reloc_bindings (TABLE_CHANGES.tsv, 4 lines, misses 0):
  - replace `?MoveCursor@CPlayerGui@@QAEXABVC2DVector@@@Z` -> `?UpdateMouseCursor@...` at 0x004379C0 (witness 0x00687FD0);
  - delete `?Run_00657470@Sub@@QAEXXZ` at 0x00657470 (witness 0x004379C0);
  - delete `_ForwardTarget_00749bf0` at 0x00749BF0 (witness 0x00749C80). This also clears the RELOC_CONFLICT with 0x00412F60's `_ForwardTarget`;
  - add `?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z` at 0x009EA540 (witness 0x00687FD0).
- Multi-target: 44 -> 44, new none.
- self_symbols: 2 added (0x004379C0 and 0x009EA540 had none) and 2 replaced (0x00749C80 / 0x00749C90, from `_Forward`).
- **Step 3c: 1,026 -> 1,026** (widened or new 0).
  - `?fn_operator@@YI_NPAXHH@Z` stays the self of 0x004AF280 and 0x006A73E0. It is in no table. Their split_fixable records are unchanged in the dry run.
  - `_Forward` stays the self of other gap-scan rows.
- RESIDUAL_OK.tsv (3b), 1 line: `?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z` stays bound at 0x009EA530. That is its own row, with binders 0x00687F80 and 0x0042E3EE. Only 0x00687FD0 is respelt.
- Catalog, oracle and manifest: 0x004379C0 becomes CPlayerGui::UpdateMouseCursor, 0x00749C80 / 0x00749C90 become CTCCupboard::StartGetItemFromAnimation / StartPutItemInAnimation, and 0x009EA540 becomes CConsole::ProcessBindKeyInput (module CConsole).
- LABELS.tsv: 1 line, 0x009EA540.
- descriptive_names: no change. All names are two-PDB.

## Definer census of the new selves (step 6b hand check; `logs/DEFINER_CENSUS.txt`)
`orphan_check.py --symbols` ran on the applied tree over the 4 new spellings (302 candidate objects, warm cache). It found 0 landed definers or referencers outside the kit for each. No DIFFERENT outside copies. The gate's own new-self check agrees: 16 candidates, 0 define the self.

Removed selves with no table line, checked by hand:
- `?fn_operator@@YI_NPAXHH@Z` is still defined by 0x004AF280 / 0x006A73E0 as their own selves. Two self-contained tests define their own copies. No landed object references it as an external.
- `?Run@T@@QAEXXZ` and `_Forward` keep their other owners as at HEAD.

## Gates (`logs/land_check.log`)
- **1:** include_gate 0 not carried; 1e 0 gained warnings (3 notes).
- **3:** 4 table lines; 3c 1,026 -> 1,026.
- **3d:** 3 symbols lose their last address; 0 landed objects define or reference them (278 candidates).
- **3b:** 0 residual binders, with RESIDUAL_OK.
- **4:** 5 / 5 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; 0x00687FD0 is HDR_AS_HEAD). 4b: 303 includers, kit rows only differ.
- **5:** pk_all EQ 0, NOADDR 7, **NEQ 0** (NEQ_AMBIG included); debt copies changed 0.
  - No-home copies: 0 stopping, 1 listed (`logs/NOHOME_gained.txt`).
  - The listed copy: 0x004379C0's object emits an unreferenced pick-any `??C?$CCountedPointer@VCDrawMouseCursor@NPlayerGui@@@@QBEPAVCDrawMouseCursor@NPlayerGui@@XZ`, which comes from CPlayerGui.h's member types. It is unbooked and unreached, so it is listed, not a stop.
- **6:** vtgate2: no row object defines a vftable.
- **6b:** 0 clashes, 0 HEAD debt; new-self check 0 definers.
- **7:** in-place kit (no new rows).
- **7c / 7d:** OBJEQ_RENAME PASS for 00687fd0; LEAFEQ PASS 4 / 4.
- **7b owner link:** kit side LNK2005 0 and LNK1169 0, gained 0.
  - HEAD's owner objects gave rc=145 with 2 lines (`logs/LINK_owners_head_lnk2005.log`): one LNK2005, `_Forward already defined in 00749c80.obj` (HEAD's two stand-ins), and its LNK1169. The kit removes that LNK2005.
- **8:** moves 6 == expected 6; 0 addresses gain a spelling outside EXPECTED_MOVES.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0 (NOHOME_BOOK.tsv empty); reached no-home copies stopping 0; listed 1 (above); 3d uncleared 0.
- **Rows at or above 0x00840000:** 1 / 5 (0x009EA540).

## T3
- **Fixed:** none. No T3_PORT_QUEUE line names any row, owner or callee address of this kit (grep of 0x004379C0, 0x00749C80, 0x00749C90, 0x00687FD0, 0x009EA540, 0x009EA530, 0x00657470, 0x00749BF0).
- **Added:** none (T3_ADD.tsv empty).

## Landing block
Queue subject: `land: three forwarders take their PDB names and CInputProcessMain::ProcessInput calls CConsole::ProcessBindKeyInput, as both PDBs do (kit N1_FWD1)`

Body:
> 0x004379C0 is CPlayerGui::UpdateMouseCursor, and 0x00749C80 / 0x00749C90 are CTCCupboard::StartGetItemFromAnimation /
> StartPutItemInAnimation, in place of the stand-ins T::Run and _Forward (Ego_r.pdb + FableWin.pdb, each in its unit's object). The binder
> 0x00687FD0 called CConsole::ProcessInput where retail calls the identical stub 0x009EA540. Both PDBs' CInputProcessMain::ProcessInput
> call CConsole::ProcessBindKeyInput there, so 0x00687FD0 now spells that, and row 0x009EA540 takes the name, through a declaration-only
> opt-in in engine/CConsole.h. 0x009EA530 stays CConsole::ProcessInput (ruling R8). Tracker: 6 moves to agree_pdb.
