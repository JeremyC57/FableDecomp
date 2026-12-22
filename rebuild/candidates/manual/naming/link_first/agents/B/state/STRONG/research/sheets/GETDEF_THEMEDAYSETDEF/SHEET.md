# GETDEF_THEMEDAYSETDEF: 004ABA00 GetDef<CEnvironmentThemeDaySetDef>(long)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 004aba00 public: bool __thiscall CDefinitionManager::GetDef<class CEnvironmentThemeDaySetDef>(long, class CDefPointer<class CEnvironmentThemeDaySetDef const> *) const. FableWin.pdb (one PDB, exact spelling); the one caller reads FishWeightMult +0x68 of that def.
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 004aba00 (home): explicit instantiation of the shared header body (draft in src/; form of SR8 recipe 0078b230, graded); strong -> pick-any
- 0049f2d0: drop the local def model and the stand-in body; shared headers, CDefPointer local in the loop (draft in src/)
## Header edits
- none
## Settled, do not decide again
- The nine other GetDef(long) homes have the same body: only the def type of the caller tells them apart.
## Read or inferred, other groups
- Rule 3 decides the kit: the copy of 004ABA00 emitted by 0049f2d0 must become equal to the home (comdat_cmp).
- The landed row reuses the dead out slot for the fild temporary; the visible shared body must give the compiler the same knowledge (inferred, as in the graded recipes of SR7 and SR8).

STATUS: READY TO TRY (compile 2 rows; 0049f2d0 is the open one)
