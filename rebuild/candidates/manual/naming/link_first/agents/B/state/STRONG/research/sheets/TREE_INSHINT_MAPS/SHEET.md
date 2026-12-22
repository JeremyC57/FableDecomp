# TREE_INSHINT_MAPS: hinted insert_unique of two maps: the callers are map::operator[] with a stand-in body
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0082f930 ?insert_unique@?$_Rb_tree@_KU?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@U?$_Select1st@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@2@U?$less@_K@2@V?$allocator@U. Self right (STLport form; CScriptedMapBrush is in Ego_r).
- 00a2ccf0 ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CCo. Self right (C3DAnimationInfo::CAnimationData::Animations, Ego_r).
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 0082fb90: drop the local std model and its stand-in insert_unique; explicit instantiation of the shared map::operator[] (draft in src/, form of landed 00ad64c0). It also binds _M_lower_bound 0082F0D0 as private (ABE), its landed self
- 00a2d810: same (draft in src/); the lower-bound walk stays in line here
## Header edits
- none
## Settled, do not decide again
- A respelling alone is not enough: the stand-in insert_unique would then be a fake copy under the name of the home. The visible hinted body gives the compiler the knowledge that the stand-in gave.
- The two rows are independent.
## Read or inferred, other groups
- 0082fb90 calls __default_constructed 0082F5C0 out of line; the shared header may expand it. If the call is missing, declare it only, as the landed row does.
- Fallback for 0082fb90: keep the local model, add `class _Traits` to _Rb_tree_iterator (iterator = _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> >), make _M_lower_bound private, and write the real STLport hinted body (text of the shared header) in place of the stand-in.
- Compare the copies of _Rb_global increment / decrement and of unhinted insert_unique calls that the hinted body brings in.

STATUS: READY TO TRY (compile 2 rows)
