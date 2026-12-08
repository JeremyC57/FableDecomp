# 0x00970DF0 CAIStateGroup_CreatureUseCoverBase::GetCoverThingList -- MATCHED (run 13, B12B), RELOCATION_MATCH, 9 grades
What made it match (symptom -> source form):
- frame sub esp,58h v 50h (the CFilter_Bind2 temporary in its own 8 bytes instead of the dead away-vector temporary's slot) ->
  make the search instance's template body visible in the TU (retail compiles 0x00971530 in this object right after its caller):
  with a declaration only the Bind2 temporary reaches an opaque callee ("exposed object", MATCHING_PLAYBOOK frame packer) and
  conflicts with everything. Any visible body matches the leaf; only the twin-0x00746560 header set
  (ORIGINAL_ROUGHAREA + ROUGHAREA_THISEND + ROUGHAREA_CELL_BYTEOFFSET + ROUGHAREA_TYPEDLOCAL + STLP_VECTOR_OVERFLOW_OUTOFLINE +
  CLIPAREA) emits a copy equal to retail 0x00971530 (602 b). ROUGHAREABODY 752 b NEQ, ROUGHAREA_EGOD 757 b NEQ.
- statement form = FableWin.pdb 0x02B85110 (all 13 callees resolved through FableWin thunks to PDB names): IS_THING_ALIVE,
  C2DVector pos(GetCreature().GetPos()), C2DBoxF(pos,15.0f).ToC2DBoxI(), GFFilter_Bind2(CanBeUsedAsCover(), MakesLine(PTargetThing->
  GetPos(), GetCreature().GetPos() - PTargetThing->GetPos())). Named-result operator- (INITIALISE_SUB / NAMED_RESULT_SUB) did not move it.
Lessons applied: rebase on the matched sibling 0x00978FD0's configuration; FableWin's exact calls; visible-but-not-inlined callee body.
Checks: vt PASS; vland strict PASS, no WARN; pickany_vs_retail all EQ (??2, IS_THING_ALIVE, _M_insert_overflow, push_back); row pk.py
  (pk/pk.py, includes 0x00971530 which reloc_bindings does not map) all EQ; the copy's symbol equals landed 0x00971530's leaf.
Names: every callee is its PDB spelling (FableWin thunks). CThingFilter_MakesLineWithPosInDirectionOfLine stays a row-local class
  (no shared header; FableWin defines its ctor in this file at 0x02B85240, as landed 0x006A7AD0 models it); the ctor is in-class inline.
  CThingFilter_CanBeUsedAsCover via engine/CThingFilter_CanBeUsedAsCover.h (its opt-in FABLE_RETAIL_CAISTATEGROUP_TESTTESTTEST_PASS27,
  as landed 0x0091F140). No header overlay, no NAME_FIXES.
Coordinator: the row object emits a COMDAT copy of 0x00971530 (equal to retail); 0x00971530 is landed as a local-model row.
