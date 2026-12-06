# runs/gsr (agent DEF10, 2026-12-06): 0x006F5700 CCombatAction_GenericStrikeResponseBase::IsUsingAnimationMovement port (removes 0x008562F0's second name)

land_scripted run dir, 1 row, worktree wt_DEF10 8e8b1d0314. DEF9 landing ruling 2 grants engine/CCombatAction_GenericStrikeResponseBase.h to the def lane.

- **Retail (18 bytes):** `mov al,[ecx+134h] ; test al,al ; je ; jmp 0x008562F0 ; xor al,al ; ret` = `if (MoveOnHitOverride) return
  CCombatActionBase::IsUsingAnimationMovement(); return false;` (MoveOnHitOverride is the header's member at +0x134).
- **Name:** ?IsUsingAnimationMovement@CCombatAction_GenericStrikeResponseBase@@MBE_NXZ, Ego_r.pdb (0x0071BC70) + FableWin.pdb (0x023F2050),
  protected const virtual. Was the free stand-in ?CCombatAction_GenericStrikeResponseBase_IsUsingAnimationMovement@@YIDPAUGS@@@Z over a
  row-local `struct GS` (pad + `virtual_tgt`).
- **Port (R522-7):** the shared header with one add-only opt-in in HEADERS/ (`FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISUSINGANIMATIONMOVEMENT`:
  the declaration, protected, no new slot, no layout change), over engine/CCombatActionBase.h in the define set of the landed callee row
  0x008562F0 (run cab6, retail MELEE layout). hdrcheck2: default and every pre-existing macro `=same` (evidence/HDRCHECK2.txt); the 16 landed
  includers preprocess identically with and without the overlay (evidence/PPINCLUDERS.txt). The default (non-MELEE) define set of the sibling
  0x006F56B0 also compiles the row, but clang rejects any out-of-line CCombatActionBase member definition under it (the test needs one), so
  row and test share the MELEE set.
- **Table:** delete `?virtual_tgt@GS@@QAEDXZ 008562f0 006f5700` (its one witness is this row; no other landed source names virtual_tgt).
- **Grades (evidence/):** HEAD strict RELOCATION_MATCH with WARN RELOC_NAME (virtual_tgt -> CCombatActionBase::IsUsingAnimationMovement) ->
  new RELOCATION_MATCH PASS strict, no warning. pk_all 0 NEQ HEAD / new; relsym 0 problems; vtgate 0 vftables.
- **Test:** new; links the REAL row object (NF264): a derived probe makes the qualified call on raw storage, a counting double supplies
  the base callee, and the probe checks offsetof(MoveOnHitOverride) == 0x134.
- **Tracker (EXPECTED_MOVES.tsv, measured with the table delete applied in the sandbox):** 0x006F5700 rtti_identified -> agree_pdb,
  0x008562F0 split_fixable -> agree_pdb.
- **T3:** nf324 0x006F5700 (`port`, the address's only mention) is this port on the shared header: `--release-t3 nf324` closes it.
