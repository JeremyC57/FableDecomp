# Landing nfb25_delobj (2026-12-09): 0x00C33100 is CCodaObjectBase::operator delete

Agent NFB25 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB25.md`), coordinator account A. Agent README: AGENT_README.md. Closes F-NFB24-10.

- 0x00C33100 `_Forward` stand-in -> `??3CCodaObjectBase@@SAXPAX@Z`: a thin row of the 0x00C3DDE0 TU, which emits the inline's out-of-line
  copy (5 bytes, `jmp _CodaFree`). SDK ApiGlobal.obj COMDAT identical (one source; descriptive line). Scalar v array delete is an inference
  (both SDK COMDATs are the same bytes); said so in the descriptive note.
- No header or table change; catalog: the row gains `/O2 /Oy /W3 /EHsc` (the emitter's flags).
- Gates: in GATES.txt (copied from the landing log).
- Debt: regrade this row when the listener-class cut changes 0x00C3DDE0 (D-NFB25-2).
- pk: two findings on one symbol, waived under NF532-4 (identity): the thin row's object carries its parent's function
  `?CreateListenerState@CAudioSystem@@QAEPAVCListenerState@@XZ`, which is bound at two addresses (0x00C3DDE0 and the funclet row
  0x01215040), so pk reads EQ_AMBIG. The copy is EQ at 0x00C3DDE0 (291 v 291 bytes): it is the landed parent row's own function compiled
  from the same source, not a new body.
