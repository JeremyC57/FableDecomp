# GETDEF_COPINIONSOURCEDEF: 007719C0 GetDef<COpinionSourceDef>(long)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 007719c0 public: bool __thiscall CDefinitionManager::GetDef<class COpinionSourceDef>(long, class CDefPointer<class COpinionSourceDef const> *) const. FableWin.pdb (one PDB, exact spelling: T without const, a member of CDefinitionManager); one caller, SetupFromDef.
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 007719c0 (home): explicit instantiation of the shared header body (draft in src/; form of SR8 recipe 0078b230, graded); strong -> pick-any
- 007713c0: drop the local def models and the stand-in body; COpinionSourceDef derives from the shared CDefClassBase (pad from 0x25), a plain CDefPointer local (draft in src/)
## Header edits
- none
## Settled, do not decide again
- The nine other GetDef(long) homes have the same body: only the def type of the caller tells them apart.
## Read or inferred, other groups
- Rule 3 decides the kit: the copy of 007719C0 emitted by 007713c0 must become equal to the home (comdat_cmp).
- The shared body also makes 007713c0 emit a copy of GetDef<CFactionDef> 006B9D90 (108 bytes at HEAD, same speed body): it must be equal too.
- Its header comment lists shapes that failed before the shared body existed. Fallback: CDefSlot + CDefHolder as landed, GetDef respelt (cast the slot to CDefPointer<const COpinionSourceDef>*), stand-in body deleted.

STATUS: READY TO TRY (compile 2 rows; 007713c0 is the open one)
