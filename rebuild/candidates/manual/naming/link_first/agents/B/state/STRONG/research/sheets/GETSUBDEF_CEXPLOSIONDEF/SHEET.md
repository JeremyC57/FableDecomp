# GETSUBDEF_CEXPLOSIONDEF: 00751190 CDefClassBase::GetSubDef<CExplosionDef>: two callers with their own class
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00751190 public: bool __thiscall CDefClassBase::GetSubDef<class CExplosionDef>(class CDefPointer<class CExplosionDef const> *) const. Self right (Ego_r and FableWin) and pick-any at HEAD.
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 00750be0: GetSubDef belongs to CDefClassBase, not CThingBaseDef: take the shared def headers and bodies, two CDefPointer locals (draft in src/; opt-in set of landed 0094d780)
- 0080c3c0: local declaration only: GetSubDef is a member template of CDefClassBase, the pointers are to const (draft in src/)
## Header edits
- none
## Settled, do not decide again
- The two rows are independent of each other.
## Read or inferred, other groups
- 00750be0 today emits a stand-in copy under the name of 0042AF3C (GetDef<CThingBaseDef>, size-mode home): the SIZE_BODY opt-in makes it the right one; compare it, and the copies of 00751190 and 007510D0.
- Fallback for 00750be0: move the stand-in GetSubDef body out, keep the rest: `thingDef->CDefClassBase::GetSubDef(...)` with the declaration only.

STATUS: READY TO TRY (compile 2 rows; 0080c3c0 is certain in shape, 00750be0 is the open one)
