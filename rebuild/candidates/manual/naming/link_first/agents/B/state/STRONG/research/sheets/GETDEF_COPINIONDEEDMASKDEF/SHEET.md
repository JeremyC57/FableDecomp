# GETDEF_COPINIONDEEDMASKDEF: 00685E00 GetDef<COpinionDeedMaskDef>(long)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00685e00 public: bool __thiscall CDefinitionManager::GetDef<class COpinionDeedMaskDef>(long, class CDefPointer<class COpinionDeedMaskDef const> *) const. FableWin.pdb (one PDB, exact spelling, T without const); one caller, SetOpinionDeedMask 006821E0.
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 00685e00 (home): explicit instantiation of the shared header body (draft in src/; form of SR8 recipe 0078b230, graded); strong -> pick-any
- 006821e0: keep the row's containers; the stand-in body of GetDef becomes the real one (text of the shared header, REREAD form), T without const, and CDefPointer gets Release / SetDynamicCast / Get (draft in src/). GetPDefFromGlobalIndex 009AD9E0 is then bound by its landed name from the copy
## Header edits
- none
## Settled, do not decide again
- The nine other GetDef(long) homes have the same body: only the def type of the caller tells them apart.
- A has released 006821E0 (not in A_INFLIGHT.txt of 2026-12-22 06:22). A alone may still hold 006856C0, the iterator increment that this row binds: no edit of that name here.
## Read or inferred, other groups
- Home and call must land together.
- Rule 3 decides the kit: the copy of 00685E00 emitted by 006821e0 must become equal to the home (comdat_cmp).
- A visible body is needed: retail keeps the def pointer in ebp over the calls (read), so the compiler knew that GetDef does not keep the address of `def`. That the real body gives the same knowledge is inferred.
- Second try, a port to shared headers: the neighbour 00681CD0 SetOpinionReactionMask is landed that way with the same GetDef opt-ins; missing for it are vector<bool>::assign / _M_fill_assign in stlport/fable_containers.h and a shared COpinionDeedMaskDef (only in engine/_quarantine).

STATUS: READY TO TRY (compile 2 rows; 006821e0 is the open one)
